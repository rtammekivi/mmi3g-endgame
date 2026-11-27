#include <stdlib.h>
#include "mpega_tags.h"

void mpega_tags_free(struct mpega_tags *t);

int mpega_destroy(struct mpega_filter *o)
{
    if (o == NULL)
        return 22;
    if (o->priv != NULL) {
        if (o->priv->tags != NULL) {
            mpega_tags_free(o->priv->tags);
            o->priv->tags = NULL;
        }
        if (o->priv->f9c != NULL)
            free(o->priv->f9c);
        if (o->priv->fb0 != NULL)
            free(o->priv->fb0);
        pthread_mutex_destroy(&o->priv->m10);
        pthread_mutex_destroy(&o->priv->m18);
        free(o->priv);
    }
    if (o->pad2 != NULL) {
        if (o->pad2->name != NULL)
            free(o->pad2->name);
        free(o->pad2);
    }
    if (o->pad != NULL) {
        if (o->pad->name != NULL)
            free(o->pad->name);
        free(o->pad);
    }
    if (o->name != NULL)
        free(o->name);
    free(o);
    return 0;
}
