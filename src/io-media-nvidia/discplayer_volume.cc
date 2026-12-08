/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct discplayer {
    int x0;
    int x4;
    unsigned flags;
    int xc;
    char mutex[8];
};

struct dp_volume {
    unsigned char level;
    char x1[3];
};

struct iom_graph {
    char pad[0x44];
    struct discplayer *cl;
    char pad1[0x68 - 0x48];
    int volume;
    char pad2[0x19c - 0x6c];
    struct dp_volume vol;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char msg_cl_mutex[] __asm__("s_0829eecc");

int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

int discplayer_set_volume(struct iom_graph *g, int x, volatile struct dp_volume *v) __asm__("FUN_08071da0");
int discplayer_get_volume(struct iom_graph *g, int x, struct dp_volume *v) __asm__("FUN_08071e20");

int discplayer_set_volume(struct iom_graph *g, int x, volatile struct dp_volume *v)
{
    int ret = 0;

    dp_mutex_lock(g->cl->mutex, msg_cl_mutex, src_file, 2418);
    if (g->vol.level != v->level)
        g->volume = v->level;
    dp_mutex_unlock(g->cl->mutex, msg_cl_mutex);
    return ret;
}

int discplayer_get_volume(struct iom_graph *g, int x, struct dp_volume *v)
{
    *v = g->vol;
    return 0;
}
