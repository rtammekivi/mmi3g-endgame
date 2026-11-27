#include <stdlib.h>
#include <string.h>
#include "mpega_tags.h"

struct mmf_graph;
char *MmfGetGraphString(struct mmf_graph *graph, const char *name);

int mpega_tag_find(struct mpega_tags *t, char *name, int nth, char **value, int *b, int *c)
{
    int i;

    for (i = 0; i < t->count; i++) {
        if (strcmp(name, t->name[i]) == 0) {
            if (nth == 0) {
                *value = t->value[i];
                *b = t->b[i];
                *c = t->c[i];
                return 1;
            }
            nth--;
        }
    }
    return 0;
}

int mpega_tag_next(struct mpega_tags *t, int *idx, char **name, char **value, int *b, int *c)
{
    if (*idx >= t->count)
        return 0;
    *name = t->name[*idx];
    *value = t->value[*idx];
    *b = t->b[*idx];
    *c = t->c[*idx];
    (*idx)++;
    return 1;
}

int mpega_get_tags(struct mpega_filter *o, struct mpega_tags **out)
{
    struct mpega_tags *t;
    int rc;

    if (o == NULL || out == NULL)
        return 22;
    t = o->priv->tags;
    if (t == NULL)
        rc = 0xfcc;
    else {
        *out = t;
        rc = 0;
    }
    return rc;
}

void mpega_empty(void)
{
}

int mpega_tag_find2(struct mpega_tags *t, char *name, int nth, char **value, int *b, int *c)
{
    return mpega_tag_find(t, name, nth, value, b, c);
}

int mpega_tag_next2(struct mpega_tags *t, int *idx, char **name, char **value, int *b, int *c)
{
    return mpega_tag_next(t, idx, name, value, b, c);
}

int mpega_next_iface(void *o, int *type, int *idx)
{
    int rc;

    if (*idx)
        rc = -1;
    else {
        *type = 4;
        (*idx)++;
        rc = 0;
    }
    return rc;
}

void mpega_set_close_cb(struct mpega_filter *o, void (*cb)(void))
{
    o->priv->close_cb = cb;
}

int mpega_zero(void)
{
    return 0;
}

int mpega_quick_scan(struct mpega_filter *o)
{
    char *s = MmfGetGraphString(*(struct mmf_graph **)((char *)o + 24), "QuickMetadataScan");

    if (s && strtol(s, NULL, 10) > 0)
        return 1;
    return 0;
}
