#include <stddef.h>

void *internStarRec_PAL_malloc(unsigned int size);
void internStarRec_PAL_free(void *ptr);

typedef struct LLNode {
    struct LLNode *next;
    void *data;
} LLNode;

typedef struct LL {
    LLNode *first;
    LLNode *cur;
    LLNode *last;
} LL;

typedef int (*LLCompare)(void *data, void *key);

static LLNode *ll_find(LL *l, void *data)
{
    LLNode *res = NULL;
    LLNode *n;

    if (l != NULL && data != NULL) {
        n = l->cur;
        if (n != NULL) {
            if (n->data == data) {
                res = n;
            } else {
                n = l->last;
                if (n->data == data) {
                    res = n;
                } else {
                    res = l->first;
                    while (res != NULL && res->data != data)
                        res = res->next;
                }
            }
        }
    }
    return res;
}

static int ll_unlink(LL *l, LLNode *n)
{
    int rc = 3;
    LLNode *first;

    if (l == NULL || n == NULL) {
        rc = 4;
    } else {
        first = l->first;
        if (first != NULL) {
            if (l->last == first) {
                l->first = NULL;
                l->cur = NULL;
                l->last = NULL;
            } else if (n == first) {
                l->first = n->next;
                l->cur = n->next;
            } else {
                if (l->cur->next != n) {
                    l->cur = first;
                    while (l->cur->next != n)
                        l->cur = l->cur->next;
                }
                l->cur->next = n->next;
                if (n == l->last)
                    l->last = l->cur;
            }
            internStarRec_PAL_free(n);
            rc = 0;
        }
    }
    return rc;
}

int StarRec_LL_init(LL **pl)
{
    int rc = 0;
    LL *l;

    if (pl == NULL) {
        rc = 1;
    } else if (*pl != NULL) {
        rc = 1;
    } else {
        l = internStarRec_PAL_malloc(sizeof(LL));
        *pl = l;
        if (l == NULL) {
            rc = 2;
        } else {
            l->first = NULL;
            l->cur = NULL;
            l->last = NULL;
        }
    }
    return rc;
}

int StarRec_LL_clear(LL *l)
{
    int rc = 0;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else {
        for (n = l->first; n != NULL && rc == 0; n = l->first)
            rc = ll_unlink(l, n);
    }
    return rc;
}

int StarRec_LL_deInit(LL **pl)
{
    int rc = 1;

    if (pl != NULL) {
        if (*pl != NULL) {
            rc = StarRec_LL_clear(*pl);
            if (rc != 0) {
                rc = 4;
            } else {
                internStarRec_PAL_free(*pl);
                *pl = NULL;
            }
        }
    }
    return rc;
}

int StarRec_LL_addFirst(LL *l, void *data)
{
    int rc = 0;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (data == NULL) {
        rc = 1;
    } else {
        n = internStarRec_PAL_malloc(sizeof(LLNode));
        if (n == NULL) {
            rc = 2;
        } else {
            n->data = data;
            n->next = l->first;
            l->first = n;
            l->cur = n;
            if (l->last == NULL)
                l->last = n;
        }
    }
    return rc;
}

int StarRec_LL_addLast(LL *l, void *data)
{
    int rc = 0;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (data == NULL) {
        rc = 1;
    } else {
        n = internStarRec_PAL_malloc(sizeof(LLNode));
        if (n == NULL) {
            rc = 2;
        } else {
            n->next = NULL;
            n->data = data;
            if (l->last == NULL)
                l->first = n;
            else
                l->last->next = n;
            l->cur = n;
            l->last = n;
        }
    }
    return rc;
}

int StarRec_LL_add(LL *l, void *after, void *data)
{
    int rc = 0;
    LLNode *prev;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (after == NULL) {
        rc = 1;
    } else if (data == NULL) {
        rc = 1;
    } else {
        prev = ll_find(l, after);
        if (prev == NULL) {
            rc = 3;
        } else {
            n = internStarRec_PAL_malloc(sizeof(LLNode));
            if (n == NULL) {
                rc = 2;
            } else {
                n->next = prev->next;
                n->data = data;
                prev->next = n;
                l->cur = n;
                if (l->last == prev)
                    l->last = n;
            }
        }
    }
    return rc;
}

int StarRec_LL_getFirst(LL *l, void **out)
{
    int rc = 3;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (out == NULL) {
        rc = 1;
    } else if (*out != NULL) {
        rc = 1;
    } else {
        n = l->first;
        if (n != NULL) {
            l->cur = n;
            rc = 0;
            *out = n->data;
        }
    }
    return rc;
}

