/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */
#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#if CPPTEST_MEMORY_ANALYSIS_ENABLED

#include "cpptest_runtime.h"
#include "cpptest_common.h"
#include "cpptest_memory_analysis.h"

#include "CppTestInternal.h"

#include CPPTEST_stdio
#include CPPTEST_string

#if CPPTEST_HAS_MEMORY_HEADER
#include <memory.h>
#endif

CPPTEST_using_namespace_std


typedef struct SAllocation
{
    struct SAllocation* prev;
    struct SAllocation* next;
    void* start;
    void* after_end;
    unsigned int flags;
    unsigned int id;

} Allocation;

#define NO_FLAGS 0U
#define READ_FLAG 1U
#define WROTE_FLAG 2U
#define FREED_FLAG 4U
#define MOVED_FLAG 16U
#define OVERFLOW_FLAG 32U
#define LEAK_REPORTED_FLAG 64U
#define GLOBAL_FLAG 128U

#define MAX_EXPECTED_ALLOCATIONS_SIZE ((CPPTEST_MAX_ALLOWED_ALL_ALLOCATIONS_SIZE / 4) * 3)

#define MAX_ALLOCATIONS_COUNT ((CPPTEST_MAX_ALLOWED_ALL_ALLOCATIONS_SIZE / 2) / sizeof(Allocation))

#define UNINITIALIZED_CHAR_VALUE ((char)0x7FU)

#define INVALID_ALLOC_ID CPPTEST_UINT_MAX

static Allocation* first_allocation = 0;
static Allocation* last_allocation = 0;
static CppTest_SizeType allocations_size = 0U;
static CppTest_SizeType allocations_max_size = 0U;
static unsigned int last_allocation_id = 0U;
static unsigned int allocation_id_before_test_case = INVALID_ALLOC_ID;

static Allocation* first_free_allocation = 0;
static Allocation* last_free_allocation = 0;

static CppTest_SizeType all_allocations_size = 0U;
static unsigned int all_allocations_count = 0U;
static CppTest_SizeType max_allowed_all_allocations_size = CPPTEST_MIN_ALLOWED_ALL_ALLOCATIONS_SIZE;
static CppTest_SizeType max_expected_allocations_size = ((CPPTEST_MIN_ALLOWED_ALL_ALLOCATIONS_SIZE / 4) * 3);

static Allocation* invalid_allocations = 0;
static unsigned int invalid_allocations_count = 0U;
static unsigned int max_allowed_invalid_allocations_count = CPPTEST_MIN_ALLOWED_INVALID_ALLOCATIONS_COUNT;

static void* min_heap_ptr = 0;
static void* after_max_heap_ptr = 0;


static Allocation* last_global_allocation = 0;
static void* min_global_alloc_ptr = 0;
static void* after_max_global_alloc_ptr = 0;


static const void* stack_begin_ptr = 0;
int stack_is_accumulative = 0;

static int break_if_dang = 0;
static int break_if_wild = 1;
static int break_if_null = 1;
static int break_if_local = 0;
static int break_if_glob = 1;
static int break_if_violation = 0;

#define PADD(PTR, OFFSET) ((void*)((char*)(PTR) + (OFFSET)))
#define PSUB(PTR, OFFSET) ((void*)((char*)(PTR) - (OFFSET)))
#define PDIFF(PTR1, PTR2) ((CPPTEST_INTEGER)((char*)(PTR1) - (char*)(PTR2)))
#define PUDIFF(PTR1, PTR2) ((CppTest_SizeType)((char*)(PTR1) - (char*)(PTR2)))

static void clearAllocation(Allocation* allocation)
{
    allocation->prev = 0;
    allocation->next = 0;
    allocation->start = 0;
    allocation->after_end = 0;
    allocation->flags = 0U;
    allocation->id = 0U;
}

static void processGlobalAllocation(Allocation* allocation)
{
    if (allocation->start < min_global_alloc_ptr || min_global_alloc_ptr == 0) {
        min_global_alloc_ptr = allocation->start;
    }
    if (allocation->after_end > after_max_global_alloc_ptr) {
        after_max_global_alloc_ptr = allocation->after_end;
    }

    if (last_global_allocation) {
        last_global_allocation->next = allocation;
        allocation->prev = last_global_allocation;
    }
    last_global_allocation = allocation;
}

static void removeAllocation(Allocation* allocation)
{
    cpptestMonitoredMemoryOut(allocation->id);
    localTargetFree(allocation);
    --all_allocations_count;
}

static void pushInvalidAllocation(Allocation* allocation)
{
    if (invalid_allocations_count < max_allowed_invalid_allocations_count) {
        allocation->next = invalid_allocations;
        invalid_allocations = allocation;
        ++invalid_allocations_count;
    } else {
        removeAllocation(allocation);
    }
}

static Allocation* popInvalidAllocation(void)
{
    Allocation* allocation = invalid_allocations;

    if (allocation != 0) {
        invalid_allocations = allocation->next;
        --invalid_allocations_count;
        allocation->prev = 0;
        allocation->next = 0;
    }
    return allocation;
}

static void removeAllocationFromList(Allocation* allocation)
{
    CppTest_SizeType size = PUDIFF(allocation->after_end, allocation->start);

    if (allocation->prev != 0) {
        allocation->prev->next = allocation->next;
    } else {
        first_allocation = allocation->next;
    }
    if (allocation->next != 0) {
        allocation->next->prev = allocation->prev;
    } else {
        last_allocation = allocation->prev;
    }
    allocation->prev = 0;
    allocation->next = 0;
    allocations_size -= size;
    all_allocations_size -= size;
}

static void removeAllocationFromFreeList(Allocation* allocation)
{
    CppTest_SizeType size = PUDIFF(allocation->after_end, allocation->start);

    if (allocation->prev != 0) {
        allocation->prev->next = allocation->next;
    } else {
        first_free_allocation = allocation->next;
    }
    if (allocation->next != 0) {
        allocation->next->prev = allocation->prev;
    } else {
        last_free_allocation = allocation->prev;
    }
    allocation->prev = 0;
    allocation->next = 0;
    
    if ((allocation->flags & MOVED_FLAG) == NO_FLAGS) {
        localTargetFree(allocation->start);
        all_allocations_size -= size;
    }

}


