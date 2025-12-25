/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_common.h"

#include "../CppTestInternal.h" /* parasoft-suppress PREPROC-06 "accepted" */

struct CppTestTreeNode {
    struct CppTestTreeNode* left;
    struct CppTestTreeNode* right;

    const char* key;
    void* value;
};

static CppTestTree treeAlloc(const char* key, void* value)
{
    CppTestTree tree = (CppTestTree)localInternalMalloc(sizeof(struct CppTestTreeNode));

    tree->left = 0;
    tree->right = 0;
    tree->key = key;
    tree->value = value;

    return tree;
}

static CppTestTree* treeFind(CppTestTree* tree, const char* key)
{
    CppTestTree* i = tree;
    
    while (*i) {
        CppTestTree* n = 0;
        int v = cpptestStrCmp(key, (*i)->key);

        if (v < 0) {
            n = &(*i)->left;
        } else if (v > 0) {
            n = &(*i)->right;
        } else {
            return i;
        }

        if ((*n) == 0) {
            return n;
        }

        i = n;
    }

    return i;
}

/**
 * Initializes given stack.
 *
 * @param s Stack
 */
void CDECL_CALL cpptestTreeInit(CppTestTree* tree)
{
    *tree = 0;
}

void CDECL_CALL cpptestTreeClear(CppTestTree* tree)
{
    if (*tree) {
        CppTestTree node = *tree;

        cpptestTreeClear(&node->left);
        cpptestTreeClear(&node->right);

        localInternalFree(node);
        *tree = 0;
    }
}

int CDECL_CALL cpptestTreeFind(CppTestTree* tree, const char* key, void** value)
{
    CppTestTree* i = treeFind(tree, key);
    
    if (*i) {
        if (value) {
            *value = (*i)->value;
        }
        return 1;
    } else {
        return 0;
    }
}

void CDECL_CALL cpptestTreeAdd(CppTestTree* tree, const char* key, void* value)
{
    CppTestTree* i = treeFind(tree, key);
    
    if (*i) {
        (*i)->value = value;
    } else {
        *i = treeAlloc(key, value);
    }
}

void CDECL_CALL cpptestTreeTraverseInorder(const CppTestTree* tree, const CppTestTreeCallBack callback)
{
    if (*tree) {
        CppTestTree node = *tree;

        cpptestTreeTraverseInorder(&node->left, callback);

        callback(node->key, node->value);

        cpptestTreeTraverseInorder(&node->right, callback);
    }
}
