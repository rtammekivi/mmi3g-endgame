/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
/* asmtree-syms: memset=0x0804b7cc free=0x0805e7a0 malloc=0x0805e5e0 */
#include "CTmcScoutTree.h"

extern "C" void free(void *memory);
extern "C" void *malloc(unsigned size);

extern const char s_addLoop[] __asm__("s_0942ce30");
extern const char s_minimumFree[] __asm__("s_0942ce5c");
extern const char s_removeLoop[] __asm__("s_0942ce78");
extern const char s_add[] __asm__("s_0942cea4");
extern const char s_lost[] __asm__("s_0942cea8");
extern const char s_hidden[] __asm__("s_0942ceb0");
extern const char s_remove[] __asm__("s_0942ceb4");
extern const char s_visible[] __asm__("s_0942ceb8");
extern int s_side __asm__("d_09a32bd0");

enum { TMC_TREE_KEY = 0x3ff7ffff };

static inline int isSet(unsigned index)
{
    return index != 0;
}

static inline int isClear(unsigned index)
{
    return index == 0;
}

static inline int isMessage(const TmcTreeNode *node, unsigned message, int exact)
{
    if (!exact)
        return 1;
    return node->m_message == message;
}

TmcTreeNode *CTmcScoutTree::root(unsigned index)
{
    TmcTreeNode *node = 0;
    if (m_nodes) {
        if (index < 128) {
            const unsigned root = m_roots[index];
            if (root) {
                if (root < m_capacity)
                    node = &m_nodes[root];
            }
        }
    }
    return node;
}

void CTmcScoutTree::freeIndex(unsigned index)
{
    TmcTreeNode *const node = &m_nodes[index];
    TmcTreeNode *first;
    memset(node, 0, sizeof(*node));
    first = m_nodes;
    node->m_next = first->m_next;
    first->m_next = index;
    m_free++;
}

void CTmcScoutTree::addSubtree(TmcTreeNode *node, unsigned index)
{
    if (index) {
        unsigned loops = m_capacity + 16;
        const unsigned key = m_nodes[index].m_key;
    next:
        {
            if (node->m_key < key) {
                if (!node->m_right) {
                    node->m_right = index;
                    return;
                }
                node = &m_nodes[node->m_right];
            } else {
                if (!node->m_left) {
                    node->m_left = index;
                    return;
                }
                node = &m_nodes[node->m_left];
            }
        }
        if (--loops)
            goto next;
        tmcTrace(&tmcTraceEvent, s_addLoop);
    }
}

TmcTreeNode *CTmcScoutTree::allocateNode()
{
    const unsigned index = m_nodes[0].m_next;
    if (index) {
        TmcTreeNode *node;
        if (m_free)
            m_free--;
        if (m_free < m_minimumFree) {
            m_minimumFree = m_free;
            tmcTrace(&tmcTraceInfo, s_minimumFree, m_free);
        }
        node = &m_nodes[index];
        m_nodes[0].m_next = node->m_next;
        memset(node, 0, sizeof(*node));
        return node;
    }
    return 0;
}

int CTmcScoutTree::compareNode(const TmcTreeNode *const node, int atEnd, int distance, int order)
{
    int nodeDistance = node->m_distance;
    int nodeAtEnd = 0;
    int result;
    if (nodeDistance == 1) {
        nodeAtEnd = 1;
        nodeDistance = 0;
    }
    result = nodeAtEnd - atEnd;
    if (result)
        return result;
    if (distance) {
        if (!nodeDistance)
            return -1;
        result = distance - nodeDistance;
        if (result)
            return result;
    } else {
        if (nodeDistance)
            return 1;
    }
    return node->m_order - order;
}

static inline unsigned hashOf(unsigned key)
{
    unsigned hash = ((key >> 16) & 7) << 3;
    return (key & 127) ^ hash;
}

TmcTreeNode *CTmcScoutTree::findNode(unsigned key, unsigned short **link)
{
    unsigned short *slot;
    unsigned index;
    *link = 0;
    slot = &m_roots[hashOf(key)];
    index = *slot;
    *link = slot;
    if (!index)
        return 0;
    {
        TmcTreeNode *node = &m_nodes[index];
        unsigned loops = m_capacity + 16;
        const unsigned search = key & TMC_TREE_KEY;
        for (; loops; loops--) {
            if (node->m_key == search)
                return node;
            if (node->m_key < search) {
                *link = &node->m_right;
                if (!node->m_right)
                    return 0;
                node = &m_nodes[node->m_right];
            } else {
                *link = &node->m_left;
                if (!node->m_left)
                    return 0;
                node = &m_nodes[node->m_left];
            }
        }
        tmcTrace(&tmcTraceEvent, s_removeLoop);
        *link = 0;
    }
    return 0;
}

