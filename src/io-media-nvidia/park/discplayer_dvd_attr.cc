/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct lang6 {
    char b[6];
};

struct vob_attr {
    char audio[8];
    char sub[10];
};

struct title_attr {
    char x0[2];
    unsigned char n_audio;
    char x3;
    struct lang6 audio[40];
    unsigned char n_sub;
    char x245;
    struct lang6 sub[32];
};

struct dvd_info {
    int domain;
    unsigned title;
    char pad[24];
    struct vob_attr attrs[75];
    char pad2[8];
    struct title_attr titles[99];
};

struct iom_graph {
    char pad[24];
    char gr_mutex[8];
};

struct dp_nav {
    char pad[60];
    short x3c;
    unsigned char x3e;
    char x3f;
    struct lang6 audio_lang;
    unsigned char x46;
    char x47;
    struct lang6 sub_lang;
    char pad2[0xb0a8 - 78];
    struct iom_graph *graph;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char msg_gr_mutex[] __asm__("s_0829c9c0");

int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

char *dvd_audio_attr(struct dvd_info *d, unsigned i) __asm__("FUN_0806525c");
char *dvd_sub_attr(struct dvd_info *d, unsigned i) __asm__("FUN_08065324");
void dp_set_lang(struct dp_nav *n, short *a, unsigned char b, struct lang6 *c, unsigned char e, struct lang6 *f) __asm__("FUN_080653ea");

char *dvd_audio_attr(struct dvd_info *d, unsigned i)
{
    switch (d->domain) {
    case 3:
        return d->attrs[0].audio;
    case 4:
        if (d->title == 0)
            return 0;
        return d->attrs[d->title].audio;
    case 5:
        if (d->title == 0)
            return 0;
        if (i >= ((struct title_attr *)((char *)d + 0x56e))[d->title].n_audio)
            return 0;
        return d->titles[d->title].audio[i].b;
    }
    return 0;
}

char *dvd_sub_attr(struct dvd_info *d, unsigned i)
{
    switch (d->domain) {
    case 3:
        return d->attrs[0].sub;
    case 4:
        if (d->title == 0)
            return 0;
        return d->attrs[d->title].sub;
    case 5:
        if (d->title == 0)
            return 0;
        if (i >= ((struct title_attr *)((char *)d + 0x56e))[d->title].n_sub)
            return 0;
        return d->titles[d->title].sub[i].b;
    }
    return 0;
}

void dp_set_lang(struct dp_nav *n, short *a, unsigned char b, struct lang6 *c, unsigned char e, struct lang6 *f)
{
    dp_mutex_lock(n->graph->gr_mutex, msg_gr_mutex, src_file, 626);
    n->x3c = *a;
    n->x3e = b;
    n->audio_lang = *c;
    n->x46 = e;
    n->sub_lang = *f;
    dp_mutex_unlock(n->graph->gr_mutex, msg_gr_mutex);
}