static void addAllocationToList(Allocation* allocation)
{
    CppTest_SizeType size = PUDIFF(allocation->after_end, allocation->start);

    if (size <= CPPTEST_MAX_ALLOWED_ALL_ALLOCATIONS_SIZE) {
        while (all_allocations_size > CPPTEST_MAX_ALLOWED_ALL_ALLOCATIONS_SIZE - size) {
            Allocation* removed = 0;
            if (allocations_size > MAX_EXPECTED_ALLOCATIONS_SIZE) {
                removed = first_allocation;
                removeAllocationFromList(removed);
            } else if (first_free_allocation != 0) {
                removed = first_free_allocation;
                removeAllocationFromFreeList(removed);
            } else {
                removed = first_allocation;
                removeAllocationFromList(removed);
            }
            pushInvalidAllocation(removed);
        }

        allocations_size += size;
        all_allocations_size += size;
        if (allocations_size > allocations_max_size) {
            allocations_max_size = allocations_size;
            if (allocations_max_size <= CPPTEST_MAX_ALLOWED_ALL_ALLOCATIONS_SIZE/2) {
                max_allowed_all_allocations_size = allocations_max_size * 2;
                max_expected_allocations_size = (max_allowed_all_allocations_size / 4) * 3;
                if (max_allowed_all_allocations_size < CPPTEST_MIN_ALLOWED_ALL_ALLOCATIONS_SIZE) {
                    max_allowed_all_allocations_size = CPPTEST_MIN_ALLOWED_ALL_ALLOCATIONS_SIZE;
                }
            } else {
                max_allowed_all_allocations_size = CPPTEST_MAX_ALLOWED_ALL_ALLOCATIONS_SIZE;
                max_expected_allocations_size = MAX_EXPECTED_ALLOCATIONS_SIZE;
            }
        }

        allocation->id = ++last_allocation_id;
        if (last_allocation != 0) {
            allocation->prev = last_allocation;
            last_allocation->next = allocation;
            last_allocation = allocation;
        } else {
            allocation->prev = 0;
            allocation->next = 0;
            first_allocation = allocation;
            last_allocation = allocation;
        }
    }
}

static void addAllocationToFreeList(Allocation* allocation)
{
    CppTest_SizeType size = PUDIFF(allocation->after_end, allocation->start);

    if ((allocation->flags & MOVED_FLAG) == NO_FLAGS) {
        while (all_allocations_size > max_allowed_all_allocations_size - size) {
            Allocation* removed = 0;
            if (allocations_size > max_expected_allocations_size) {
                removed = first_allocation;
                removeAllocationFromList(removed);
            } else if (first_free_allocation != 0) {
                removed = first_free_allocation;
                removeAllocationFromFreeList(removed);
            } else {
                removed = first_allocation;
                removeAllocationFromList(removed);
            }
            pushInvalidAllocation(removed);
        }

        all_allocations_size += size;
    }

    allocation->flags |= FREED_FLAG;
    if (last_free_allocation != 0) {
        allocation->prev = last_free_allocation;
        last_free_allocation->next = allocation;
        last_free_allocation = allocation;
    } else {
        allocation->prev = 0;
        allocation->next = 0;
        first_free_allocation = allocation;
        last_free_allocation = allocation;
    }
}

static void moveAllocationToTheTopOfList(Allocation* allocation)
{
    if (allocation->next != 0) {
        /* Removing */
        if (allocation == first_allocation) {
            first_allocation = allocation->next;
        } else {
            allocation->prev->next = allocation->next;
        }
        allocation->next->prev = allocation->prev;

        /* Adding at end */
        last_allocation->next = allocation;
        allocation->prev = last_allocation;
        allocation->next = 0;
        last_allocation = allocation;
    }
}

static Allocation* getNewAllocation(void)
{
    Allocation* allocation = 0;
    
    if (invalid_allocations != 0) {
        allocation = popInvalidAllocation();
    } else if (all_allocations_count >= MAX_ALLOCATIONS_COUNT) {
        if (allocations_size > MAX_EXPECTED_ALLOCATIONS_SIZE) {
            allocation = first_allocation;
            removeAllocationFromList(allocation);
        } else if (first_free_allocation != 0) {
		    allocation = first_free_allocation;
		    removeAllocationFromFreeList(allocation);
        } else {
            allocation = first_allocation;
            removeAllocationFromList(allocation);
        }
    }

    if (allocation != 0) {
        cpptestMonitoredMemoryOut(allocation->id);
    } else {
        unsigned int tmp;

        allocation = (Allocation*)localTargetMalloc(sizeof(Allocation));
        ++all_allocations_count;

        tmp = all_allocations_count / 4;
        if (tmp > CPPTEST_MAX_ALLOWED_INVALID_ALLOCATIONS_COUNT) {
            max_allowed_invalid_allocations_count = CPPTEST_MAX_ALLOWED_INVALID_ALLOCATIONS_COUNT;
        } else if (tmp > max_allowed_invalid_allocations_count) {
            max_allowed_invalid_allocations_count = tmp;
        }
    }

    if (allocation != 0) {
    	clearAllocation(allocation);
    }
    return allocation;
}


static Allocation* findFreeAllocation(cv_void_ptr ptr)
{
    Allocation* allocation = last_free_allocation;
    Allocation* result = 0;
    while (allocation) {
        if (ptr >= allocation->start &&
            ptr < PADD(allocation->after_end, CPPTEST_ALLOCATION_SUFFIX_SIZE))
        {
            result = allocation;
            break;
        }
        allocation = allocation->prev;
    }
    return result;
}

