/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_common.h"

#if CPPTEST_ALLOC_IMPL

#include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */

/** The available space (heap size).
 * Specified in bytes, but allocated in words, such that the word is like
 * a cluster of allocation.
 * The provided amount has to be divisible by 8 * internal WORD_SIZE.
 */
#define CPPTEST_ALLOC_SPACE_SIZE 12288U /* 12U * 1024U bytes */

/** The maximal number of chunks (handles) that may be allocated. */
#define CPPTEST_ALLOC_CHUNKS_NO 100U

/** The word's size (see description of CPPTEST_ALLOC_SPACE_SIZE). */
#define WORD_SIZE 4U /* bytes */

/** Size of the memory usage map (not to be adjusted). */
#define MAP_SIZE CPPTEST_ALLOC_SPACE_SIZE/WORD_SIZE/8U /* bytes */

/** Constructs a byte-sized bitmask with sequence of ones starting at
 * the start_bit position and of specified bits length. */
#define BYTE_MASK(start_bit, bits) (one_rows[(bits)] >> (start_bit))

/** Aligns a number (address) on word boundary
 (rounds up to nearest word multiple). */
#define ALIGN(v) ((v) / (WORD_SIZE) + (((v) % (WORD_SIZE)) && 1))

/** Convenience macro assigning a chunk of space. */
#define ASSIGN_CHUNK(c, _start, _size) \
    (c).assigned = 1; \
    (c).start = _start; \
    (c).size = _size; \
    ++chunks_assigned

/** Convenience macro releasing a chunk of space. */
#define RELEASE_CHUNK(c) \
    (c).assigned = 0; \
    --chunks_assigned


/** Convenience byte type. */
typedef unsigned char byte;

/** Ones rows for bit masks (see BYTE_MASK description) */
static const byte one_rows[] = {
    /* 0 */ 0x00,
    /* 1 */ 0x80,
    /* 2 */ 0xC0,
    /* 3 */ 0xE0,
    /* 4 */ 0xF0,
    /* 5 */ 0xF8,
    /* 6 */ 0xFC,
    /* 7 */ 0xFE,
    /* 8 */ 0xFF
};

/** The chunk (memory handle). */
typedef struct
{
    CppTest_SizeType start; /* word offset */
    CppTest_SizeType size; /* words */
    char assigned;
} chunk_t;


/** The space (heap). */
static byte space[CPPTEST_ALLOC_SPACE_SIZE];

/** Array of chunk's slots. */
static chunk_t chunks[CPPTEST_ALLOC_CHUNKS_NO];

/** Assigned chunks' counter. */
static unsigned chunks_assigned = 0U;


/** Internal initialization. */ 
static void init(void) {
    static int initialized = 0;

    if (!initialized) {
        cpptestMemset(chunks, 0, CPPTEST_ALLOC_CHUNKS_NO * sizeof(chunk_t));
        initialized = 1;
    }
}


/** Returns the 1st free chunk slot. */
static chunk_t* getFreeChunk(void)
{
    const chunk_t* const ceptr = chunks + CPPTEST_ALLOC_CHUNKS_NO;
    chunk_t* cptr;

    init();

    for (cptr = chunks; cptr < ceptr; ++cptr) {
        if (!(cptr->assigned)) {
            return cptr;
        }
    }

    return 0;
}


/** Searches for and returns this assigned chunk which describes
 the memory allocated at specified start offset. */
static chunk_t* getChunk(CppTest_SizeType start)
{
    unsigned i = chunks_assigned;
    const chunk_t* const ceptr = chunks + CPPTEST_ALLOC_CHUNKS_NO;
    chunk_t* cptr;

    init();

    for (cptr = chunks; i && (cptr < ceptr); ++cptr) {
        if (cptr->assigned) {
            if (cptr->start == start) {
                return cptr;
            }
            --i;
        }
    }

    return 0;
}

/** Fills the bits of memory starting at the pointed byte and specified
 start_bit no. with provided number of ones. */
static void fillBits(byte* m, byte start_bit, CppTest_SizeType bits)
{
    while (bits) {
        const byte max_ones = (bits < 8U) ? bits : 8U;
        const byte ones = (max_ones + start_bit > 8U) ?
            (8U - start_bit) : max_ones;

        *m++ |= BYTE_MASK(start_bit, ones);
        start_bit = 0U;
        bits -= ones;
    }
}


/** Fills the memory usage map.
 * The map represents every word of heap space with one bit:
 * 0 - free, 1 - allocated */
static void fillAllocMap(byte* m)
{
    unsigned i = chunks_assigned;
    const chunk_t* const ceptr = chunks + CPPTEST_ALLOC_CHUNKS_NO;
    const chunk_t* cptr;

    init();
    cpptestMemset(m, 0, MAP_SIZE);

    for (cptr = chunks; i && (cptr < ceptr); ++cptr) {
        if (cptr->assigned) {
            const CppTest_SizeType start = cptr->start;

            fillBits(m + start / 8U, (unsigned char)(start % 8U), cptr->size);
            --i;
        }
    }
}


