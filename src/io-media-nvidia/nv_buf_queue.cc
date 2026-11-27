/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
struct NvBqInfo {
    int a;
    int b;
    int c;
    int d;
};

struct NvBufQueue {
    void *vt;
    int x4;
    void *vt2;
    int owner;
    NvBqInfo info;
    char queue[84];
    char sync[4];
};

int nv_bq_init(void *q, int size) __asm__("FUN_08106b80");
void nv_bq_destroy(void *q) __asm__("FUN_08106ba0");
int nv_bq_get(void *q, void *out) __asm__("FUN_08106bc0");
void nv_sync_wait(void *s, int timeout) __asm__("FUN_08165a00");
int nv_sync_post(void *s) __asm__("FUN_08165a80");
int nv_bq_post_thunk_target(NvBufQueue *b) __asm__("FUN_080e3260");

int nv_bq_open(NvBufQueue *b, int owner) __asm__("FUN_080e30e0");
int nv_bq_open(NvBufQueue *b, int owner)
{
    b->owner = owner;
    int r = nv_bq_init(b->queue, 0x1000);
    if (r < 0)
        return r;
    return 0;
}

int nv_bq_close(NvBufQueue *b) __asm__("FUN_080e3100");
int nv_bq_close(NvBufQueue *b)
{
    nv_bq_destroy(b->queue);
    b->owner = 0;
    return 0;
}

int nv_bq_start(NvBufQueue *b) __asm__("FUN_080e3120");
int nv_bq_start(NvBufQueue *b)
{
    return 0;
}

int nv_bq_stop(NvBufQueue *b) __asm__("FUN_080e3140");
int nv_bq_stop(NvBufQueue *b)
{
    return 0;
}

int nv_bq_set_info(NvBufQueue *b, const NvBqInfo *i) __asm__("FUN_080e3160");
int nv_bq_set_info(NvBufQueue *b, const NvBqInfo *i)
{
    b->info = *i;
    return 0;
}

int nv_bq_wait_get(NvBufQueue *b, void *out) __asm__("FUN_080e3180");
int nv_bq_wait_get(NvBufQueue *b, void *out)
{
    int r = nv_bq_get(b->queue, out);
    if (r == (int)0x80000012) {
        do {
            nv_sync_wait(b->sync, -1);
            r = nv_bq_get(b->queue, out);
        } while (r == (int)0x80000012);
    }
    return r;
}

NvBufQueue *nv_bq_self(NvBufQueue *b) __asm__("FUN_080e3200");
NvBufQueue *nv_bq_self(NvBufQueue *b)
{
    return b;
}

NvBqInfo *nv_bq_info(NvBufQueue *b) __asm__("FUN_080e3220");
NvBqInfo *nv_bq_info(NvBufQueue *b)
{
    return &b->info;
}

int nv_bq_owner(NvBufQueue *b) __asm__("FUN_080e3240");
int nv_bq_owner(NvBufQueue *b)
{
    return b->owner;
}

int nv_bq_post(NvBufQueue *b) __asm__("FUN_080e3260");
int nv_bq_post(NvBufQueue *b)
{
    return nv_sync_post(b->sync);
}

int nv_bq_post_thunk(char *p) __asm__("FUN_080e3280");
int nv_bq_post_thunk(char *p)
{
    return nv_bq_post_thunk_target((NvBufQueue *)(p - 8));
}
