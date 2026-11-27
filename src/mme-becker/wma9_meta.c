#include <stdlib.h>
#include <string.h>

#define WMA9_META_MAX 101

struct wmm_meta {
    int type[WMA9_META_MAX];
    int len[WMA9_META_MAX];
    char *name[WMA9_META_MAX];
    void *value[WMA9_META_MAX];
    int keep[WMA9_META_MAX];
    int count;
};

struct wmm_priv {
    char pad[0x90];
    struct wmm_meta *meta;
    void *notify;
};

struct wmm_obj {
    int type;
    char *name;
    void *pad;
    void *pad2;
    struct wmm_priv *priv;
};

int wma9_meta_find(struct wmm_meta *m, const char *name, int idx, void **value, int *len, int *type)
{
    int i;

    for (i = 0; i < m->count; i++) {
        if (strcmp(m->name[i], name) == 0) {
            if (idx == 0) {
                *value = m->value[i];
                *len = m->len[i];
                *type = m->type[i];
                return 1;
            }
            idx--;
        }
    }
    return 0;
}

int wma9_meta_next(struct wmm_meta *m, int *it, char **name, void **value, int *len, int *type)
{
    if (*it >= m->count)
        return 0;
    *name = m->name[*it];
    *value = m->value[*it];
    *len = m->len[*it];
    *type = m->type[*it];
    (*it)++;
    return 1;
}

int wma9_parser_get_meta(struct wmm_obj *o, struct wmm_meta **out)
{
    if (o == NULL || out == NULL)
        return 22;
    if (o->priv->meta != NULL) {
        *out = o->priv->meta;
        return 0;
    }
    return 0xfcc;
}

void wma9_meta_release(void)
{
}

int wma9_parser_meta_find(struct wmm_meta *m, const char *name, int idx, void **value, int *len, int *type)
{
    return wma9_meta_find(m, name, idx, value, len, type);
}

int wma9_parser_meta_next(struct wmm_meta *m, int *it, char **name, void **value, int *len, int *type)
{
    return wma9_meta_next(m, it, name, value, len, type);
}

int wma9_parser_meta_types(void *o, int *type, int *it)
{
    if (*it == 0) {
        *type = 4;
        (*it)++;
        return 0;
    }
    return -1;
}

void wma9_parser_set_notify(struct wmm_obj *o, void *cb)
{
    o->priv->notify = cb;
}

int wma9_parser_meta_flags(void)
{
    return 0;
}
