/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: memset=0x08045954 pthread_create=0x08045090 */
struct graph_err {
    int code;
    int a;
    int b;
    int c;
};

struct iom_graph {
    int x0;
    int x4;
    unsigned long long track;
    void *owner;
    void *err_handle;
    char gr_mutex[8];
    char event_mutex[8];
    char stop_mutex[8];
    int x30;
    int x34;
    int play_thread;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");

extern "C" {
void *memset(void *d, int c, unsigned n);
int pthread_create(int *t, void *attr, void *(*fn)(void *), void *arg);
}
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
void *dp_async_play(void *arg) __asm__("FUN_080660e4");
int dp_shutdown(struct iom_graph *g, int x) __asm__("FUN_0806d8f8");

int discplayer_play(struct iom_graph *g) __asm__("FUN_0806d81c");
int discplayer_stop(struct iom_graph *g) __asm__("FUN_0806d89c");

int discplayer_play(struct iom_graph *g)
{
    int r;
    struct graph_err err;

    r = 0;
    memset(&err, 0, 16);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 1771);
    r = pthread_create(&g->play_thread, 0, dp_async_play, g);
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return r;
}

int discplayer_stop(struct iom_graph *g)
{
    int r;

    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 1803);
    r = dp_shutdown(g, 1);
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return r;
}
