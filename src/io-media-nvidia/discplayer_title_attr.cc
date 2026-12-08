/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct lang6 {
    char b[6];
};

struct attr24 {
    char b[24];
};

struct title_attr {
    short id;
    unsigned char n_audio;
    char x3;
    struct lang6 audio[8];
    struct attr24 audio_ext[8];
    unsigned char n_sub;
    char x245;
    struct lang6 sub[32];
};

struct iom_graph {
    char pad[24];
    char gr_mutex[8];
};

struct dp_nav {
    char pad[0x744];
    struct title_attr titles[99];
    char pad2[0xb0a8 - 0x744 - 99 * 438];
    struct iom_graph *graph;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char msg_gr_mutex[] __asm__("s_0829c9c0");

int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

void dp_set_title_attr(struct dp_nav *n, unsigned t, short *id, unsigned char na, struct lang6 *audio, struct attr24 *ext, unsigned char ns, struct lang6 *sub) __asm__("FUN_080655a0");

void dp_set_title_attr(struct dp_nav *n, unsigned t, short *id, unsigned char na, struct lang6 *audio, struct attr24 *ext, unsigned char ns, struct lang6 *sub)
{
    unsigned i;

    dp_mutex_lock(n->graph->gr_mutex, msg_gr_mutex, src_file, 661);
    (n->titles + t - 1)->id = *id;
    n->titles[t - 1].n_audio = na;
    for (i = 0; i < 8; i++)
        n->titles[t - 1].audio[i] = audio[i];
    for (i = 0; i < 8; i++)
        n->titles[t - 1].audio_ext[i] = ext[i];
    n->titles[t - 1].n_sub = ns;
    for (i = 0; i < 32; i++)
        n->titles[t - 1].sub[i] = sub[i];
    dp_mutex_unlock(n->graph->gr_mutex, msg_gr_mutex);
}
