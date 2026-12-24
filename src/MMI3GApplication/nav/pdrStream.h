#ifndef PDRSTREAM_H
#define PDRSTREAM_H

typedef struct SPdrStream {
    const char *m_position;
    const char *m_start;
    const char *m_end;
} SPdrStream;

typedef struct SPdrBlock {
    int m_kind;
    SPdrStream m_stream;
    int m_type;
} SPdrBlock;

void initPdrStream(SPdrStream *stream) __asm__("FUN_09391208");
void copyPdrStream(SPdrStream *stream, const SPdrStream *other) __asm__("FUN_0939121e");
const char *getPdrStart(const SPdrStream *stream) __asm__("FUN_09391250");
const char *getPdrEnd(const SPdrStream *stream) __asm__("FUN_09391260");
const char *getPdrPosition(const SPdrStream *stream) __asm__("FUN_09391270");
int skipPdrText(SPdrStream *stream) __asm__("FUN_09391280");
int setPdrPosition(SPdrStream *stream, const char *position) __asm__("FUN_093912ac");
int limitPdrStream(SPdrStream *stream, const char *start, const char *end) __asm__("FUN_093912d0");
void setPdrStream(SPdrStream *stream, const char *start, const char *end) __asm__("FUN_0939131c");
unsigned getPdrSpace(const SPdrStream *stream) __asm__("FUN_09391330");
int readPdrInt(SPdrStream *stream, int *value) __asm__("FUN_09391360");
int readPdrShort(SPdrStream *stream, unsigned short *value) __asm__("FUN_093913ac");

SPdrStream *getPdrChunkStream(SPdrBlock *chunk) __asm__("FUN_0938e77c");
void initPdrChunk(SPdrBlock *chunk) __asm__("FUN_0938e790");
int readPdrChunk(SPdrBlock *chunk, SPdrStream *stream) __asm__("FUN_0938e7b0");
int getPdrChunkType(const SPdrBlock *chunk) __asm__("FUN_0938e8a4");
int openPdrChunk(const SPdrBlock *chunk, SPdrStream *stream) __asm__("FUN_0938e8b4");
void initPdrEntry(SPdrBlock *entry) __asm__("FUN_0938e908");
int readPdrEntry(SPdrBlock *entry, SPdrStream *stream) __asm__("FUN_0938e928");
int getPdrEntryType(const SPdrBlock *entry) __asm__("FUN_0938e9f0");
int openPdrEntry(const SPdrBlock *entry, SPdrStream *stream) __asm__("FUN_0938ea00");

#endif