static Allocation* findAllocation(cv_void_ptr ptr)
{
    Allocation* result = 0;
    
    if (ptr >= min_global_alloc_ptr && ptr < after_max_global_alloc_ptr) {
        Allocation* allocation = last_global_allocation;
        while (allocation) {
            if (ptr >= allocation->start && ptr < allocation->after_end) {
                result = allocation;
                break;
            }
            allocation = allocation->prev;
        }
    }

    if (result == 0 && ptr >= min_heap_ptr && ptr <= after_max_heap_ptr) {
        Allocation* allocation = last_allocation;
        while (allocation) {
            if (ptr >= allocation->start && 
                ptr < PADD(allocation->after_end, CPPTEST_ALLOCATION_SUFFIX_SIZE))
            {
                result = allocation;
                break;
            } else if (ptr == PADD(allocation->after_end, CPPTEST_ALLOCATION_SUFFIX_SIZE)) {
                result = allocation;
            }
            allocation = allocation->prev;
        }
        if (result != 0) {
            moveAllocationToTheTopOfList(result);
        } else {
            result = findFreeAllocation(ptr);
        }
    }
    return result;
}

static void processNewAllocation(Allocation* allocation)
{
    if (allocation->start < min_heap_ptr || min_heap_ptr == 0) {
        min_heap_ptr = allocation->start;
    }
    if (PADD(allocation->after_end, CPPTEST_ALLOCATION_SUFFIX_SIZE) > after_max_heap_ptr) {
        after_max_heap_ptr = PADD(allocation->after_end, CPPTEST_ALLOCATION_SUFFIX_SIZE);
    }
    addAllocationToList(allocation);
}

static void processFreeingAllocation(Allocation* allocation)
{
    CppTest_SizeType size = PUDIFF(allocation->after_end, allocation->start);

    cpptestMemset(allocation->start, UNINITIALIZED_CHAR_VALUE, size);
	removeAllocationFromList(allocation);
    addAllocationToFreeList(allocation);
}

static void reportViolation(unsigned int vid, const char* file, unsigned int line)
{
    cpptestViolation(vid, file, line, break_if_violation);
}

static void reportAccessViolation(unsigned int vid, Allocation* allocation, cv_void_ptr ptr, CPPTEST_INTEGER offset, 
        unsigned int elemSize, const char* file, unsigned int line)
{
    CPPTEST_INTEGER ptr_offset = 0;
    int do_break = 0;

    if (allocation != 0) {
        ptr_offset = PDIFF(ptr, allocation->start);
    } else {
        ptr_offset = PDIFF(ptr, 0);
    }

    switch (vid & 0xFFF0U) {
        case  0xA510U:
            do_break = break_if_dang;
            break;
        case  0xA520U:
            do_break = break_if_wild;
            break;
        case  0xA530U:
            do_break = break_if_null;
            break;
        default:
        	break;
    }
    if (!do_break) {
        switch (vid) {
            case CPPTEST_FREEING_LOCAL_MEMORY_VIOLATION:
            case CPPTEST_REALLOC_LOCAL_POINTER_VIOLATION:
                do_break = break_if_local;
                break;
            case CPPTEST_FREEING_GLOBAL_MEMORY_VIOLATION:
            case CPPTEST_REALLOC_GLOBAL_POINTER_VIOLATION:
                do_break = break_if_glob;
                break;
            default:
            	break;
        }
    }
    if (!do_break) {
        do_break = break_if_violation;
    }

    cpptestAccessViolation(vid, file, line, allocation ? allocation->id : 0, ptr_offset, offset, elemSize, do_break);
}

static int isStackPointer(const void* ptr)
{
    int result = 0;
    if (stack_begin_ptr != 0) {
        if (stack_is_accumulative) {
            if (ptr >= stack_begin_ptr && ptr <= (const void*)&ptr) {
                result = 1;
            }
        } else {
            if (ptr <= stack_begin_ptr && ptr >= (const void*)&ptr) {
                result = 1;
            }
        }
    }
    return result;
}

static CPPTEST_INTEGER getCorruptedOffset(const Allocation* allocation)
{
	CPPTEST_INTEGER result = 0;
	unsigned int suffix_iterator = 0U;
    char* suffix_ptr = (char*)allocation->after_end;
    
    for (; suffix_iterator < CPPTEST_ALLOCATION_SUFFIX_SIZE; ++suffix_iterator) {
    	if (*suffix_ptr != UNINITIALIZED_CHAR_VALUE) {
    		result = PDIFF(suffix_ptr, allocation->start);
            break; /* parasoft-suppress CODSTA-08 "accepted" */ 
        }
        ++suffix_ptr;
    }
    return result;
}


static void cpptest_check_cstring(const char* str, const char* file, unsigned int line)
{
    if (str == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_R_VIOLATION, 0, 0, 0, 1U, file, line);
    } else {
        Allocation* allocation = findAllocation((void*)str);
        if (allocation != 0) {
            if ((void*)str < allocation->start || (void*)str >= allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_R_VIOLATION, allocation, (cv_void_ptr)str, 0, 1U, file, line);
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_R_VIOLATION, allocation, (cv_void_ptr)str, 0, 1U, file, line);
            } else {
                CppTest_SizeType max_len = PUDIFF(allocation->after_end, str);

                if ((allocation->flags & WROTE_FLAG) == NO_FLAGS) {
                    if (*str == UNINITIALIZED_CHAR_VALUE) {
                        reportAccessViolation(CPPTEST_READING_UNINITIALIZED_MEMORY_VIOLATION, allocation, (cv_void_ptr)str, 0, 1U, file, line);
                    } else {
                        /* Block were writed in library. */
                        allocation->flags |= WROTE_FLAG;
                    }
                }
                allocation->flags |= READ_FLAG;
                while (max_len > 0U && *str != 0) {
                    --max_len;
                    ++str;
                }
                if (max_len == 0U) {
                    CPPTEST_INTEGER offset = PDIFF(allocation->after_end, str);
                    reportAccessViolation(CPPTEST_OUT_OF_RANGE_R_VIOLATION, allocation, (cv_void_ptr)str, offset, 1U, file, line);
                }
            }
        }
    }
}

/*--------------------------------------------------------------------------------------------
 * Internal runtime API (function used in other runtime source files, local*)
 *------------------------------------------------------------------------------------------*/

