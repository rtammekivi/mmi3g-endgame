/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct Lock {
    int d[2];
};
void lock_ctor(Lock *l, void *m) __asm__("FUN_08165640");
void lock_dtor(Lock *l) __asm__("FUN_08165740");

struct NvSpyRect {
    int x;
    int y;
    int w;
    int h;
};

struct NvSpyMode {
    int on;
    int paused;
    int value;
};

struct NvSpyInfo {
    int d[5];
};

struct CNvSpy {
    char x0[0x88];
    char mutex[8];
    NvSpyRect rect;
    NvSpyMode mode;
    NvSpyInfo info;
};

int nv_spy_set_rect(CNvSpy *s, NvSpyRect r) __asm__("FUN_08169cc0");
int nv_spy_set_rect(CNvSpy *s, NvSpyRect r)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    s->rect = r;
    lock_dtor(&l);
    return 0;
}

int nv_spy_reset_rect(CNvSpy *s) __asm__("FUN_08169d20");
int nv_spy_reset_rect(CNvSpy *s)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    s->rect.x = -1;
    s->rect.y = -1;
    s->rect.w = -1;
    s->rect.h = 0;
    lock_dtor(&l);
    return 0;
}

int nv_spy_get_rect(CNvSpy *s, NvSpyRect *r) __asm__("FUN_08169d60");
int nv_spy_get_rect(CNvSpy *s, NvSpyRect *r)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    *r = s->rect;
    lock_dtor(&l);
    return 0;
}

int nv_spy_start(CNvSpy *s, int v) __asm__("FUN_08169dc0");
int nv_spy_start(CNvSpy *s, int v)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    s->mode.on = 1;
    s->mode.value = v;
    lock_dtor(&l);
    return 0;
}

int nv_spy_stop(CNvSpy *s) __asm__("FUN_08169e00");
int nv_spy_stop(CNvSpy *s)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    s->mode.value = -1;
    s->mode.on = 0;
    s->mode.paused = 0;
    lock_dtor(&l);
    return 0;
}

int nv_spy_pause(CNvSpy *s) __asm__("FUN_08169e40");
int nv_spy_pause(CNvSpy *s)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    s->mode.paused = 1;
    lock_dtor(&l);
    return 0;
}

int nv_spy_resume(CNvSpy *s) __asm__("FUN_08169e80");
int nv_spy_resume(CNvSpy *s)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    s->mode.paused = 0;
    lock_dtor(&l);
    return 0;
}

int nv_spy_get_mode(CNvSpy *s, NvSpyMode *m) __asm__("FUN_08169ec0");
int nv_spy_get_mode(CNvSpy *s, NvSpyMode *m)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    *m = s->mode;
    lock_dtor(&l);
    return 0;
}

int nv_spy_set_value(CNvSpy *s, int v) __asm__("FUN_08169f20");
int nv_spy_set_value(CNvSpy *s, int v)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    s->mode.value = v;
    lock_dtor(&l);
    return 0;
}

int nv_spy_set_info(CNvSpy *s, const NvSpyInfo *i) __asm__("FUN_08169f60");
int nv_spy_set_info(CNvSpy *s, const NvSpyInfo *i)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    s->info = *i;
    lock_dtor(&l);
    return 0;
}

int nv_spy_get_info(CNvSpy *s, NvSpyInfo *i) __asm__("FUN_08169fc0");
int nv_spy_get_info(CNvSpy *s, NvSpyInfo *i)
{
    Lock l;
    lock_ctor(&l, s->mutex);
    *i = s->info;
    lock_dtor(&l);
    return 0;
}
