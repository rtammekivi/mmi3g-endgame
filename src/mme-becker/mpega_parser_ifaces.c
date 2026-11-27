#include <stdlib.h>
#include <string.h>
#include <pthread.h>

struct mi_format {
    const char *mime;
    const char *ext;
    const char *desc;
};

struct mi_iface {
    const char *name;
    const char *desc;
    void *value;
    int *range;
    unsigned flags;
};

struct mi_priv {
    char pad0[0x18];
    pthread_mutex_t m18;
    char pad1[0x7c - 0x20];
    int seek;
    char pad2[0xb0 - 0x80];
    struct mi_iface *ifaces;
};

struct mi_obj {
    int type;
    char *name;
    void *pad2;
    void *pad;
    struct mi_priv *priv;
};

extern struct mi_iface mpega_params_template[] __asm__("d_081f68f0");

static const struct mi_format mpega_formats[] = {
    { "audio/x-mpeg", "mp3,mp2,mpa,mpega", "MPEG Audio" },
    { NULL, NULL, NULL },
};

struct mi_iface *mpega_parser_get_ifaces(struct mi_obj *o)
{
    if (o != NULL && o->type == 2)
        return o->priv->ifaces;
    return NULL;
}

int mpega_parser_set_iface(struct mi_obj *o, const char *name, int *val)
{
    unsigned i;
    struct mi_iface *e;

    if (name != NULL && o != NULL && o->type == 2) {
        e = o->priv->ifaces;
        for (i = 0; i < 4; i++) {
            if (strcmp(mpega_params_template[i].name, name) == 0 && (mpega_params_template[i].flags & 0x20000000)) {
                if ((mpega_params_template[i].flags & 0xff) == 1) {
                    int v = *val;
                    int *r = mpega_params_template[i].range;
                    if (v < r[0])
                        v = r[0];
                    if (v > r[1])
                        v = r[1];
                    *(int *)e[i].value = v;
                }
                return 0;
            }
        }
    }
    return 22;
}

int mpega_parser_accepts(const char *name)
{
    int i;

    for (i = 0; mpega_formats[i].mime != NULL; i++)
        if (strcmp(mpega_formats[i].mime, name) == 0)
            return 80;
    return 0;
}

int mpega_parser_stop(struct mi_obj *o)
{
    pthread_mutex_lock(&o->priv->m18);
    o->priv->seek = 1;
    pthread_mutex_unlock(&o->priv->m18);
    return 0;
}