void localMemoryAnalysisTestCaseStart(void)
{
    allocation_id_before_test_case = last_allocation_id;
}

void localMemoryAnalysisTestCaseEnd(void)
{
    allocation_id_before_test_case = INVALID_ALLOC_ID;
}

void localInitializeMemoryAnalysis(void)
{
    break_if_dang = cpptestGetBoolPropertyEx("memory.break_if_dang", 0);
    break_if_wild = cpptestGetBoolPropertyEx("memory.break_if_wild", 1);
    break_if_null = cpptestGetBoolPropertyEx("memory.break_if_null", 1);
    break_if_local = cpptestGetBoolPropertyEx("memory.break_if_local", 0);
    break_if_glob = cpptestGetBoolPropertyEx("memory.break_if_glob", 1);
    break_if_violation = cpptestGetBoolPropertyEx("memory.break_if_violation", 0);
}

void localFinalizeMemoryAnalysis(void)
{
    Allocation *allocation = 0;

    while (first_allocation) {
        allocation = first_allocation;
        removeAllocationFromList(allocation);
        localTargetFree(allocation);
    }

    while (first_free_allocation) {
        allocation = first_free_allocation;
        removeAllocationFromFreeList(allocation);
        localTargetFree(allocation);
    }

    while (invalid_allocations) {
        allocation = popInvalidAllocation();
        localTargetFree(allocation);
    }
}

/*--------------------------------------------------------------------------------------------
 * Functions from runtime API (cpptest*)
 *------------------------------------------------------------------------------------------*/

void* CDECL_CALL cpptest_malloc(unsigned int size, const char* file, unsigned int line)
{
    void *ptr = (void*)0;

#define MALLOC_CALL localTargetMalloc(size)
    INITIALIZED_RUNTIME_REQUIRED(MALLOC_CALL)
#undef MALLOC_CALL

    if (size == 0U) {
        reportViolation(CPPTEST_MALLOC_SIZE_ZERO_VIOLATION, file, line);
    } else {
        if (size > CPPTEST_UINT_MAX - CPPTEST_ALLOCATION_SUFFIX_SIZE) {
            ptr = localTargetMalloc(size);
        } else {
    	    ptr = localTargetMalloc(size + CPPTEST_ALLOCATION_SUFFIX_SIZE);
    	    if (ptr != 0) {
    		    Allocation* allocation = getNewAllocation();
    		    if (allocation != 0) {
    			    allocation->start = ptr;
    			    allocation->after_end = (char*)ptr + size;
    			    allocation->flags = NO_FLAGS;
    			    processNewAllocation(allocation);
                    cpptestMemoryAllocCall(file, line, allocation->id, size, 1U);
                    cpptestMemset(ptr, UNINITIALIZED_CHAR_VALUE, size + CPPTEST_ALLOCATION_SUFFIX_SIZE);
    		    }
            } /* parasoft-suppress BD-RES-LEAKS "accepted" */
        }
    }
    return ptr;
}

void* CDECL_CALL cpptest_calloc(unsigned int elements, unsigned int elem_size, const char* file, unsigned int line)
{
    void *ptr = (void*)0;

#define CALLOC_CALL localTargetCalloc(elements, elem_size)
    INITIALIZED_RUNTIME_REQUIRED(CALLOC_CALL)
#undef CALLOC_CALL

    if (elements == 0U) {
        reportViolation(CPPTEST_CALLOC_ELEMENTS_ZERO_VIOLATION, file, line);
    } else if (elem_size == 0U) {
        reportViolation(CPPTEST_CALLOC_SIZE_ZERO_VIOLATION, file, line);
    } else {
        CppTest_SizeType size = elements * elem_size;

        if (size > CPPTEST_UINT_MAX - CPPTEST_ALLOCATION_SUFFIX_SIZE) {
            ptr = localTargetCalloc(elements, elem_size);
        } else {
            ptr = localTargetCalloc(size + CPPTEST_ALLOCATION_SUFFIX_SIZE, 1U);

            if (ptr != 0) {
                Allocation* allocation = getNewAllocation();

                if (allocation != 0) {
        	        allocation->start = ptr;
        	        allocation->after_end = (char*)ptr + size;
                    cpptestMemset(allocation->after_end, UNINITIALIZED_CHAR_VALUE, CPPTEST_ALLOCATION_SUFFIX_SIZE);
        	        allocation->flags = WROTE_FLAG;
        	        processNewAllocation(allocation);
                    cpptestMemoryAllocCall(file, line, allocation->id, elements, elem_size);
                }
            } /* parasoft-suppress BD-RES-LEAKS "accepted" */
        }
    }
    return ptr;
}


