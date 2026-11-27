#include <stdlib.h>
#include "mpega_tags.h"

void mpega_tags_free(struct mpega_tags *t)
{
    int i;

    if (t) {
        free(t->buf);
        for (i = 0; i < t->count; i++) {
            free(t->name[i]);
            if (t->owned[i])
                free(t->value[i]);
        }
        free(t);
    }
}
