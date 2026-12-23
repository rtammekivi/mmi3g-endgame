/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

void initNodeList(SNodeList *list) __asm__("FUN_08ea9454");
void addNode(SNodeList *list, int node) __asm__("FUN_08ea94ec");
int isNodeListed(const SNodeList *list, int node) __asm__("FUN_08ea9584");
int getNodeCount(const SNodeList *list) __asm__("FUN_08ea95dc");
const char *getNodeListText(const SNodeList *list, char *buffer, int size) __asm__("FUN_08ea9644");

extern const char noNodeText[] __asm__("d_09884b64");

extern const char dbmNidListInitNidText[] __asm__("s_09883b4c");
extern const char dbmNidListAddNidText[] __asm__("s_09883e2c");
extern const char nidlistFullText[] __asm__("s_09883eb8");
extern const char dbmNidListContainsNidText[] __asm__("s_09883fb0");

void initNodeList(SNodeList *list)
{
    if (!list) {
        navTrace(xacTraceChannel, dbmNidListInitNidText, -1, 446);
        return;
    }
    list->m_count = 0;
    for (short i = 0; i < MAX_NODES; i++)
        list->m_nodes[i] = NO_NODE;
}

void addNode(SNodeList *list, int node)
{
    if (!list) {
        navTrace(xacTraceChannel, dbmNidListAddNidText, -1, 520);
        return;
    }
    if (list->m_count >= MAX_NODES) {
        navTrace(xacTraceChannel, nidlistFullText, -1, 525);
        return;
    }
    list->m_nodes[list->m_count++] = node;
}

int isNodeListed(const SNodeList *list, int node)
{
    SListIndex i;
    if (!list) {
        navTrace(xacTraceChannel, dbmNidListContainsNidText, -1, 558);
        return -1;
    }
    for (i.m_value = 0; i.m_value < list->m_count; i.m_value++) {
        if (list->m_nodes[i.m_value] == node)
            return 1;
    }
    return 0;
}

