#ifndef NAVDATAQUEUE_H
#define NAVDATAQUEUE_H

typedef struct SNavDataQueue SNavDataQueue;
typedef void (*NavQueueHandler)(SNavDataQueue *queue, int event, int result, int reserved, const void *data, unsigned size);
typedef void (*NavQueueIdle)(int ticks);

typedef struct SMuxSync {
    int m_0[4];
} SMuxSync;

struct SNavDataQueue {
    const char *m_name;
    int m_id;
    NavQueueHandler m_handler;
    short m_isInitialized;
    char *m_storage;
    unsigned m_size;
    int m_count;
    unsigned m_writeOffset;
    unsigned m_readOffset;
    unsigned m_flags;
    SMuxSync m_mutex;
};

int muxInitialize(SMuxSync *mutex) __asm__("FUN_08e88ff4");
int muxLock(SMuxSync *mutex, int timeout) __asm__("FUN_08e890c4");
int muxUnlock(SMuxSync *mutex) __asm__("FUN_08e8916c");
void *memcpy(void *target, const void *source, unsigned size);
unsigned alignSize(unsigned size) __asm__("FUN_081fb6e4");

int navQueue_notify(SNavDataQueue *queue, int event, int result, const void *data, unsigned size) __asm__("FUN_081fb5f4");
int navQueue_initialize(SNavDataQueue *queue, void *storage, unsigned size, const char *name, int id, NavQueueHandler handler) __asm__("FUN_081fb630");
int navQueue_findSpace(SNavDataQueue *queue, unsigned size) __asm__("FUN_081fb6fa");
int navQueue_isValid(SNavDataQueue *queue) __asm__("FUN_081fb76e");
void *navQueue_reserve(SNavDataQueue *queue, unsigned size) __asm__("FUN_081fb790");
unsigned navQueue_freeSize(SNavDataQueue *queue) __asm__("FUN_081fb834");
unsigned navQueue_readSize(SNavDataQueue *queue, int isConsumed) __asm__("FUN_081fb8a0");
int navQueue_release(SNavDataQueue *queue) __asm__("FUN_081fb910");
void *navQueue_peek(SNavDataQueue *queue, unsigned *size) __asm__("FUN_081fb9b8");
void navQueue_copyData(SNavDataQueue *queue, void *target, unsigned size, int isConsumed) __asm__("FUN_081fba94");
int navQueue_copy(SNavDataQueue *queue, void *target, unsigned size, unsigned *count) __asm__("FUN_081fbae8");
int navQueue_read(SNavDataQueue *queue, void *target, unsigned size, unsigned *count, int timeout, NavQueueIdle idle) __asm__("FUN_081fbb98");
int navQueue_commit(SNavDataQueue *queue, unsigned size) __asm__("FUN_081fbdb8");
int navQueue_write(SNavDataQueue *queue, const void *data, unsigned size, int timeout, NavQueueIdle idle) __asm__("FUN_081fbe88");
void navQueue_writeSize(SNavDataQueue *queue, unsigned size) __asm__("FUN_081fbd4c");
void navQueue_wrap(SNavDataQueue *queue) __asm__("FUN_081fbd84");

#endif
