#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>

struct wc_iface {
    const char *name;
    int type;
    void *value;
    int *range;
    unsigned flags;
};

struct wc_ifaces {
    struct wc_iface e[3];
};

struct wc_pad {
    int type;
    char *name;
    int f8;
    unsigned flags;
    int f10;
    char pad[0x470 - 0x14];
    void *filter;
    char pad2[0x488 - 0x474];
};

struct wc_priv {
    char pad[0x2c];
    pthread_mutex_t m2c;
    char pad2[0xa8 - 0x34];
    int fa8;
    struct wc_iface *ifaces;
};

struct wc_obj {
    int type;
    char *name;
    struct wc_pad *pad2;
    struct wc_pad *pad;
    struct wc_priv *priv;
    int f14;
    int f18;
};

extern int wav_parser_count __asm__("d_08224cc4");
extern struct wc_ifaces wav_iface_template __asm__("d_081dc3ac");

int wav_parser_destroy(struct wc_obj *o);

struct wc_obj *wav_parser_create(void)
{
    struct wc_obj *o;
    struct wc_iface *e;
    char buf[20];
    int n;

    o = calloc(1, 0x1c);
    if (o != NULL) {
        n = wav_parser_count++;
        sprintf(buf, "WAVParser%d", n);
        if ((o->name = strdup(buf)) != NULL) {
            o->type = 2;
            if ((o->priv = calloc(1, 0xb0)) != NULL) {
                if ((o->priv->ifaces = malloc(0x3c)) != NULL) {
                    *(struct wc_ifaces *)o->priv->ifaces = wav_iface_template;
                    for (e = o->priv->ifaces; e->name != NULL; e++)
                        e->value = (char *)o->priv + (int)e->value;
                    if ((o->pad = calloc(1, 0x488)) != NULL) {
                        if ((o->pad->name = strdup("RawAudioOut")) != NULL) {
                            o->pad->type = 4;
                            o->pad->filter = o;
                            o->pad->f8 = 2;
                            o->pad->f10 = 4;
                            if ((o->pad2 = calloc(1, 0x488)) != NULL) {
                                if ((o->pad2->name = strdup("RawDataIn")) != NULL) {
                                    o->pad2->type = 4;
                                    o->pad2->filter = o;
                                    o->pad2->flags |= 0x10;
                                    o->pad2->f8 = 1;
                                    o->pad2->f10 = 0;
                                    pthread_mutex_init(&o->priv->m2c, 0);
                                    o->priv->fa8 = 200;
                                    return o;
                                }
                            }
                        }
                    }
                }
            }
        }
        wav_parser_destroy(o);
    }
    return NULL;
}
