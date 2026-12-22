#include <stdlib.h>
#include <string.h>
#include "mutex.h"
#include "queue.h"

void queueReset(QUEUE *q)
{
	unsigned i;

	if (q != NULL) {
		q->write = 0;
		for (i = 0; i < q->reader_count; i++) {
			if (q->readers[i].used == 1) {
				q->readers[i].read = q->write;
				q->readers[i].free = q->count;
			}
		}
	}
}

QUEUE *queueCreate(unsigned readers, unsigned size, unsigned count)
{
	QUEUE *q;
	unsigned i;
	int error;

	q = calloc(1, sizeof(*q));
	if (q != NULL) {
		error = 0;
		q->elements = calloc(count, sizeof(*q->elements));
		if (q->elements != NULL) {
			for (i = 0; i < count; i++) {
				q->elements[i].size = size;
				q->elements[i].data = malloc(size);
				if (q->elements[i].data == NULL)
					error = 1;
			}
			q->readers = calloc(readers, sizeof(*q->readers));
			if (q->readers == NULL)
				error = 1;
		} else
			error = 1;
		if (error) {
			if (q->elements != NULL) {
				for (i = 0; i < count; i++) {
					if (q->elements[i].data != NULL)
						free(q->elements[i].data);
				}
				if (q->elements != NULL)
					free(q->elements);
			}
			if (q->readers != NULL)
				free(q->readers);
			free(q);
			q = NULL;
		} else {
			q->reader_count = 0;
			q->reader_max = readers;
			q->count = count;
			q->size = size;
			q->mutex = mutexCreate();
			queueReset(q);
		}
	}
	return q;
}

void queueDestroy(QUEUE *q)
{
	unsigned i;

	if (q != NULL) {
		if (q->elements != NULL) {
			for (i = 0; i < q->count; i++) {
				if (q->elements[i].data != NULL)
					free(q->elements[i].data);
			}
			if (q->elements != NULL)
				free(q->elements);
		}
		if (q->readers != NULL)
			free(q->readers);
		if (q->mutex != NULL)
			mutexDestroy(q->mutex);
		free(q);
	}
}

int queueCreateReader(QUEUE *q)
{
	int reader = -1;
	unsigned i;

	if (q != NULL) {
		mutexLock(q->mutex);
		for (i = 0; i < q->reader_count; i++) {
			if (q->readers[i].used == 0) {
				reader = i;
				break;
			}
		}
		if (reader == -1) {
			if (q->reader_max > q->reader_count) {
				reader = q->reader_count;
				q->reader_count++;
			}
		}
		if (reader != -1) {
			q->readers[reader].used = 1;
			q->readers[reader].read = q->write;
			q->readers[reader].free = q->count;
		}
		mutexUnlock(q->mutex);
	}
	return reader;
}

void queueDestroyReader(QUEUE *q, int reader)
{
	if (q != NULL) {
		mutexLock(q->mutex);
		if (reader != -1)
			q->readers[reader].used = 0;
		mutexUnlock(q->mutex);
	}
}

void queueLock(QUEUE *q)
{
	if (q != NULL)
		mutexLock(q->mutex);
}

void queueUnlock(QUEUE *q)
{
	if (q != NULL)
		mutexUnlock(q->mutex);
}

int queueIsEmpty(QUEUE *q, int reader)
{
	int empty = 1;

	if (q != NULL && reader != -1) {
		mutexLock(q->mutex);
		empty = q->count == q->readers[reader].free;
		mutexUnlock(q->mutex);
	}
	return empty;
}

void *queueGetReadData(QUEUE *q, int reader)
{
	void *data = NULL;

	if (q != NULL && reader != -1) {
		mutexLock(q->mutex);
		if (q->count != q->readers[reader].free)
			data = q->elements[q->readers[reader].read].data;
		mutexUnlock(q->mutex);
	}
	return data;
}

void queueReadDone(QUEUE *q, int reader)
{
	unsigned next;

	if (q != NULL && reader != -1) {
		mutexLock(q->mutex);
		if (q->count != q->readers[reader].free) {
			next = q->readers[reader].read + 1;
			if (next >= q->count)
				next = 0;
			q->readers[reader].read = next;
			q->readers[reader].free++;
		}
		mutexUnlock(q->mutex);
	}
}

unsigned queueGetFree(QUEUE *q)
{
	unsigned i, count = 0;

	if (q != NULL) {
		count = q->count;
		for (i = 0; i < q->reader_count; i++) {
			if (q->readers[i].used == 1) {
				if (q->readers[i].free < count)
					count = q->readers[i].free;
			}
		}
	}
	return count;
}

void *queueGetWriteDataExt(QUEUE *q, unsigned size)
{
	void *data = NULL;

	if (q != NULL) {
		mutexLock(q->mutex);
		if (queueGetFree(q) != 0) {
			if (q->elements[q->write].size >= size) {
				data = q->elements[q->write].data;
			} else {
				data = malloc(size);
				if (data != NULL) {
					memcpy(data, q->elements[q->write].data, q->elements[q->write].size);
					free(q->elements[q->write].data);
					q->elements[q->write].data = data;
					q->elements[q->write].size = size;
				}
			}
		}
		mutexUnlock(q->mutex);
	}
	return data;
}

void *queueGetWriteData(QUEUE *q)
{
	if (q == NULL)
		return NULL;
	return queueGetWriteDataExt(q, q->size);
}

void queueWriteDone(QUEUE *q)
{
	unsigned i, next;

	if (q != NULL) {
		mutexLock(q->mutex);
		next = q->write + 1;
		if (next >= q->count)
			next = 0;
		q->write = next;
		for (i = 0; i < q->reader_count; i++) {
			if (q->readers[i].used == 1)
				q->readers[i].free--;
		}
		mutexUnlock(q->mutex);
	}
}

unsigned queueGetMaxSize(QUEUE *q)
{
	unsigned i, size = 0;

	if (q != NULL) {
		mutexLock(q->mutex);
		for (i = 0; i < q->count; i++) {
			if (q->elements[i].size > size)
				size = q->elements[i].size;
		}
		mutexUnlock(q->mutex);
	}
	return size;
}

unsigned queueGetWriteSize(QUEUE *q)
{
	unsigned size = 0;

	if (q != NULL) {
		mutexLock(q->mutex);
		size = q->elements[q->write].size;
		mutexUnlock(q->mutex);
	}
	return size;
}