void* CDECL_CALL cpptest_realloc(void* ptr, unsigned int new_size, const char* file, unsigned int line)
{
    void *new_ptr = (void*)0;

#define REALLOC_CALL localTargetRealloc(ptr, new_size)
    INITIALIZED_RUNTIME_REQUIRED(REALLOC_CALL)
#undef REALLOC_CALL

    if (new_size == 0U) {
         reportViolation(CPPTEST_REALLOC_SIZE_ZERO_VIOLATION, file, line);
    } else if (ptr == 0) {
        new_ptr = cpptest_malloc(new_size, file, line);
    } else {
        Allocation* allocation = findAllocation(ptr);
        Allocation* new_allocation = 0;
        unsigned int old_size = 0U;
        unsigned int old_alloc_id = 0U;
        char* uninitialized_start = 0;
        unsigned int uninitialized_size = 0U;
        unsigned int flags = 0U;
        int isHeapPtr = 1;
        
        if (allocation != 0) {
            if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_REALLOC_DANGLING_POINTER_VIOLATION, allocation, ptr, 0, 1U, file, line);
                removeAllocationFromFreeList(allocation);
                pushInvalidAllocation(allocation);
            } else if ((allocation->flags & GLOBAL_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_REALLOC_GLOBAL_POINTER_VIOLATION, allocation, ptr, 0, 1U, file, line);
                isHeapPtr = 0;
            } else if (allocation->start != ptr) {
                reportAccessViolation(CPPTEST_REALLOC_ILLEGAL_POINTER_VIOLATION, allocation, ptr, 0, 1U, file, line);
                removeAllocationFromList(allocation);
                pushInvalidAllocation(allocation);
            } else {
                old_size = (unsigned int)PUDIFF(allocation->after_end, ptr);
                old_alloc_id = allocation->id;
            }
        } else if (isStackPointer(ptr)) {
            reportViolation(CPPTEST_REALLOC_LOCAL_POINTER_VIOLATION, file, line);
            isHeapPtr = 0;
        }
        if (new_size > CPPTEST_UINT_MAX - CPPTEST_ALLOCATION_SUFFIX_SIZE) {
            new_ptr = localTargetRealloc(ptr, new_size);
            if ((allocation != 0) && isHeapPtr) {
                removeAllocationFromList(allocation);
                pushInvalidAllocation(allocation);
            }
        } else {
            new_ptr = localTargetRealloc(ptr, new_size + CPPTEST_ALLOCATION_SUFFIX_SIZE);
            if (!isHeapPtr && (new_ptr == ptr)) {
                /* realloc just returns old pointer */
            } else if (new_ptr != 0) {
                if (old_alloc_id != 0U) {
                    /* Realloc of known allocation. */
                    if (new_ptr == ptr) {
                        /* Old block was not moved. */
                        new_allocation = allocation;
                        removeAllocationFromList(allocation);
                    } else {
                        /* Old block was copied and deallocated. */
                        allocation->flags |= MOVED_FLAG;
                        removeAllocationFromList(allocation);
                        addAllocationToFreeList(allocation);
                        flags = (allocation->flags & (READ_FLAG | WROTE_FLAG));
                    }
                } else {
                    /* Realloc of unknown allocation. */
                    flags |= (READ_FLAG | WROTE_FLAG);
                }
                if (new_allocation == 0) {
                    new_allocation = getNewAllocation();
                }

                if (new_allocation != 0) {
        	        new_allocation->start = new_ptr;
        	        new_allocation->after_end = (char*)new_allocation->start + new_size;
        	        new_allocation->flags = flags;
        	        processNewAllocation(new_allocation);
                    cpptestMemoryReallocCall(file, line, old_alloc_id, new_allocation->id, new_size, 1U);
        	        if (old_size != 0U && old_size < new_size) {
        		        uninitialized_start = (char*)new_allocation->start + old_size;
        		        uninitialized_size = (unsigned int)(new_size - old_size + CPPTEST_ALLOCATION_SUFFIX_SIZE);
        	        } else {
        		        uninitialized_start = (char*)new_allocation->after_end;
        		        uninitialized_size = CPPTEST_ALLOCATION_SUFFIX_SIZE;
        	        }
                    cpptestMemset(uninitialized_start, UNINITIALIZED_CHAR_VALUE, uninitialized_size);
                }
            }
        }
    }
    return new_ptr;
}

void CDECL_CALL cpptest_free(void* ptr, const char* file, unsigned int line)
{
    int do_free = 1;
    
    INITIALIZED_RUNTIME_REQUIRED(NO_RETURN_VALUE)

    if (ptr == 0) {
        reportViolation(CPPTEST_FREEING_NULL_POINTER_VIOLATION, file, line);
    } else {
        Allocation* allocation = findAllocation(ptr);

        if (allocation != 0) {
            if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_FREEING_DANGLING_POINTER_VIOLATION, allocation, ptr, 0, 1U, file, line);
                if ((allocation->flags & MOVED_FLAG) == NO_FLAGS) {
                    do_free = 0;
                }
            } else if ((allocation->flags & GLOBAL_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_FREEING_GLOBAL_MEMORY_VIOLATION, allocation, ptr, 0, 1U, file, line);
                do_free = 0;
            } else if (allocation->start != ptr) {
                reportAccessViolation(CPPTEST_FREEING_MEMORY_ILLEGALLY_VIOLATION, allocation, ptr, 0, 1U, file, line);
                /* Move allocation to invalid allocations. */
            } else {
                if ((allocation->flags & OVERFLOW_FLAG) == NO_FLAGS) {
                    CPPTEST_INTEGER corruptedOffset = getCorruptedOffset(allocation);
                    if (corruptedOffset != 0) {
                        reportAccessViolation(CPPTEST_FREEING_CORRUPTED_MEMORY_VIOLATION, allocation, ptr,
                                corruptedOffset, 1U, file, line);
                    }
                }
                cpptestMemoryFreeCall(file, line, allocation->id);
                processFreeingAllocation(allocation);
                do_free = 0;
            }
        } else if (isStackPointer(ptr)) {
            reportViolation(CPPTEST_FREEING_LOCAL_MEMORY_VIOLATION, file, line);
        }
    }
    if (do_free) {
        localTargetFree(ptr);
    }
}

void* CDECL_CALL cpptest_memset(void *ptr, int value, unsigned int size, const char* file, unsigned int line)
{
#define MEMSET_CALL memset(ptr, value, size)
    INITIALIZED_RUNTIME_REQUIRED(MEMSET_CALL)
#undef MEMSET_CALL

    if (size > 0U) {
        cpptest_dereference_w(ptr, 1U, size, file, line);
    }
    return memset(ptr, value, size);
}

void* CDECL_CALL cpptest_memcpy(void *destination, const void *source, unsigned int size, const char* file, unsigned int line)
{
#define MEMCPY_CALL memcpy(destination, source, size)
    INITIALIZED_RUNTIME_REQUIRED(MEMCPY_CALL)
#undef MEMCPY_CALL

    if (size > 0U) {
        cpptest_dereference_r(source, 1U, size, file, line);
        cpptest_dereference_w(destination, 1U, size, file, line);
    }
    return memcpy(destination, source, size);
}

