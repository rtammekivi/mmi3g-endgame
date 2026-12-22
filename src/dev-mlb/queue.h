#ifndef QUEUE_H
#define QUEUE_H

#include <pthread.h>

typedef struct {
	void					*data;
	unsigned				size;
} QUEUE_ELEMENT;

typedef struct {
	unsigned				read;
	unsigned				free;
	unsigned char			used;
} QUEUE_READER;

typedef struct {
	unsigned				size;
	unsigned				count;
	QUEUE_ELEMENT			*elements;
	unsigned				write;
	unsigned				reader_count;
	unsigned				reader_max;
	QUEUE_READER			*readers;
	void *mutex;
} QUEUE;

void queueReset(QUEUE *q);
QUEUE *queueCreate(unsigned readers, unsigned size, unsigned count);
void queueDestroy(QUEUE *q);
int queueCreateReader(QUEUE *q);
void queueDestroyReader(QUEUE *q, int reader);
void queueLock(QUEUE *q);
void queueUnlock(QUEUE *q);
int queueIsEmpty(QUEUE *q, int reader);
void *queueGetReadData(QUEUE *q, int reader);
void queueReadDone(QUEUE *q, int reader);
unsigned queueGetFree(QUEUE *q);
void *queueGetWriteDataExt(QUEUE *q, unsigned size);
void *queueGetWriteData(QUEUE *q);
void queueWriteDone(QUEUE *q);
unsigned queueGetMaxSize(QUEUE *q);
unsigned queueGetWriteSize(QUEUE *q);

#endif
