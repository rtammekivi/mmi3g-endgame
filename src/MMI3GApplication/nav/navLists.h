#ifndef NAVLISTS_H
#define NAVLISTS_H

enum { MAX_CHUNKS = 18, MAX_NODES = 32, MAX_DESTINATIONS = 20, NO_NODE = 0x3ffff };

struct SListIndex {
    short m_value;
};

struct SChunkList {
    short m_count;
    short m_chunks[MAX_CHUNKS];
};

struct SNodeList {
    short m_count;
    int m_nodes[MAX_NODES];
};

struct SDestinationList {
    short m_count;
    SChunkList m_lists[MAX_DESTINATIONS];
};

void initChunkList(SChunkList *list) __asm__("FUN_08ea8f88");
void copyChunkList(SChunkList *list, const SChunkList *source) __asm__("FUN_08ea90d4");
int isChunkListed(const SChunkList *list, short chunk) __asm__("FUN_08ea9178");
int getChunkCount(const SChunkList *list) __asm__("FUN_08ea92a0");
int checkTextBuffer(const char *buffer, int size) __asm__("FUN_08ea9344");
const char *getChunkListText(const SChunkList *list, char *buffer, int size) __asm__("FUN_08ea9380");
void navPrint(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");

#endif
