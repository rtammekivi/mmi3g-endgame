/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct fi_lock {
    int d[2];
    fi_lock(void *m);
    ~fi_lock();
};
__asm__(".set _ZN7fi_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7fi_lockD1Ev, FUN_08165740");

struct fi_msg {
    int cmd;
    int x4;
    union {
        int surf;
        char surfc;
    };
    int x12;
    long long t;
    int pad24[3];
    long long time __attribute__((packed));
};

struct fi_queue {
    int put(const fi_msg *m, int timeout) __asm__("FUN_080a1e60");
};

struct fi_clock;
struct fi_clock_vt {
    void *pad[6];
    long long (*time)(fi_clock *c);
};
struct fi_clock {
    fi_clock_vt *vt;
};

struct fi_osd {
    int x0[6];
    unsigned int w;
    unsigned int h;
    unsigned char *buf;
};

struct fi_std {
    int x0;
};

struct fi_nedl {
    char pad0[0x1fc];
    fi_osd o;
    char pad220[0x22c - 0x220];
    int surf;
    char pad230[0x494 - 0x230];
    fi_std *std;
    char pad498[0x4bc - 0x498];
    fi_queue queue;
    char pad4bc[0x4f8 - 0x4bd];
    int full;
    char pad4fc[0x508 - 0x4fc];
    char mutex[0x514 - 0x508];
    void *obj;
    void *(*get_data)(void *obj, long long t);
    void (*done)(void *obj);
    char pad520[0x528 - 0x520];
    int running;
    fi_clock *clock;
    int x530;
};

int nedl_frame_in(fi_nedl *self, fi_msg *m) __asm__("FUN_0809c4e0");

int nedl_frame_in(fi_nedl *self, fi_msg *m)
{
    fi_lock l(self->mutex);
    if (__builtin_expect(self->running && self->std->x0 == 1, 1)) {
        if (self->clock)
            m->time = self->clock->vt->time(self->clock);
        if (__builtin_expect(self->queue.put(m, 0), 0))
            return 1;
        self->full = 1;
    } else {
        void *data = 0;
        if (self->obj && self->get_data)
            data = self->get_data(self->obj, m->t);
        if (data) {
            self->x530 = 1;
            self->surf = m->surf;
            memcpy(self->o.buf, data, self->o.w * self->o.h);
            if (self->done)
                self->done(self->obj);
        }
    }
    return 0;
}
