#include "scp.h"
#include "gcf.h"

typedef struct GCFStrArray {
    void *ll;
} GCFStrArray;

int StarRec_LL_init(void **ll);
int StarRec_LL_deInit(void **ll);
int StarRec_LL_clear(void *ll);
int StarRec_LL_size(void *ll, unsigned int *size);
int StarRec_LL_getFirst(void *ll, void **item);
int StarRec_LL_getNext(void *ll, void **item);
int StarRec_LL_addFirst(void *ll, void *item);
int StarRec_LL_addLast(void *ll, void *item);
int StarRec_LL_add(void *ll, void *after, void *item);
int StarRec_LL_remove(void *ll, void *item);
int GCFStruct_CountListElements(GCFFV *list, int *count);
int itostr(int value, char **text);
int strtoi(const char *text, int len, int *value);

int GCFStrArray_RemoveAll(GCFStrArray *arr);
int GCFStrArray_DeInit(GCFStrArray **pa);
int GCFStrArray_Get(GCFStrArray *arr, unsigned int index, char **item);
int GCFStrArray_Add(GCFStrArray *arr, const char *text);
int GCFStrArray_AddRef(GCFStrArray *arr, char *text);
int GCFStrArray_AddByInteger(GCFStrArray *arr, int value);

int GCFStrArray_AllocateNew(GCFStrArray *arr, unsigned int size, char **item)
{
    int ret = 0;

    if (arr == NULL) {
        ret = 3;
    } else if (size == 0) {
        ret = 3;
    } else if (item == NULL) {
        ret = 3;
    } else {
        *item = internStarRec_PAL_calloc(size, 1);
        if (*item == NULL) {
            ret = 2;
        } else if (StarRec_LL_addLast(arr->ll, *item) != 0) {
            internStarRec_PAL_free(*item);
            *item = NULL;
            ret = 1;
        } else {
            StarRec_PAL_memset(*item, 0, size);
        }
    }
    return ret;
}

int GCFStrArray_Get(GCFStrArray *arr, unsigned int index, char **item)
{
    int ret = 4;
    unsigned int size = 0;
    void *e = NULL;
    unsigned int i = 0;

    if (arr == NULL) {
        ret = 3;
    } else if (item == NULL) {
        ret = 3;
    } else if (StarRec_LL_size(arr->ll, &size) != 0) {
        ret = 1;
    } else if (index >= size) {
        ret = 4;
    } else if (StarRec_LL_getFirst(arr->ll, &e) != 0) {
        ret = 1;
    } else {
        while (e != NULL) {
            if (index == i) {
                *item = e;
                e = NULL;
                ret = 0;
            } else if (StarRec_LL_getNext(arr->ll, &e) != 0) {
                e = NULL;
            } else {
                i++;
            }
        }
    }
    return ret;
}

int GCFStrArray_RemoveAll(GCFStrArray *arr)
{
    unsigned int size = 0;
    void *e = NULL;
    int ret = 0;

    if (arr == NULL) {
        ret = 3;
    } else if (StarRec_LL_size(arr->ll, &size) != 0) {
        ret = 1;
    } else if (size != 0) {
        if (StarRec_LL_getFirst(arr->ll, &e) != 0) {
            ret = 1;
        } else {
            while (e != NULL) {
                internStarRec_PAL_free(e);
                if (StarRec_LL_getNext(arr->ll, &e) != 0)
                    e = NULL;
            }
            if (StarRec_LL_clear(arr->ll) != 0)
                ret = 1;
        }
    }
    return ret;
}

int GCFStrArray_DeInit(GCFStrArray **pa)
{
    int ret = 0;

    if (pa == NULL) {
        ret = 3;
    } else if (*pa == NULL) {
        ret = 3;
    } else if ((*pa)->ll != NULL) {
        ret = GCFStrArray_RemoveAll(*pa);
        if (StarRec_LL_deInit(&(*pa)->ll) != 0)
            ret = 1;
        internStarRec_PAL_free(*pa);
        *pa = NULL;
    }
    return ret;
}

