#ifndef SOTACDCHUNKS_H
#define SOTACDCHUNKS_H

struct SotAcdChunk {
    short m_number;
    int m_cacheIndex;
    int m_isLoaded;
    int m_distance;
};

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