char* CDECL_CALL cpptest_strcpy(char *destination, const char *source, const char* file, unsigned int line)
{
#define STRCPY_CALL strcpy(destination, source)
    INITIALIZED_RUNTIME_REQUIRED(STRCPY_CALL)
#undef STRCPY_CALL

    cpptest_check_cstring(source, file, line);
    if (source != 0) {
        cpptest_dereference_w(destination, 1U, cpptestStrLen(source) + 1U, file, line);
        return strcpy(destination, source);
    } else {
        return destination;
    }
}

void* CDECL_CALL cpptest_padd_subsc(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line)
{
    void *real_ptr = (void*)((char*)ptr + offset * (int)elemSize);

    INITIALIZED_RUNTIME_REQUIRED(real_ptr)
    
    if (ptr == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_A_VIOLATION, 0, ptr, offset, elemSize, file, line);
    } else {
        Allocation* allocation = 0;

        allocation = findAllocation(ptr);
        if (allocation == 0) {
            allocation = findAllocation(real_ptr);
        }
        if (allocation != 0) {
            if (real_ptr < allocation->start || PADD(real_ptr, elemSize) > allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_AI_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_A_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            }
        }
    }
    return real_ptr;
}

void* CDECL_CALL cpptest_padd_subsc_r(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line)
{
    void *real_ptr = (void*)((char*)ptr + offset * (int)elemSize);

    INITIALIZED_RUNTIME_REQUIRED(real_ptr)
    
    if (ptr == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_A_VIOLATION, 0, ptr, offset, elemSize, file, line);
    } else {
        Allocation* allocation = 0;

        allocation = findAllocation(ptr);
        if (allocation == 0) {
            allocation = findAllocation(real_ptr);
        }
        if (allocation != 0) {
            if (real_ptr < allocation->start || PADD(real_ptr, elemSize) > allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_RA_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_A_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else {
                if ((allocation->flags & WROTE_FLAG) == NO_FLAGS) {
                    if (*(char*)real_ptr == UNINITIALIZED_CHAR_VALUE) {
                        reportAccessViolation(CPPTEST_READING_UNINITIALIZED_MEMORY_VIOLATION, allocation, ptr, offset, elemSize, file, line);
                    } else {
                        /* Block were writed in library. */
                        allocation->flags |= WROTE_FLAG;
                    }
                }
                allocation->flags |= READ_FLAG;
            }
        }
    }
    return real_ptr;
}

void* CDECL_CALL cpptest_padd_subsc_w(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line)
{
    void *real_ptr = (void*)((char*)ptr + offset * (int)elemSize);

    INITIALIZED_RUNTIME_REQUIRED(real_ptr)
    
    if (ptr == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_A_VIOLATION, 0, ptr, offset, elemSize, file, line);
    } else {
        Allocation* allocation = 0;

        allocation = findAllocation(ptr);
        if (allocation == 0) {
            allocation = findAllocation(real_ptr);
        }
        if (allocation != 0) {
            if (real_ptr < allocation->start || PADD(real_ptr, elemSize) > allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_WA_VIOLATION, allocation, ptr, offset, elemSize, file, line);
                allocation->flags |= OVERFLOW_FLAG;
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_A_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else {
                allocation->flags |= WROTE_FLAG;
            }
        }
    }
    return real_ptr;
}

void* CDECL_CALL cpptest_padd_subsc_rw(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line)
{
    void *real_ptr = (void*)((char*)ptr + offset * (int)elemSize);

    INITIALIZED_RUNTIME_REQUIRED(real_ptr)
    
    if (ptr == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_A_VIOLATION, 0, ptr, offset, elemSize, file, line);
    } else {
        Allocation* allocation = 0;

        allocation = findAllocation(ptr);
        if (allocation == 0) {
            allocation = findAllocation(real_ptr);
        }
        if (allocation != 0) {
            if (real_ptr < allocation->start || PADD(real_ptr, elemSize) > allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_RWA_VIOLATION, allocation, ptr, offset, elemSize, file, line);
                allocation->flags |= OVERFLOW_FLAG;
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_A_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else {
                if ((allocation->flags & WROTE_FLAG) == NO_FLAGS) {
                    if (*(char*)real_ptr == UNINITIALIZED_CHAR_VALUE) {
                        reportAccessViolation(CPPTEST_READING_UNINITIALIZED_MEMORY_VIOLATION, allocation, ptr, offset, elemSize, file, line);
                    } else {
                        /* Block were writed in library. */
                        allocation->flags |= WROTE_FLAG;
                    }
                }
                allocation->flags |= READ_FLAG;
                allocation->flags |= WROTE_FLAG;
            }
        }
    }
    return real_ptr;
}


void* CDECL_CALL cpptest_padd_dereference(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line)
{
    void *real_ptr = (void*)((char*)ptr + offset * (int)elemSize);

    INITIALIZED_RUNTIME_REQUIRED(real_ptr)
    
    if (ptr == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_D_VIOLATION, 0, ptr, offset, elemSize, file, line);
    } else {
        Allocation* allocation = 0;

        allocation = findAllocation(ptr);
        if (allocation == 0) {
            allocation = findAllocation(real_ptr);
        }
        if (allocation != 0) {
            if (real_ptr < allocation->start || PADD(real_ptr, elemSize) > allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_D_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_D_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            }
        }
    }
    return real_ptr;
}

