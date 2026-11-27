#include "cmdline.h"

void var_delset(struct var **set)
{
    struct var *v;

    for (v = *set; v != NULL; v = v->next)
        free(v);
}

char *var_get(struct var **set, const char *name)
{
    size_t len = strlen(name);
    struct var *v;

    for (v = *set; v != NULL; v = v->next)
        if (v->namelen == len && memcmp(name, v->name, len) == 0)
            return v->name + len;
    return NULL;
}

int var_set(struct var **set, const char *name, const char *value)
{
    size_t len = strlen(name);
    size_t vsize;
    struct var *v, *next;

    for (; (v = *set) != NULL; set = &v->next)
        if (v->namelen == len && memcmp(name, v->name, len) == 0)
            break;
    next = v != NULL ? v->next : NULL;
    if (value == NULL) {
        free(v);
        *set = next;
    } else {
        vsize = strlen(value) + 1;
        if ((v = realloc(v, offsetof(struct var, name) + len + vsize)) == NULL)
            return -1;
        *set = v;
        v->next = next;
        v->namelen = len;
        memcpy(v->name, name, len);
        memcpy(v->name + len, value, vsize);
    }
    return 0;
}
