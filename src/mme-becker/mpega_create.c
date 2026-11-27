#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

struct mpega_param {
    const char *name;
    const char *desc;
    int off;
    void *def;
    int flags;
};

struct mpega_params {
    struct mpega_param p[5];
};

struct mpega_priv {
    char pad0[16];
    pthread_mutex_t m10;
    pthread_mutex_t m18;
    char pad1[0xa8 - 32];
    int fa8;
    char pad2[4];
    struct mpega_param *params;
    void (*close_cb)(void);
};

struct mpega_filter;

struct mpega_pad {
    int type;
    char *name;
    int dir;
    unsigned int flags;
    unsigned int f10;
    char pad0[0x470 - 0x14];
    struct mpega_filter *filter;
    char pad1[0x488 - 0x474];
};

struct mpega_filter {
    int type;
    char *name;
    struct mpega_pad *pad2;
    struct mpega_pad *pad;
    struct mpega_priv *priv;
    char pad0[0x1c - 0x14];
};

extern int mpega_count __asm__("d_08227e28");
extern const struct mpega_params mpega_params_template __asm__("d_081f68f0");

int mpega_destroy(struct mpega_filter *o);

struct mpega_filter *mpega_create(void)
{
    struct mpega_filter *o;
    struct mpega_param *p;
    char name[32];

    if ((o = calloc(1, sizeof *o)) == NULL)
        return NULL;
    sprintf(name, "MPEGAParser%d", mpega_count++);
    if ((o->name = strdup(name)) == NULL)
        goto fail;
    o->type = 2;
    if ((o->priv = calloc(1, sizeof *o->priv)) == NULL)
        goto fail;
    if ((o->priv->params = malloc(sizeof(struct mpega_params))) == NULL)
        goto fail;
    *(struct mpega_params *)o->priv->params = mpega_params_template;
    for (p = o->priv->params; p->name; p++)
        p->off = (int)o->priv + p->off;
    if ((o->pad2 = calloc(1, sizeof *o->pad2)) == NULL)
        goto fail;
    if ((o->pad2->name = strdup("MPEGAudioIn")) == NULL)
        goto fail;
    o->pad2->type = 4;
    o->pad2->filter = o;
    o->pad2->flags |= 0x10;
    o->pad2->dir = 1;
    o->pad2->f10 = 0x80000004;
    if ((o->pad = calloc(1, sizeof *o->pad)) == NULL)
        goto fail;
    if ((o->pad->name = strdup("MPEGAudioPacketsOut")) == NULL)
        goto fail;
    if (pthread_mutex_init(&o->priv->m18, NULL) != 0)
        goto fail;
    if (pthread_mutex_init(&o->priv->m10, NULL) != 0)
        goto fail;
    o->pad->type = 4;
    o->pad->filter = o;
    o->pad->dir = 2;
    o->pad->f10 = 4;
    o->priv->fa8 = 400;
    return o;
fail:
    mpega_destroy(o);
    return NULL;
}