int GCFStrArray_Init(GCFStrArray **pa)
{
    int ret = 0;

    if (pa == NULL) {
        ret = 3;
    } else if (*pa != NULL) {
        ret = 3;
    } else {
        *pa = internStarRec_PAL_malloc(sizeof(GCFStrArray));
        if (*pa == NULL) {
            ret = 2;
        } else {
            StarRec_PAL_memset(*pa, 0, sizeof(GCFStrArray));
            if (StarRec_LL_init(&(*pa)->ll) != 0)
                ret = 1;
            if (ret != 0)
                GCFStrArray_DeInit(pa);
        }
    }
    return ret;
}

int GCFStrArray_GetNumOfItems(GCFStrArray *arr, unsigned int *count)
{
    int ret = 0;

    if (arr == NULL) {
        ret = 3;
    } else if (count == NULL) {
        ret = 3;
    } else if (StarRec_LL_size(arr->ll, count) != 0) {
        ret = 1;
    }
    return ret;
}

int GCFStrArray_Add(GCFStrArray *arr, const char *text)
{
    int ret = 0;
    char *copy;

    if (arr == NULL) {
        ret = 3;
    } else if (text == NULL) {
        ret = 3;
    } else {
        copy = internStarRec_PAL_malloc(StarRec_PAL_strlen(text) + 1);
        if (copy == NULL) {
            ret = 2;
        } else {
            StarRec_PAL_strcpy(copy, text);
            if (StarRec_LL_addLast(arr->ll, copy) != 0) {
                ret = 1;
                internStarRec_PAL_free(copy);
            }
        }
    }
    return ret;
}

int GCFStrArray_AddRef(GCFStrArray *arr, char *text)
{
    int ret = 0;

    if (arr == NULL) {
        ret = 3;
    } else if (text == NULL) {
        ret = 3;
    } else if (StarRec_LL_addLast(arr->ll, text) != 0) {
        ret = 1;
    }
    return ret;
}

int GCFStrArray_Remove(GCFStrArray *arr, unsigned int index)
{
    int ret = 4;
    void *e = NULL;
    unsigned int size = 0;
    unsigned int i = 0;

    if (arr == NULL) {
        ret = 3;
    } else if (StarRec_LL_size(arr->ll, &size) != 0) {
        ret = 1;
    } else if (index >= size) {
        ret = 4;
    } else if (StarRec_LL_getFirst(arr->ll, &e) != 0) {
        ret = 1;
    } else {
        while (e != NULL) {
            if (index == i) {
                if (StarRec_LL_remove(arr->ll, e) != 0) {
                    e = NULL;
                    ret = 1;
                } else {
                    internStarRec_PAL_free(e);
                    e = NULL;
                    ret = 0;
                }
            } else if (StarRec_LL_getNext(arr->ll, &e) != 0) {
                e = NULL;
            } else {
                i++;
            }
        }
    }
    return ret;
}

int GCFStrArray_GetAsInteger(GCFStrArray *arr, unsigned int index, int *value)
{
    int ret = 4;
    void *e = NULL;
    unsigned int size = 0;
    unsigned int i = 0;

    if (arr == NULL) {
        ret = 3;
    } else if (value == NULL) {
        ret = 3;
    } else if (StarRec_LL_size(arr->ll, &size) != 0) {
        ret = 1;
    } else if (index >= size) {
        ret = 4;
    } else if (StarRec_LL_getFirst(arr->ll, &e) != 0) {
        ret = 1;
    } else {
        while (e != NULL) {
            if (index == i) {
                if (strtoi(e, StarRec_PAL_strlen(e), value) != 0)
                    ret = 0;
                else
                    ret = 1;
                e = NULL;
            } else if (StarRec_LL_getNext(arr->ll, &e) != 0) {
                e = NULL;
            } else {
                i++;
            }
        }
    }
    return ret;
}

int GCFStrArray_AddByInteger(GCFStrArray *arr, int value)
{
    int ret = 1;
    char *text = NULL;

    if (arr == NULL) {
        ret = 3;
    } else if (itostr(value, &text) != 0) {
        if (GCFStrArray_AddRef(arr, text) != 0)
            internStarRec_PAL_free(text);
        else
            ret = 0;
    }
    return ret;
}

