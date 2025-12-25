/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_common.h"

#include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */

void CDECL_CALL cpptestListInit(CppTestList* l)
{
    if (0 == l) {
        return;
    }

    l->head = 0;
    l->tail = 0;
}

void CDECL_CALL cpptestListClear(CppTestList* l, ListElementDestructor destructor, void* additionalParameter)
{
    if (l) {
        CppTestListIterator it = l->head;
        while (it) {
            CppTestListIterator curr = it;
            if (destructor && it->data) {
                destructor(it->data, additionalParameter);
            }
            it = it->next;
            localInternalFree(curr);
        }
        l->head = 0;
        l->tail = 0;
    }
}

CppTestListIterator CDECL_CALL cpptestListRemove(CppTestList* l, CppTestListIterator it)
{
    CppTestListIterator next = 0;
    
    if (!l || !it) {
        return it;
    }

    if (it->next) {
        it->next->prev = it->prev;
    }

    if (it->prev) {
        it->prev->next = it->next;
    }

    if (l->head == it) {
        l->head = it->next;
    }

    if (l->tail == it) {
        l->tail = it->prev;
    }

    next = it->next;

    localInternalFree(it);
    return next;
}

void CDECL_CALL cpptestListPushFront(CppTestList* l, char* data)
{
    if (l) {
        CppTestListElement* newHead =
            (CppTestListElement*)localInternalMalloc(sizeof(CppTestListElement));
        newHead->next = l->head;
        newHead->prev = 0;
        newHead->data = data;
        
        if (l->head) {
            l->head->prev = newHead;
        }
        l->head = newHead;

        if (0 == l->tail) {
            l->tail = newHead;
        }
    }
}

char* CDECL_CALL cpptestListFrontElement(const CppTestList* l)
{
    return (l && l->head) ? l->head->data : 0;
}

void CDECL_CALL cpptestListPushBack(CppTestList* l, char* data)
{
    if (l) {
        CppTestListElement* newTail =
            (CppTestListElement*)localInternalMalloc(sizeof(CppTestListElement));
        newTail->next = 0;
        newTail->prev = l->tail;
        newTail->data = data;
        if (l->tail) {
            l->tail->next = newTail;
        }
        l->tail = newTail;
        if (0 == l->head) {
            l->head = newTail;
        }
    }
}

CppTestListIterator CDECL_CALL cpptestListGetIterator(const CppTestList* l)
{
    CppTestListIterator ret = 0;
    if (l) {
        ret = l->head;
    }
    return ret;
}

char* CDECL_CALL cpptestListIteratorElement(CppTestListConstIterator it)
{
    char* ret = 0;
    if (it) {
        ret = it->data;
    }
    return ret;
}

CppTestListIterator CDECL_CALL cpptestListIteratorNext(CppTestListConstIterator it)
{
    CppTestListIterator ret = 0;
    if (it) {
        ret = it->next;
    }
    return ret;
}

int CDECL_CALL cpptestListIteratorEnd(CppTestListConstIterator it)
{
    return it == 0;
}