int CTmcScoutTree::add(unsigned key, unsigned message, int distance, int order,
                 int atEnd, int data, int unique)
{
    unsigned short *link;
    TmcTreeNode *node = findNode(key, &link);
    TmcTreeNode *added;
    unsigned nodeDistance;
    if (!link)
        return 0;
    if (unique) {
        if (node) {
            const TmcTreeNode *entry = node;
            for (;;) {
                if (entry->m_message == message)
                    return 0;
                const unsigned next = entry->m_next;
                if (!next)
                    break;
                entry = &m_nodes[next];
            }
        }
    }
    if (atEnd)
        nodeDistance = 1;
    else
        nodeDistance = distance;
    if (!node) {
        node = allocateNode();
        if (!node)
            return 0;
        changed();
        node->m_key = key & TMC_TREE_KEY;
        node->m_data = data;
        node->m_distance = nodeDistance;
        node->m_order = order;
        node->m_message = message;
        trace(node, s_add);
        *link = indexOf(node);
        return 1;
    }
    added = allocateNode();
    if (!added) {
        TmcTreeNode lost;
        memset(&lost, 0, sizeof(lost));
        lost.m_key = key & TMC_TREE_KEY;
        lost.m_data = data;
        lost.m_distance = nodeDistance;
        lost.m_order = order;
        lost.m_message = message;
        trace(&lost, s_lost);
        return 0;
    } else {
        const int index = indexOf(added);
        int result;
        added->m_key = key & TMC_TREE_KEY;
        added->m_data = data;
        added->m_distance = nodeDistance;
        added->m_order = order;
        added->m_message = message;
        result = compareNode(node, atEnd, distance, order);
        if (result < 0) {
            changed();
            trace(node, s_hidden);
            *link = index;
            added->m_left = node->m_left;
            added->m_right = node->m_right;
            added->m_next = indexOf(node);
            node->m_left = 0;
            node->m_right = 0;
            trace(added, s_add);
        } else {
            unsigned loops = m_capacity + 16;
            TmcTreeNode *previous = node;
            while (result > 0 && node->m_next) {
                previous = node;
                node = &m_nodes[node->m_next];
                result = compareNode(node, atEnd, distance, order);
                if (!--loops) {
                    freeNode(added);
                    return 0;
                }
            }
            trace(added, s_hidden);
            added->m_next = previous->m_next;
            previous->m_next = index;
        }
        return 1;
    }
}

int CTmcScoutTree::remove(unsigned key, unsigned message, int distance, int order,
                      int atEnd, int data, int exact)
{
    unsigned short *link;
    TmcTreeNode *node = findNode(key, &link);
    unsigned loops;
    if (!node)
        return 0;
    if (!link)
        return 0;
    s_side ^= 1;
    const int result = compareNode(node, atEnd, distance, order);
    if (!result && isMessage(node, message, exact)) {
        const unsigned left = node->m_left;
        const unsigned right = node->m_right;
        trace(node, s_remove);
        if (node->m_next) {
            TmcTreeNode *next;
            *link = node->m_next;
            next = &m_nodes[node->m_next];
            next->m_left = left;
            next->m_right = right;
            trace(next, s_visible);
        } else if (isSet(left) & isSet(right)) {
            const unsigned root = s_side ? right : left;
            const unsigned subtree = s_side ? left : right;
            *link = root;
            addSubtree(&m_nodes[root], subtree);
        } else {
            unsigned root = 0;
            if (isSet(left) & isClear(right))
                root = left;
            else if (isSet(right) & isClear(left))
                root = right;
            *link = root;
        }
        freeNode(node);
        if (!isUsed())
            trace(0, 0);
        changed();
        return 1;
    }
    for (loops = m_capacity + 16; loops; loops--) {
        const unsigned next = node->m_next;
        TmcTreeNode *previous;
        if (!next)
            break;
        previous = node;
        node = &m_nodes[next];
        if ((!exact || node->m_message == message) && !compareNode(node, atEnd, distance, order)) {
            trace(node, s_remove);
            previous->m_next = node->m_next;
            freeNode(node);
            return 0;
        }
    }
    return 0;
}

void CTmcScoutTree::clear()
{
    unsigned i;
    memset(m_nodes, 0, m_capacity * sizeof(TmcTreeNode));
    memset(m_roots, 0, sizeof(m_roots));
    for (i = 0; i < m_capacity; i++)
        m_nodes[i].m_next = i + 1 < m_capacity ? i + 1 : 0;
    m_free = m_available;
}

void CTmcScoutTree::resize(unsigned capacity)
{
    if (capacity != (unsigned short)capacity)
        capacity = 0xffff;
    if (capacity > 0x8000)
        capacity = 0x8000;
    if (m_capacity != capacity) {
        unsigned marksSize;
        char *memory;
        if (m_nodes)
            free(m_nodes);
        m_nodes = 0;
        m_capacity = 0;
        m_marks = 0;
        m_marksSize = 0;
        marksSize = (capacity + 7) / 8;
        memory = (char *)malloc(capacity * sizeof(TmcTreeNode) + marksSize);
        if (!memory)
            return;
        m_nodes = (TmcTreeNode *)memory;
        m_capacity = capacity;
        m_marks = (unsigned char *)memory + capacity * sizeof(TmcTreeNode);
        m_marksSize = marksSize;
    }
    m_available = capacity - 1;
    m_minimumFree = m_free;
    clear();
}
