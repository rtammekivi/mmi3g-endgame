#include <stdlib.h>
#include <string.h>
#include "mutex.h"
#include "list.h"

void listClear(LIST *l)
{
	if (l != NULL)
		l->count = 0;
}

LIST *listCreate(unsigned size, unsigned max)
{
	LIST *l;

	l = calloc(1, sizeof(*l));
	if (l != NULL) {
		l->data = calloc(max, size);
		if (l->data == NULL) {
			free(l);
			return NULL;
		}
		l->max = max;
		l->size = size;
		l->mutex = mutexCreate();
		listClear(l);
	}
	return l;
}

void listDestroy(LIST *l)
{
	if (l != NULL) {
		if (l->data != NULL)
			free(l->data);
		l->data = NULL;
		free(l);
	}
}

void listLock(LIST *l)
{
	if (l != NULL)
		mutexLock(l->mutex);
}

void listUnlock(LIST *l)
{
	if (l != NULL)
		mutexUnlock(l->mutex);
}

int listIsEmpty(LIST *l)
{
	if (l != NULL && l->count == 0)
		return 1;
	return 0;
}

unsigned listGetCount(LIST *l)
{
	if (l == NULL)
		return 0;
	return l->count;
}

void *listAdd(LIST *l)
{
	void *p = NULL;

	if (l != NULL) {
		if (l->count < l->max) {
			p = l->data + l->count * l->size;
			l->count++;
		}
	}
	return p;
}

void listRemove(LIST *l, unsigned index)
{
	unsigned i;

	if (l != NULL) {
		if (index < l->count) {
			for (i = index; i < l->count - 1; i++)
				memcpy(l->data + i * l->size, l->data + (i + 1) * l->size, l->size);
			l->count--;
		}
	}
}

void *listGet(LIST *l, unsigned index)
{
	void *p = NULL;

	if (l != NULL) {
		if (index < l->count)
			p = l->data + index * l->size;
	}
	return p;
}
