#ifndef SOTACDCHUNKS_H
#define SOTACDCHUNKS_H

struct SotAcdChunk {
    short m_number;
    int m_cacheIndex;
    int m_isPending;
    int m_distance;
};

struct SotAcdPosition;
struct SotAcdMemory;

class SotAcdSotChunkInfo {
public:
    enum { MaxChunks = 64 };

    SotAcdSotChunkInfo();
    unsigned int count() const __asm__("FUN_08f46a76");
    int isInside(int index) const __asm__("FUN_08f43e94");
    int isUsed(int index) const __asm__("FUN_08f43ea8");
    int number(int index) const __asm__("FUN_08f43ef0");
    void trace() const __asm__("FUN_08f46aa4");
    int contains(int number) const __asm__("FUN_08f46b2c");
    void clear() __asm__("FUN_08f46a44");
    void setPoint(const SotAcdPosition *point) __asm__("FUN_08f43e00");
    void moveChunk(int from, int to) __asm__("FUN_08f43e18");
    const SotAcdChunk *chunk(int index) const __asm__("FUN_08f43e6c");
    const SotAcdPosition *point() const __asm__("FUN_08f43e84");
    void setPending(int index, int isPending) __asm__("FUN_08f43f28");
    void setCacheIndex(int index, int cacheIndex) __asm__("FUN_08f43f5c");
    int cacheIndex(int index) const __asm__("FUN_08f43f90");
    void setNumber(int index, int number) __asm__("FUN_08f43fc0");
    void setDistance(int index, int distance) __asm__("FUN_08f43ff8");
    int distance(int index) const __asm__("FUN_08f4402c");
    void sort() __asm__("FUN_08f46ba8");

private:
    int m_x;
    int m_y;
    int m_8;
    SotAcdChunk m_chunks[MaxChunks];
};

class SotAcdChunkCache {
public:
    enum { MaxChunks = 64, Temporary = 0xaaaa };

    int allocate() __asm__("FUN_08f46868");
    int reserve(int size) __asm__("FUN_08f468c4");
    int freeSize() const __asm__("FUN_08f440c8");
    int chunkCount() const __asm__("FUN_08f44080");
    char *address(unsigned int index) const __asm__("FUN_08f4691c");
    void release(unsigned int index) __asm__("FUN_08f46974");
    void init(SotAcdMemory *memory) __asm__("FUN_08f46724");
    void load(SotAcdMemory *memory) __asm__("FUN_08f46770");
    void setMemory(char *data, int sectors, int chunkSectors) __asm__("FUN_08f46850");
    int availableSize() const __asm__("FUN_08f440a8");
    int hasReserved() const __asm__("FUN_08f440e6");

private:
    char *m_data;
    int m_sectors;
    int m_offsets[MaxChunks];
    int m_used;
    int m_chunkSectors;
    int m_reserved;
    int m_reservedOffset;
};

#endif
