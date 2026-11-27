/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
struct mm_producer {
    int type;
    int pad[5];
    void *graph;
};

struct mmf_play {
    void *mm;
    void *x4;
    int state;
    int pad[2];
    void (*cb)(void *arg, void *x4, unsigned err);
    void *cb_arg;
    int mode;
    char mutex[1];
};

extern const char str_mmf[] __asm__("s_082a18d0");
extern const char msg_bad_size[] __asm__("s_082a1be4");
extern const char msg_bad_producer[] __asm__("s_082a1c14");
extern const char msg_not_playing[] __asm__("s_082a1c44");
extern const char msg_no_lock[] __asm__("s_082a1c74");

void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);

void mmf_error_event(struct mm_producer *prod, int x, const unsigned *ev, unsigned size, void *arg) __asm__("FUN_08082dc0");

void mmf_error_event(struct mm_producer *prod, int x, const unsigned *ev, unsigned size, void *arg)
{
    struct mmf_play *p;
    void *graph;
    unsigned err;

    if (size != 4) {
        io_log(str_mmf, 3, msg_bad_size, size, 4);
        return;
    }
    p = arg;
    if (prod->type == 2)
        graph = prod->graph;
    else if (prod->type == 1)
        graph = prod;
    else {
        io_log(str_mmf, 3, msg_bad_producer);
        return;
    }
    err = *ev;
    if (pthread_mutex_lock(p->mutex) == 0) {
        if (graph != p->mm)
            io_log(str_mmf, 3, msg_not_playing);
        else {
            switch (p->state) {
            case 1:
                if (err & 4)
                    p->mode = 4;
                else if (err & 8)
                    p->mode = 3;
                break;
            case 2:
                if (err & 1)
                    p->mode = 4;
                else if (err & 2)
                    p->mode = 3;
                break;
            case 3:
                if (err & 4)
                    p->mode = 4;
                else if (err & 2)
                    p->mode = 3;
                break;
            }
            if (p->cb)
                p->cb(p->cb_arg, p->x4, err);
        }
        pthread_mutex_unlock(p->mutex);
    } else
        io_log(str_mmf, 3, msg_no_lock);
}
