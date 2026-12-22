#ifndef CISLITDECODETREE_H
#define CISLITDECODETREE_H

#pragma interface

union CISLitTreeNode {
    unsigned long long code;
    CISLitTreeNode *next;
    int first;

    bool isLeaf() const { return code & 1; }
    bool hasNext() const { return !(code & 1); }
};

class CISLitTreeTable {
public:
    enum { NodeAmount = 256 };

    CISLitTreeTable();

    CISLitTreeNode m_nodes[NodeAmount];
};

class CISLitDecodeTree {
public:
    enum { EncodingUtf8 = 1, CodeMask = 11 };

    CISLitDecodeTree(int encoding, int type, int size);

    void storeCode(unsigned code, unsigned char *target) __asm__("FUN_08cdc518");
    unsigned long long findNode(const unsigned char **text) const __asm__("FUN_08cdc7a0");
    int isTerminal(const unsigned char *text) const __asm__("FUN_08cdcf90");
    int isTerminal(int character) const __asm__("FUN_08cdcfbc");
    int getUtf8Length(const char *text) const __asm__("FUN_08cdc4c8");

    int m_encoding;
    int m_type;
    int m_size;
    CISLitTreeTable m_table;
};

class CISLitTreeCache {
public:
    enum { TreeAmount = 2, EntryAmount = 20, VariantAmount = 2 };

    void clear() __asm__("FUN_08cdcff8");

    void *m_entries[TreeAmount][EntryAmount][VariantAmount];
};

void deleteTree(CISLitTreeNode *nodes) __asm__("FUN_08cd15bc");
int encodeUtf8(int character, char *text) __asm__("FUN_08cd039e");

class CISLitBuffer {
public:
    void clear() __asm__("FUN_08cdb7fc");
    ~CISLitBuffer();

    char *m_data;
    int m_size;
    int m_position;
};

class CISLitIndexBuffer {
public:
    void clear() __asm__("FUN_08cdbec4");
    ~CISLitIndexBuffer();

    int m_type;
    char *m_keys;
    int m_keyAmount;
    int m_keySize;
    char *m_values;
    int m_valueAmount;
    int m_valueSize;
};

#endif