/**
 * Searches for the 1st available (starting from provided location) free space
 * of any size in a memory usage map.
 * 
 * @param pptr [in] an address of a byte inside a memory usage map
 * 			   [out] an address of a byte where space starts
 * @param bit [in] a bit no. in specified byte
 *            [out] a bit no. in returned byte of starting bit of a space
 * @param eptr a map's end pointer
 * 
 * @return 1 if free space found, 0 otherwise
 */
static int findFreeSpaceStart(const byte** pptr, byte* bit,
    const byte* eptr)
{
    for (; *pptr < eptr; ++*pptr) {
        byte b = **pptr;
        b <<= *bit;

        for (; *bit < 8U; ++*bit) {
            if (!(b & 0x80U)) {
                return 1;
            }
            b <<= 1;
        }

        *bit = 0;
    }

    return 0;
}


/**
 * Seeks through the free space (starting from provided location)
 * for enough size or end in a memory usage map.
 * 
 * @param pptr [in] an address of a byte inside a memory usage map
 * 			   [out] an address of a byte where seek ended
 * @param bit [in] a bit no. in specified byte
 *            [out] a bit no. in returned byte of a bit where seek ended
 * @param eptr a map's end pointer
 * @param enough the enough size in words: if enough is less than actual free
 *               space size returns after enough size sought, otherwise at
 *               the end of free space; specify big number to actualy search
 *               for space end
 * 
 * @return enough or free space total size in words
 */
static CppTest_SizeType findFreeSpaceEnd(const byte** pptr, byte* bit,
    const byte* eptr, CppTest_SizeType enough)
{
    CppTest_SizeType size = 0U;

    for (; *pptr < eptr; ++*pptr) {
        byte b = **pptr;
        b <<= *bit;

        for (; *bit < 8U; ++*bit) {
            if (b & 0x80U) {
                return size;
            } else {
                ++size;
                if (size >= enough) {
                    return size;
                }
            }
            b <<= 1;
        }

        *bit = 0;
    }

    return size;
}


/**
 * Searches for the next (1st available starting from provided location)
 * free space in a memory usage map. Space enough size is provided for
 * optimization and start offset is returned.
 * 
 * @param pptr [in] an address of a byte inside a memory usage map
 * 			   [out] an address of a byte where enough space ends
 * @param bit [in] a bit no. in specified byte
 *            [out] a bit no. in returned byte of a bit after enough space ends
 * @param sptr map's start pointer
 * @param sptr map's end pointer
 * @param enough the enough size in words
 * @param start [out] the word offset of free space start, if found
 * 
 * @return enough or free space size in words
 */
static CppTest_SizeType findNextFreeSpace(const byte** pptr, byte* bit,
    const byte* sptr, const byte* eptr, CppTest_SizeType enough, CppTest_SizeType* start)
{
    if (!findFreeSpaceStart(pptr, bit, eptr)) {
        return 0U;
    }

    *start = 8 * (*pptr - sptr) + *bit;

    return findFreeSpaceEnd(pptr, bit, eptr, enough);
}


/** Searches for the 1st available free space of specified size.
 Provides its start word offset. Returns 1 when found, 0 otherwise. */
static int findFreeSpace(CppTest_SizeType size, CppTest_SizeType* start)
{
    byte map[MAP_SIZE];
    const byte* const meptr = map + MAP_SIZE;
    const byte* mptr = map;
    byte mbit = 0U;
    CppTest_SizeType size0;

    fillAllocMap(map);

    do {
        size0 = findNextFreeSpace(
            &mptr, &mbit, map, meptr, size, start);

        if (size0 >= size) {
            return 1;
        }

    } while (size0);

    return 0;
}


void* localAllocImpl(CppTest_SizeType size)
{
    chunk_t* cptr;
    CppTest_SizeType start;

    if (!size) {
        return 0;
    }

    cptr = getFreeChunk();

    if (!cptr) {
        return 0;
    }

    size = ALIGN(size);

    if (!findFreeSpace(size, &start)) {
        return 0;
    }

    ASSIGN_CHUNK(*cptr, start, size);
    return (void*)(space + start * WORD_SIZE);
}


int localFreeImpl(void* p) /* parasoft-suppress MISRA2004-16_7 "This is deallocation routine - the contents of addressed memory are being invalidated." */
{
    chunk_t* const cptr = getChunk(((byte*)p - space) / WORD_SIZE);

    if (!cptr) {
        return 0;
    }

    RELEASE_CHUNK(*cptr);
    return 1;
}

#endif /* CPPTEST_ALLOC_IMPL */
