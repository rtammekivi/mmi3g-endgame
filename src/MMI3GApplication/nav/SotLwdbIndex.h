#ifndef SOTLWDBINDEX_H
#define SOTLWDBINDEX_H

struct SotAcdPosition;

struct SotLwdbChunk {
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    int m_position;
    int m_size;
};

struct SotLwdbHeader {
    char m_magic[5];
    char m_version[16];
    char m_description[17];
    unsigned short m_chunkCount;
    int m_maxChunkSize;
    int m_indexSize;
    int m_48[4];
    SotLwdbChunk m_chunks[1];
};

class SotLwdbIndex {
public:
    const SotLwdbHeader *header() const __asm__("FUN_08f44070");
    void setHeader(char *header) __asm__("FUN_08f44060");
    int isValid() const __asm__("FUN_08f46460");
    void trace() const __asm__("FUN_08f46498");
    int count() const __asm__("FUN_08f465b8");
    int chunkArea(int index, SotAcdPosition *low, SotAcdPosition *high) const __asm__("FUN_08f465e4");
    int chunkPosition(int index) const __asm__("FUN_08f46648");
    int chunkSize(int index) const __asm__("FUN_08f4669c");

private:
    const SotLwdbHeader *m_header;
};

#endif
