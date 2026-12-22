/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: memcpy=0x08049910 __udivsi3_i4=0x0804a33c _ZN21CHuffmanDecompression4initERPv=0x08ceb4f4 _ZNK21CHuffmanDecompression4readEPvj=0x08ceb734 _ZNK21CHuffmanDecompression4readEPvjjj=0x08ceb7a0 */
#include "COrionDecompression.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);

extern const CGnTraceContext traceInit __asm__("d_0982b468");
extern const char s_maximumLength[] __asm__("s_0982b150");
extern const char s_memoryOverflow[] __asm__("s_0982b164");

inline unsigned alignAddress(unsigned address, unsigned alignment)
{
    unsigned rest = address % alignment;
    if (rest == 0)
        return address;
    return address + alignment - rest;
}

void CHuffmanDecompression::createTree(SNode *node, unsigned *amount, unsigned *lastAmount, SNode *&leaf, SNode *&inner)
{
    node->m_value = 0;
    if (*amount) {
        --*amount;
        node->m_children[0] = leaf;
        leaf++;
        node->m_children[0]->m_parent = node;
    } else if (amount < lastAmount) {
        node->m_children[0] = inner;
        inner++;
        node->m_children[0]->m_parent = node;
        createTree(node->m_children[0], amount + 1, lastAmount, leaf, inner);
    }
    if (*amount) {
        --*amount;
        node->m_children[1] = leaf;
        leaf++;
        node->m_children[1]->m_parent = node;
    } else if (amount < lastAmount) {
        node->m_children[1] = inner;
        inner++;
        node->m_children[1]->m_parent = node;
        createTree(node->m_children[1], amount + 1, lastAmount, leaf, inner);
    }
}

void CHuffmanDecompression::init(void *&memory)
{
    unsigned nodeAmount = 2 * m_amount - 1;
    m_values = reinterpret_cast<char *>(alignAddress(reinterpret_cast<unsigned>(memory), (m_alignment + 7) >> 3));
    SNode *nodes = reinterpret_cast<SNode *>(alignAddress(reinterpret_cast<unsigned>(m_values + m_amount * m_distance), 4));
    memory = nodes + nodeAmount;
    unsigned offset = 0;
    unsigned distance = m_distance * 8;
    const char *value = m_values;
    SNode *node = nodes;
    for (unsigned i = m_amount; i; i--) {
        internal()->read(m_values, offset);
        offset += distance;
        node->m_value = value;
        node->m_children[0] = 0;
        node->m_children[1] = 0;
        node++;
        value += m_distance;
    }
    if (m_amount > 1) {
        unsigned maximumLength = SBitReader<unsigned>::read(m_stream, m_codeBits);
        GN_LIGHT_ASSERT(maximumLength <= 64, &traceInit, GnFatal, 0x291, s_maximumLength, (s_memoryOverflow));
        unsigned amounts[65];
        amounts[0] = 0;
        for (unsigned i = 1; i <= maximumLength; i++)
            amounts[i] = SBitReader<unsigned>::read(m_stream, m_codeBits);
        SNode *leaf = nodes;
        SNode *root = nodes + m_amount;
        SNode *inner = root + 1;
        m_root = root;
        createTree(m_root, amounts + 1, amounts + maximumLength, leaf, inner);
    } else {
        m_root = nodes;
    }
    m_root->m_parent = 0;
}

inline const CHuffmanDecompression::SNode *CHuffmanDecompression::find() const
{
    const SNode *node = m_root;
    while (!node->m_value) {
        if (!m_stream->readBit())
            node = node->m_children[0];
        else
            node = node->m_children[1];
    }
    return node;
}

void CHuffmanDecompression::read(void *memory, unsigned iOffset) const
{
    const SNode *node = find();
    memcpy(static_cast<char *>(memory) + (iOffset >> 3), node->m_value, m_size);
}

void CHuffmanDecompression::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const
{
    switch (m_size) {
    case 1: {
        unsigned char *value = reinterpret_cast<unsigned char *>(static_cast<char *>(memory) + (iOffset >> 3));
        for (unsigned i = iAmount; i; i--) {
            *value = *static_cast<const unsigned char *>(find()->m_value);
            value++;
        }
        break;
    }
    case 2: {
        unsigned short *value = reinterpret_cast<unsigned short *>(static_cast<char *>(memory) + (iOffset >> 3));
        for (unsigned i = iAmount; i; i--) {
            *value = *static_cast<const unsigned short *>(find()->m_value);
            value++;
        }
        break;
    }
    case 4: {
        unsigned *value = reinterpret_cast<unsigned *>(static_cast<char *>(memory) + (iOffset >> 3));
        for (unsigned i = iAmount; i; i--) {
            *value = *static_cast<const unsigned *>(find()->m_value);
            value++;
        }
        break;
    }
    default: {
        char *value = static_cast<char *>(memory) + (iOffset >> 3);
        for (unsigned i = iAmount; i; i--) {
            const SNode *node = find();
            memcpy(value, node->m_value, m_size);
            value += m_size;
        }
        break;
    }
    }
}
