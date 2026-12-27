#ifndef CDMRINGBUFFER_H
#define CDMRINGBUFFER_H

enum ERingResult {
    RING_OK = 0,
    RING_INVALID_SIZE = -1,
    RING_TIMEOUT = -2,
    RING_NOT_INITIALIZED = -3,
    RING_INVALID_PARAMETER = -4,
    RING_CORRUPT = -5,
    RING_EMPTY = -6
};

enum ERingEvent {
    RING_PUT = 1,
    RING_REMOVE,
    RING_PEEK,
    RING_GET,
    RING_CREATE
};

typedef struct SRingBuffer SRingBuffer;

typedef void (*TRingCallback)(SRingBuffer *ring, int event, int result, int tag, const void *data, unsigned int length);
typedef int (*TRingWait)(int ticks);

struct SRingBuffer {
    int m_0;
    int m_4;
    TRingCallback m_callback;
    volatile unsigned int m_read;
    volatile unsigned int m_write;
    unsigned int m_count;
    unsigned int m_itemSize;
    unsigned int *m_lengths;
    int *m_tags;
    char *m_data;
};

int createRing(SRingBuffer *ring, unsigned int count, unsigned int itemSize, unsigned int *lengths, int *tags, char *data,
    int first, int second, TRingCallback callback) __asm__("FUN_08ea1758");
int putRingItem(SRingBuffer *ring, const void *data, unsigned int length, int tag, int timeout, TRingWait wait)
    __asm__("FUN_08ea17d8");
int removeRingItem(SRingBuffer *ring) __asm__("FUN_08ea1958");
int getRingItem(SRingBuffer *ring, void *data, unsigned int size, unsigned int *length, int *tag, int timeout,
    TRingWait wait) __asm__("FUN_08ea19f8");
int peekRingItem(SRingBuffer *ring, void *data, unsigned int size, unsigned int *length, int *tag)
    __asm__("FUN_08ea1b88");
int hasRingSpace(const SRingBuffer *ring) __asm__("FUN_08ea1cb4");

#endif