int GCFStrArray_Merge(GCFStrArray *arr, GCFStrArray **from)
{
    int ret = 0;
    void *e = NULL;
    unsigned int size = 0;

    if (arr == NULL) {
        ret = 3;
    } else if (from == NULL) {
        ret = 3;
    } else {
        if (StarRec_LL_size((*from)->ll, &size) != 0) {
            ret = 1;
        } else if (size != 0) {
            if (StarRec_LL_getFirst((*from)->ll, &e) != 0) {
                ret = 1;
            } else {
                while (e != NULL) {
                    if (StarRec_LL_addLast(arr->ll, e) != 0) {
                        ret = 1;
                        e = NULL;
                    } else if (StarRec_LL_getNext((*from)->ll, &e) != 0) {
                        e = NULL;
                    }
                }
            }
        }
        if (ret == 0) {
            if (StarRec_LL_deInit(&(*from)->ll) != 0)
                ret = 1;
            internStarRec_PAL_free(*from);
            *from = NULL;
        }
    }
    return ret;
}

int GCFStrArray_AddAt(GCFStrArray *arr, unsigned int index, const char *text)
{
    int ret = 0;
    char *after = NULL;
    unsigned int size = 0;
    char *copy;

    if (arr == NULL) {
        ret = 3;
    } else if (text == NULL) {
        ret = 3;
    } else if (StarRec_LL_size(arr->ll, &size) != 0) {
        ret = 1;
    } else {
        copy = internStarRec_PAL_malloc(StarRec_PAL_strlen(text) + 1);
        if (copy == NULL) {
            ret = 2;
        } else {
            StarRec_PAL_strcpy(copy, text);
            if (index == 0) {
                if (StarRec_LL_addFirst(arr->ll, copy) != 0) {
                    internStarRec_PAL_free(copy);
                    ret = 1;
                }
            } else if (index < size) {
                ret = GCFStrArray_Get(arr, index - 1, &after);
                if (ret != 0) {
                    internStarRec_PAL_free(copy);
                    ret = 1;
                } else if (StarRec_LL_add(arr->ll, after, copy) != 0) {
                    internStarRec_PAL_free(copy);
                    ret = 1;
                }
            } else {
                internStarRec_PAL_free(copy);
                ret = 4;
            }
        }
    }
    return ret;
}

int GCFStrArray_AddGcfFvStringList(GCFStrArray *arr, GCFFV *list)
{
    int ret = 0;
    int count = 0;
    GCFFV *fv;

    if (arr == NULL) {
        ret = 3;
    } else if (list == NULL) {
        ret = 3;
    } else if (GCFStruct_CountListElements(list, &count) != 0) {
        ret = 1;
    } else if (count > 0) {
        fv = list->value.list;
        while (fv != NULL) {
            if (GCFStrArray_Add(arr, fv->value.text) != 0) {
                fv = NULL;
                ret = 1;
            } else {
                fv = fv->next;
            }
        }
    }
    return ret;
}

int GCFStrArray_Contained(GCFStrArray *arr, const char *text)
{
    int ret = 5;
    void *e = NULL;
    unsigned int size = 0;

    if (arr == NULL) {
        ret = 3;
    } else if (text == NULL) {
        ret = 3;
    } else if (StarRec_LL_size(arr->ll, &size) != 0) {
        ret = 1;
    } else if (size != 0) {
        if (StarRec_LL_getFirst(arr->ll, &e) != 0) {
            ret = 1;
        } else {
            while (e != NULL) {
                if (StarRec_PAL_strcmp(e, text) == 0) {
                    ret = 6;
                    e = NULL;
                } else if (StarRec_LL_getNext(arr->ll, &e) != 0) {
                    e = NULL;
                }
            }
        }
    }
    return ret;
}

int GCFStrArray_AddGcfFvStringListAsInteger(GCFStrArray *arr, GCFFV *list)
{
    int ret = 0;
    int count = 0;
    GCFFV *fv;

    if (arr == NULL) {
        ret = 3;
    } else if (list == NULL) {
        ret = 3;
    } else if (GCFStruct_CountListElements(list, &count) != 0) {
        ret = 1;
    } else if (count > 0) {
        fv = list->value.list;
        while (fv != NULL) {
            if (GCFStrArray_AddByInteger(arr, fv->value.number) != 0) {
                fv = NULL;
                ret = 1;
            } else {
                fv = fv->next;
            }
        }
    }
    return ret;
}