void* CDECL_CALL cpptest_padd_dereference_r(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line)
{
    void *real_ptr = (void*)((char*)ptr + offset * (int)elemSize);

    INITIALIZED_RUNTIME_REQUIRED(real_ptr)
    
    if (ptr == 0) {
        if (offset == 0) {
            reportAccessViolation(CPPTEST_NULL_POINTER_R_VIOLATION, 0, ptr, offset, elemSize, file, line);
        } else {
            reportAccessViolation(CPPTEST_WILD_POINTER_R_VIOLATION, 0, ptr, offset, elemSize, file, line);
        }
    } else {
        Allocation* allocation = 0;

        allocation = findAllocation(ptr);
        if (allocation == 0) {
            allocation = findAllocation(real_ptr);
        }
        if (allocation != 0) {
            if (real_ptr < allocation->start || PADD(real_ptr, elemSize) > allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_R_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_R_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else {
                if ((allocation->flags & WROTE_FLAG) == NO_FLAGS) {
                    if (*(char*)real_ptr == UNINITIALIZED_CHAR_VALUE) {
                        reportAccessViolation(CPPTEST_READING_UNINITIALIZED_MEMORY_VIOLATION, allocation, ptr, offset, elemSize, file, line);
                    } else {
                        /* Block were writed in library. */
                        allocation->flags |= WROTE_FLAG;
                    }
                }
                allocation->flags |= READ_FLAG;
            }
        }
    }
    return real_ptr;
}

void* CDECL_CALL cpptest_padd_dereference_w(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line)
{
    void *real_ptr = (void*)((char*)ptr + offset * (int)elemSize);

    INITIALIZED_RUNTIME_REQUIRED(real_ptr)
    
    if (ptr == 0) {
        if (offset == 0) {
            reportAccessViolation(CPPTEST_NULL_POINTER_W_VIOLATION, 0, ptr, offset, elemSize, file, line);
        } else {
            reportAccessViolation(CPPTEST_WILD_POINTER_W_VIOLATION, 0, ptr, offset, elemSize, file, line);
        }
    } else {
        Allocation* allocation = 0;

        allocation = findAllocation(ptr);
        if (allocation == 0) {
            allocation = findAllocation(real_ptr);
        }
        if (allocation != 0) {
            if (real_ptr < allocation->start || PADD(real_ptr, elemSize) > allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_W_VIOLATION, allocation, ptr, offset, elemSize, file, line);
                allocation->flags |= OVERFLOW_FLAG;
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_W_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else {
                allocation->flags |= WROTE_FLAG;
            }
        }
    }
    return real_ptr;
}

void* CDECL_CALL cpptest_padd_dereference_rw(cv_void_ptr ptr, int offset, unsigned int elemSize, const char* file, unsigned int line)
{
    void *real_ptr = (void*)((char*)ptr + offset * (int)elemSize);

    INITIALIZED_RUNTIME_REQUIRED(real_ptr)
    
    if (ptr == 0) {
        if (offset == 0) {
            reportAccessViolation(CPPTEST_NULL_POINTER_RW_VIOLATION, 0, ptr, offset, elemSize, file, line);
        } else {
            reportAccessViolation(CPPTEST_WILD_POINTER_RW_VIOLATION, 0, ptr, offset, elemSize, file, line);
        }
    } else {
        Allocation* allocation = 0;

        allocation = findAllocation(ptr);
        if (allocation == 0) {
            allocation = findAllocation(real_ptr);
        }
        if (allocation != 0) {
            if (real_ptr < allocation->start || PADD(real_ptr, elemSize) > allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_RW_VIOLATION, allocation, ptr, offset, elemSize, file, line);
                allocation->flags |= OVERFLOW_FLAG;
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_RW_VIOLATION, allocation, ptr, offset, elemSize, file, line);
            } else {
                if ((allocation->flags & WROTE_FLAG) == NO_FLAGS) {
                    if (*(char*)real_ptr == UNINITIALIZED_CHAR_VALUE) {
                        reportAccessViolation(CPPTEST_READING_UNINITIALIZED_MEMORY_VIOLATION, allocation, ptr, offset, elemSize, file, line);
                    } else {
                        /* Block were writed in library. */
                        allocation->flags |= WROTE_FLAG;
                    }
                }
                allocation->flags |= READ_FLAG;
                allocation->flags |= WROTE_FLAG;
            }
        }
    }
    return real_ptr;
}


void* CDECL_CALL cpptest_dereference(cv_void_ptr ptr, unsigned int elemSize, const char* file, unsigned int line)
{
    INITIALIZED_RUNTIME_REQUIRED((void*)ptr)
    
    if (ptr == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_D_VIOLATION, 0, ptr, 0, elemSize, file, line);
    } else {
        Allocation* allocation = findAllocation(ptr);

        if (allocation != 0) {
            if (ptr < allocation->start || PADD(ptr, elemSize) > allocation->after_end) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_D_VIOLATION, allocation, ptr, 0, elemSize, file, line);
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_D_VIOLATION, allocation, ptr, 0, elemSize, file, line);
            }
        }
    }
    return (void*)ptr;
}


void* CDECL_CALL cpptest_dereference_r(
        cv_void_ptr ptr, unsigned int elemSize, unsigned int elemCount, const char* file, unsigned int line)
{
    INITIALIZED_RUNTIME_REQUIRED((void*)ptr)

    if (ptr == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_R_VIOLATION, 0, ptr, 0, elemSize, file, line);
    } else {
        Allocation* allocation = findAllocation(ptr);

        if (allocation != 0) {
            if (ptr < allocation->start) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_R_VIOLATION, allocation, ptr, 0, elemSize, file, line);
            } else if (PADD(ptr, elemSize * elemCount) > allocation->after_end) {
                CPPTEST_INTEGER invalidOffset = PDIFF(allocation->after_end, ptr)/elemSize;
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_R_VIOLATION, allocation, ptr, invalidOffset, elemSize, file, line);
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_R_VIOLATION, allocation, ptr, 0, elemSize, file, line);
            } else {
                if ((allocation->flags & WROTE_FLAG) == NO_FLAGS) {
                    if (*(char*)ptr == UNINITIALIZED_CHAR_VALUE) {
                        reportAccessViolation(CPPTEST_READING_UNINITIALIZED_MEMORY_VIOLATION, allocation, ptr, 0, elemSize, file, line);
                    } else {
                        /* Block were writed in library. */
                        allocation->flags |= WROTE_FLAG;
                    }
                }
                allocation->flags |= READ_FLAG;
            }
        }
    }
    return (void*)ptr;
}


