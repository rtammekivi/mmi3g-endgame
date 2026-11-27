#include <stdlib.h>
#include <stdint.h>
#include <string.h>

struct wi_format {
    const char *name;
    int a;
    int b;
};

struct wi_iface {
    const char *name;
    int type;
    void *value;
    int *range;
    unsigned flags;
};

struct wi_priv {
    int rate;
    int offset;
    int pos;
    char pad[0x20 - 0xc];
    int bitrate;
    char pad2[0xa0 - 0x24];
    int64_t duration;
    char pad3[0xac - 0xa8];
    struct wi_iface *ifaces;
};

struct wi_obj {
    int type;
    char *name;
    void *pad2;
    void *pad;
    struct wi_priv *priv;
};

extern struct wi_format wav_formats[] __asm__("d_081dc534");
extern struct wi_iface wav_ifaces[] __asm__("d_081dc3ac");

int wav_parser_accepts(const char *name)
{
    int i;

    for (i = 0; wav_formats[i].name != NULL; i++)
        if (strcmp(wav_formats[i].name, name) == 0)
            return 90;
    return 0;
}

struct wi_iface *wav_parser_get_ifaces(struct wi_obj *o)
{
    struct wi_priv *p;

    if (o != NULL && o->type == 2) {
        p = o->priv;
        if (p->bitrate != 0)
            p->duration = (int64_t)p->pos * 1000000 / p->bitrate;
        return o->priv->ifaces;
    }
    return NULL;
}

int wav_parser_set_iface(struct wi_obj *o, const char *name, int *val)
{
    unsigned i;
    struct wi_iface *e;

    if (name != NULL && o != NULL && o->type == 2) {
        e = o->priv->ifaces;
        for (i = 0; i < 2; i++) {
            if (strcmp(wav_ifaces[i].name, name) == 0 && (wav_ifaces[i].flags & 0x20000000)) {
                if ((wav_ifaces[i].flags & 0xff) == 1) {
                    int v = *val;
                    int *r = wav_ifaces[i].range;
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
