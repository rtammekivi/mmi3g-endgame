#ifndef LIST_H
#define LIST_H

#include <pthread.h>

typedef struct {
	unsigned				count;
	unsigned				size;
	unsigned				max;
	char					*data;
	pthread_mutex_t			*mutex;
} LIST;

void listClear(LIST *l);
LIST *listCreate(unsigned size, unsigned max);
void listDestroy(LIST *l);
void listLock(LIST *l);
void listUnlock(LIST *l);
int listIsEmpty(LIST *l);
unsigned listGetCount(LIST *l);
void *listAdd(LIST *l);
void listRemove(LIST *l, unsigned index);
void *listGet(LIST *l, unsigned index);

#endif