int StarRec_LL_getLast(LL *l, void **out)
{
    int rc = 3;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (out == NULL) {
        rc = 1;
    } else if (*out != NULL) {
        rc = 1;
    } else {
        n = l->last;
        if (n != NULL) {
            l->cur = n;
            rc = 0;
            *out = n->data;
        }
    }
    return rc;
}

int StarRec_LL_getCurrent(LL *l, void **out)
{
    int rc = 3;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (out == NULL) {
        rc = 1;
    } else if (*out != NULL) {
        rc = 1;
    } else {
        n = l->cur;
        if (n != NULL) {
            rc = 0;
            *out = n->data;
        }
    }
    return rc;
}

int StarRec_LL_getNext(LL *l, void **out)
{
    int rc = 3;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (out == NULL) {
        rc = 1;
    } else {
        n = l->cur;
        if (n != l->last) {
            LLNode *next = n->next;

            rc = 0;
            l->cur = next;
            *out = next->data;
        }
    }
    return rc;
}

int StarRec_LL_removeFirst(LL *l)
{
    int rc = 3;

    if (l == NULL) {
        rc = 1;
    } else if (l->first != NULL) {
        rc = ll_unlink(l, l->first);
    }
    return rc;
}

int StarRec_LL_removeLast(LL *l)
{
    int rc = 3;

    if (l == NULL) {
        rc = 1;
    } else if (l->last != NULL) {
        rc = ll_unlink(l, l->last);
    }
    return rc;
}

int StarRec_LL_remove(LL *l, void *data)
{
    int rc = 3;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (data == NULL) {
        rc = 1;
    } else {
        n = ll_find(l, data);
        if (n != NULL)
            rc = ll_unlink(l, n);
    }
    return rc;
}

int StarRec_LL_isEmpty(LL *l, int *out)
{
    int rc = 0;

    if (l == NULL) {
        rc = 1;
    } else if (out == NULL) {
        rc = 1;
    } else if (l->first == NULL) {
        *out = 1;
    } else {
        *out = 0;
    }
    return rc;
}

int StarRec_LL_size(LL *l, int *out)
{
    int rc = 0;
    LLNode *n;
    int count;

    if (l == NULL) {
        rc = 1;
    } else if (out == NULL) {
        rc = 1;
    } else {
        *out = 0;
        n = l->first;
        if (n != NULL) {
            count = 0;
            do {
                n = n->next;
                count++;
            } while (n != NULL);
            *out = count;
        }
    }
    return rc;
}

int StarRec_LL_seek(LL *l, void *data)
{
    int rc = 0;

    if (l == NULL) {
        rc = 1;
    } else if (data == NULL) {
        rc = 1;
    } else {
        l->cur = ll_find(l, data);
        if (l->cur == NULL) {
            rc = 3;
            l->cur = l->first;
        }
    }
    return rc;
}

int StarRec_LL_contains(LL *l, void *data, int *out)
{
    int rc = 0;

    if (l == NULL) {
        rc = 1;
    } else if (out == NULL) {
        rc = 1;
    } else if (data == NULL) {
        rc = 1;
    } else if (ll_find(l, data) != NULL) {
        *out = 1;
    } else {
        *out = 0;
    }
    return rc;
}

int StarRec_LL_search(LL *l, void **out, void *key, LLCompare cmp)
{
    int rc = 3;
    int res = -1;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (out == NULL) {
        rc = 1;
    } else if (key == NULL) {
        rc = 1;
    } else if (cmp == NULL) {
        rc = 1;
    } else {
        n = l->first;
        while (n != NULL && res != 0) {
            res = cmp(n->data, key);
            if (res == 0) {
                rc = 0;
                l->cur = n;
                *out = n->data;
            } else {
                n = n->next;
            }
        }
    }
    return rc;
}

int StarRec_LL_searchNext(LL *l, void **out, void *key, LLCompare cmp)
{
    int rc = 3;
    int res = -1;
    LLNode *n;

    if (l == NULL) {
        rc = 1;
    } else if (out == NULL) {
        rc = 1;
    } else if (key == NULL) {
        rc = 1;
    } else if (cmp == NULL) {
        rc = 1;
    } else if (l->cur != l->last) {
        n = l->cur->next;
        while (n != NULL && res != 0) {
            res = cmp(n->data, key);
            if (res == 0) {
                rc = 0;
                l->cur = n;
                *out = n->data;
            } else {
                n = n->next;
            }
        }
    }
    return rc;
}
