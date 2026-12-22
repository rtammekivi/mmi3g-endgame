/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
#include "CTmcScoutTree.h"

struct TmcDumpLine {
    unsigned m_length;
    unsigned char m_data[60];
};

extern CTmcScoutTree *s_tree __asm__("d_09c8c17c");
extern const char s_loopLimit[] __asm__("s_09427e9c");

void flushDump(TmcDumpLine *line) __asm__("FUN_0824d4e0");
void tmcDumpByte(TmcDumpLine *line, unsigned char value) __asm__("FUN_0824d524");
int tmcDumpSize(int value) __asm__("FUN_0824d560");
void tmcDumpValue(TmcDumpLine *line, int size, int value) __asm__("FUN_0824d588");
void tmcDumpTree(TmcDumpLine *line, const TmcTreeNode *node, int limit) __asm__("FUN_0824d5cc");

void tmcDumpByte(TmcDumpLine *line, unsigned char value)
{
    if (line->m_length >= sizeof(line->m_data))
        flushDump(line);
    line->m_data[line->m_length++] = value;
}

int tmcDumpSize(int value)
{
    int size = 0;
    if (value <= 0) {
        value = -value;
        size = 8;
    }
    while (value > 0) {
        value >>= 8;
        size++;
    }
    return size;
}

void tmcDumpValue(TmcDumpLine *line, int size, int value)
{
    size &= 7;
    while (size-- > 0) {
        tmcDumpByte(line, value);
        value >>= 8;
    }
}

void tmcDumpTree(TmcDumpLine *line, const TmcTreeNode *node, int limit)
{
    int order = node->m_order;
    int orderSize;
    int dataSize;
    int needed;
    const int distance = node->m_distance;
    if (distance == 1)
        order = -1;
    orderSize = tmcDumpSize(order);
    dataSize = tmcDumpSize(node->m_data);
    needed = (orderSize & 7) + (dataSize & 7) + 5;
    if (line->m_length + needed >= sizeof(line->m_data))
        flushDump(line);
    tmcDumpByte(line, (unsigned char)(orderSize << 4) | (unsigned char)dataSize);
    tmcDumpValue(line, orderSize, order);
    tmcDumpValue(line, dataSize, node->m_data);
    tmcDumpValue(line, 4, node->m_key);
    if (--limit <= 0) {
        tmcTrace(&tmcTraceEvent, s_loopLimit);
        return;
    }
    if (node->m_right) {
        if (node->m_left)
            tmcDumpTree(line, s_tree->nodeAt(node->m_left), limit);
        tmcDumpTree(line, s_tree->nodeAt(node->m_right), limit);
    } else if (node->m_left) {
        tmcDumpTree(line, s_tree->nodeAt(node->m_left), limit);
    }
}
