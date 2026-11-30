#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>

struct wp_pad {
    int type;
    char *name;
};

struct wp_priv {
    char pad[0x2c];
    pthread_mutex_t m2c;
    char pad2[0x94 - 0x34];
    void *gsm;
    char pad3[0xac - 0x98];
    void *ifaces;
};

struct wp_obj {
    int type;
    char *name;
    struct wp_pad *pad2;
    struct wp_pad *pad;
    struct wp_priv *priv;
};

struct wp_vt {
    int pad[2];
    int64_t (*peek)(void *, void *, int64_t);
};

struct wp_src {
    int pad;
    struct wp_vt *vt;
    void *ctrl;
    void *cookie;
};

struct wav_fmt {
    char id[4];
    int size;
    unsigned short format;
    short channels;
    int rate;
    int bps;
    short align;
    short bits;
};

struct wav_probe {
    char buf[0x400];
    struct wav_fmt fmt;
};

void gsm_destroy(void *g);

int wav_parser_destroy(struct wp_obj *o)
{
    if (o == NULL)
        return 22;
    if (o->priv != NULL) {
        if (o->priv->ifaces != NULL)
            free(o->priv->ifaces);
        if (o->priv->gsm != NULL)
            gsm_destroy(o->priv->gsm);
        pthread_mutex_destroy(&o->priv->m2c);
        free(o->priv);
    }
    if (o->pad != NULL) {
        if (o->pad->name != NULL)
            free(o->pad->name);
        free(o->pad);
    }
    if (o->pad2 != NULL) {
        if (o->pad2->name != NULL)
            free(o->pad2->name);
        free(o->pad2);
    }
    if (o->name != NULL)
        free(o->name);
    free(o);
    return 0;
}

char *wav_find_chunk(char *buf, unsigned int len, const char *id, int need)
{
    char hdr[8];
    char *p;

    if (len > 7) {
        p = buf;
        memcpy(hdr, p, 8);
        while (memcmp(hdr, id, 4) != 0) {
            unsigned int n = *(unsigned int *)(hdr + 4);
            if (n & 1)
                n++;
            p += n;
            p += 8;
            if (p - buf >= (int)len)
                return 0;
            memcpy(hdr, p, 8);
        }
        if ((p - buf) + need < (int)len)
            return p;
    }
    return 0;
}

int wav_parser_probe(struct wp_src *src)
{
    struct wav_probe s;
    struct wav_fmt *fmt;
    int64_t n;
    char *p;
    int score;
    int f;

    n = src->vt->peek(src->cookie, s.buf, 0x400);
    if (n <= 11 || memcmp(s.buf, "RIFF", 4) != 0 || memcmp(s.buf + 8, "WAVE", 4) != 0
        || (p = wav_find_chunk(s.buf + 12, n - 12, "fmt ", 24)) == NULL)
        return 0;
    fmt = &s.fmt;
    memcpy(fmt, p, 24);
    f = (short)fmt->format;
    __asm__("" : "+r"(f));
    switch ((short)f) {
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
    case 0x11:
    case 0x31:
        score = 80;
        break;
    default:
        score = 0;
        break;
    }
    return score;
}
