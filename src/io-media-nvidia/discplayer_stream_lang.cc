/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct lang6 {
    char b[6];
};

struct stream_lang {
    short id;
    unsigned char audio_code;
    char x3;
    struct lang6 audio;
    unsigned char sub_code;
    char x11;
    struct lang6 sub;
};

struct iom_graph {
    char pad[24];
    char gr_mutex[8];
};

struct dp_nav {
    char pad[78];
    struct stream_lang langs[8];
    char pad2[0xb0a8 - 78 - 8 * 18];
    struct iom_graph *graph;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char msg_gr_mutex[] __asm__("s_0829c9c0");

int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

void dp_set_stream_lang(struct dp_nav *n, unsigned i, short *id, unsigned char ac, struct lang6 *a, unsigned char sc, struct lang6 *s) __asm__("FUN_080654a8");

void dp_set_stream_lang(struct dp_nav *n, unsigned i, short *id, unsigned char ac, struct lang6 *a, unsigned char sc, struct lang6 *s)
{
    dp_mutex_lock(n->graph->gr_mutex, msg_gr_mutex, src_file, 643);
    (n->langs + i - 1)->id = *id;
    n->langs[i - 1].audio_code = ac;
    n->langs[i - 1].audio = *a;
    n->langs[i - 1].sub_code = sc;
    n->langs[i - 1].sub = *s;
    dp_mutex_unlock(n->graph->gr_mutex, msg_gr_mutex);
}
