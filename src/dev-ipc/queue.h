#ifndef QUEUE_H
#define QUEUE_H

typedef struct queue_slot {
    void *data;
    unsigned size;
} queue_slot_t;

typedef struct queue_reader {
    unsigned pos;
    unsigned free;
    unsigned char used;
} queue_reader_t;

typedef struct queue {
    unsigned size;
    unsigned count;
    queue_slot_t *slots;
    unsigned write;
    unsigned readerCount;
    unsigned maxReaders;
    queue_reader_t *readers;
    void *mutex;
} queue_t;

void queueReset(queue_t *queue) __asm__("FUN_08047cc0");
queue_t *queueCreate(unsigned maxReaders, unsigned size, unsigned count) __asm__("FUN_08047d20");
void queueDestroy(queue_t *queue) __asm__("FUN_08047ea0");
int queueAddReader(queue_t *queue) __asm__("FUN_08047f60");
void queueRemoveReader(queue_t *queue, int reader) __asm__("FUN_08048000");
void queueLock(queue_t *queue) __asm__("FUN_08048060");
void queueUnlock(queue_t *queue) __asm__("FUN_080480a0");
int queueIsEmpty(queue_t *queue, int reader) __asm__("FUN_080480e0");
void *queueReadPtr(queue_t *queue, int reader) __asm__("FUN_08048160");
void queueReadDone(queue_t *queue, int reader) __asm__("FUN_080481e0");
unsigned queueFree(queue_t *queue) __asm__("FUN_08048260");
void *queueWritePtrSize(queue_t *queue, unsigned size) __asm__("FUN_080482c0");
void *queueWritePtr(queue_t *queue) __asm__("FUN_08048380");
void queueWriteDone(queue_t *queue) __asm__("FUN_080483c0");
unsigned queueMaxSize(queue_t *queue) __asm__("FUN_08048460");
unsigned queueWriteSize(queue_t *queue) __asm__("FUN_080484c0");

#endif