void* CDECL_CALL cpptest_dereference_w(
        cv_void_ptr ptr, unsigned int elemSize, unsigned int elemCount, const char* file, unsigned int line)
{
    INITIALIZED_RUNTIME_REQUIRED((void*)ptr)
    
    if (ptr == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_W_VIOLATION, 0, ptr, 0, elemSize, file, line);
    } else {
        Allocation* allocation = findAllocation(ptr);
        
        if (allocation != 0) {
            if (ptr < allocation->start) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_W_VIOLATION, allocation, ptr, 0, elemSize, file, line);
                allocation->flags |= OVERFLOW_FLAG;
            } else if (PADD(ptr, elemSize * elemCount) > allocation->after_end) {
                CPPTEST_INTEGER invalidOffset = PDIFF(allocation->after_end, ptr)/elemSize;
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_W_VIOLATION, allocation, ptr, invalidOffset, elemSize, file, line);
                allocation->flags |= OVERFLOW_FLAG;
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_W_VIOLATION, allocation, ptr, 0, elemSize, file, line);
            } else {
                allocation->flags |= WROTE_FLAG;
            }
        }
    }
    return (void*)ptr;
}


void* CDECL_CALL cpptest_dereference_rw(
        cv_void_ptr ptr, unsigned int elemSize, unsigned int elemCount, const char* file, unsigned int line)
{
    INITIALIZED_RUNTIME_REQUIRED((void*)ptr)
    
    if (ptr == 0) {
        reportAccessViolation(CPPTEST_NULL_POINTER_RW_VIOLATION, 0, ptr, 0, elemSize, file, line);
    } else {
        Allocation* allocation = findAllocation(ptr);
        
        if (allocation != 0) {
            if (ptr < allocation->start) {
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_RW_VIOLATION, allocation, ptr, 0, elemSize, file, line);
                allocation->flags |= OVERFLOW_FLAG;
            } else if (PADD(ptr, elemSize * elemCount) > allocation->after_end) {
                CPPTEST_INTEGER invalidOffset = PDIFF(allocation->after_end, ptr)/elemSize;
                reportAccessViolation(CPPTEST_OUT_OF_RANGE_RW_VIOLATION, allocation, ptr, invalidOffset, elemSize, file, line);
                allocation->flags |= OVERFLOW_FLAG;
            } else if ((allocation->flags & FREED_FLAG) != NO_FLAGS) {
                reportAccessViolation(CPPTEST_DANGLING_POINTER_RW_VIOLATION, allocation, ptr, 0, elemSize, file, line);
            } else {
                if ((allocation->flags & WROTE_FLAG) == NO_FLAGS) {
                    if (*(char*)ptr == UNINITIALIZED_CHAR_VALUE) {
                        reportAccessViolation(CPPTEST_READING_UNINITIALIZED_MEMORY_VIOLATION, allocation, ptr, 0, elemSize, file, line);
                    } else {
                        /* Block were writed in library. */
                        allocation->flags |= WROTE_FLAG;
                    }
                }
                allocation->flags |= READ_FLAG;
                allocation->flags |= WROTE_FLAG;
            }
        }
    }
    return (void*)ptr;
}

void CDECL_CALL cpptest_register_global_array(cv_void_ptr ptr, const char* var_name, unsigned int size, 
        const char* file, unsigned int line)
{
    Allocation* allocation = 0;

    INITIALIZED_RUNTIME_REQUIRED(NO_RETURN_VALUE)

    allocation = (Allocation*)localTargetMalloc(sizeof(Allocation));

    if (allocation != 0) {
        clearAllocation(allocation);
        allocation->start = (void*)ptr;
        allocation->after_end = (char*)ptr + size;
        allocation->flags = READ_FLAG | WROTE_FLAG | GLOBAL_FLAG;
        allocation->id = ++last_allocation_id;
        
        cpptestSendChunk(CPPTEST_MSG_GLOBAL_MEMORY_ALLOC, /*hasArguments=*/1);
        cpptestSendUIntArgument(CPPTEST_ARG_ALLOCATION_ID, allocation->id);
        cpptestSendStringArgument(CPPTEST_ARG_VARIABLE_FULL_NAME, var_name);
        cpptestSendUIntArgument(CPPTEST_ARG_NUMBER_OF_ELEMENTS, size);
        cpptestSendStringArgument(CPPTEST_ARG_DECL_FILE, file);
        cpptestSendUIntArgument(CPPTEST_ARG_DECL_LINE, line);
        cpptestSendLastArgument();

        processGlobalAllocation(allocation);
    }
}



void CDECL_CALL cpptestCheckMemoryLeaks(const char* file, unsigned int line, int isAssert)
{
    Allocation* allocation = first_allocation;
    int anyLeaks = 0;
    
    INITIALIZED_RUNTIME_REQUIRED(NO_RETURN_VALUE)
    
    while (allocation) {
        if (allocation_id_before_test_case == INVALID_ALLOC_ID ||
            allocation_id_before_test_case < allocation->id)
        {
            if ((allocation->flags & LEAK_REPORTED_FLAG) == NO_FLAGS) {
                cpptestMemoryLeak(allocation->id);
                allocation->flags |= LEAK_REPORTED_FLAG;
            }
            anyLeaks = 1;
        }
        allocation = allocation->next;
    }
    if (isAssert && anyLeaks) {
        cpptestMemoryLeakAssertionFailed(file, line);
    }
}



int CDECL_CALL cpptest_enter_routine(void *stack_ptr)
{
    int internal_var = 0;
    CPPTEST_INTEGER diff = PDIFF(&internal_var, stack_ptr);
    stack_ptr = PSUB(stack_ptr, 3 * diff);

    if (stack_begin_ptr == 0) {
        /* First call to instrumented routine */
        /* Stack begin may not be a real stack begin. */
        /* TODO: threads. */
        stack_begin_ptr = stack_ptr;
        stack_is_accumulative = ((diff > 0) ? 1 : 0);
    } else if (stack_is_accumulative) {
        if (stack_ptr < stack_begin_ptr) {
            stack_begin_ptr = stack_ptr;
        }
    } else {
        if (stack_ptr > stack_begin_ptr) {
            stack_begin_ptr = stack_ptr;
        }
    }
    return 0;
}

#endif /* CPPTEST_MEMORY_ANALYSIS_ENABLED */
