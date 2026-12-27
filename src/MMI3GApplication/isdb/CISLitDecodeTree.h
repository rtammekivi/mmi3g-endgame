#ifndef CISLITDECODETREE_H
#define CISLITDECODETREE_H

#pragma interface

#include "CISLitText.h"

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

struct CISLitCodeEntry {
    const char *m_bytes;
    const char *m_value;
    signed char m_length;
    const char *m_description;
};

class CISLitDecodeTree {
public:
    enum { EncodingUtf8 = 1, CodeMask = 11, FileType = 3000 };

    CISLitDecodeTree(int encoding, int type, int size);
    ~CISLitDecodeTree();
    void load(int type, const char *text, int size) __asm__("FUN_08cdc68c");

    static void storeCode(unsigned long long code, unsigned char *target) __asm__("FUN_08cdc518");
    void addCode(const char *bytes, const char *value, unsigned amount, int flags) __asm__("FUN_08cdc57c");
    int decode(const unsigned char *text, int maximum, short *characters, int isStart) const __asm__("FUN_08cdce54");
    unsigned long long findNode(const unsigned char **text) const __asm__("FUN_08cdc7a0");
    unsigned long long findCode(unsigned long long key) const __asm__("FUN_08cdc7d8");
    unsigned long long findCombinedNode(const unsigned char **text) const __asm__("FUN_08cdc840");
    int isTerminal(const unsigned char *text) const __asm__("FUN_08cdcf90");
    int isTerminal(int character) const __asm__("FUN_08cdcfbc");
    int compare(const unsigned char *first, const unsigned char *second, int size) const __asm__("FUN_08cdc964");
    const unsigned char *match(const char *prefix, const char *text, short *characters, int size) const __asm__("FUN_08cdcc68");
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
    void destroy() __asm__("FUN_08cdd034");
    CISLitDecodeTree *getTree(unsigned encoding, unsigned type, int size, int isCreated) __asm__("FUN_08cdd304");

    CISLitDecodeTree *m_entries[TreeAmount][EntryAmount][VariantAmount];
};

void deleteTree(CISLitTreeNode *nodes) __asm__("FUN_08cd15bc");
inline CISLitDecodeTree::~CISLitDecodeTree()
{
    deleteTree(m_table.m_nodes);
}

CISLitDecodeTree *getDefaultLitTree(bool encoding, bool type, bool size) __asm__("FUN_08cd1604");
CISLitDecodeTree *createLitTree(unsigned encoding, unsigned type, int size) __asm__("FUN_08cdd0bc");
int encodeUtf8(int character, char *text) __asm__("FUN_08cd039e");

struct CISLitNumberEntry {
    unsigned m_type;
    int m_side;
    int m_low;
    int m_high;
    CISLitLocation m_location;
};

class CISLitBuffer {
public:
    CISLitBuffer();
    enum { FirstSize = 100 };

    int initialise() __asm__("FUN_08cdb82c");
    void add(unsigned type, int side, int low, int high, const CISLitLocation &location) __asm__("FUN_08cdb8ac");
    void sort() __asm__("FUN_08cdb9b4");
    int find(int number, int first) const __asm__("FUN_08cdbab8");
    int findSide(const char *text, int previous, int isPrefixAllowed) __asm__("FUN_08cdbc38");
    const char *getEntry(int index, char *text, CISLitLocation *location) const __asm__("FUN_08cdbbd8");
    void clear() __asm__("FUN_08cdb7fc");
    ~CISLitBuffer();

    int getAmount() const { return m_position; }

    CISLitNumberEntry *m_data;
    int m_size;
    int m_position;

private:
    int allocate(int size);
};

struct CISLitIndexKey {
    int m_first;
    int m_second;
};

struct CISLitIndexEntry {
    CISLitLocation m_start;
    CISLitLocation m_end;
    CISLitIndexKey m_key;
    int m_value;
    const char *m_text;
};

class CISLitIndexBuffer {
public:
    CISLitIndexBuffer();
    int initialise(int size) __asm__("FUN_08cdbf04");
    const char *addText(const char *text) __asm__("FUN_08cdbf98");
    void add(const CISLitLocation &start, const CISLitLocation &end, const char *text, int value, const CISLitIndexKey *key) __asm__("FUN_08cdc09c");
    void sort(CISLitDecodeTree *tree) __asm__("FUN_08cdc140");
    int isAmbiguous(int index) const __asm__("FUN_08cdc284");
    const char *getText(int index, int size, char *text) const __asm__("FUN_08cdc2fc");
    int find(const char *text, int *first, int *second) const __asm__("FUN_08cdc3d8");
    void clear() __asm__("FUN_08cdbec4");
    ~CISLitIndexBuffer();

    int isFull() const { return m_keySize >= m_keyAmount; }
    int getSize() const { return m_keySize; }

    int m_type;
    CISLitIndexEntry *m_keys;
    int m_keyAmount;
    int m_keySize;
    char *m_values;
    int m_valueAmount;
    int m_valueSize;
};

void formatLitNumber(const CISLitNumberEntry *entry, char *text) __asm__("FUN_08cdbb40");
int compareLitNumbers(const void *first, const void *second) __asm__("FUN_08cdba88");
int compareLitIndexEntries(const void *first, const void *second) __asm__("FUN_08cdc218");

#endif
