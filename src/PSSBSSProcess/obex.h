struct obex;

struct obex_lowerops {
    int (*close)(void *ctx);
    int (*f4)(void *ctx);
    int (*f8)(void *ctx, unsigned char *p, int n);
    int (*ctl)(void *ctx, void *arg);
};

struct obex_lower {
    struct obex_lowerops *ops;
    void *ctx;
    unsigned char *state;
    unsigned char mode;
};

struct obex_ch {
    unsigned char f0;
    char pad1[3];
    int f4;
    unsigned short f8;
    unsigned short fa;
    unsigned short fc;
    unsigned short fe;
    unsigned short f10;
    unsigned short f12;
    unsigned short f14;
    char pad16[2];
    struct obex_lower *lower;
    void (*cb)(struct obex *o, int ev);
    unsigned char f20;
    unsigned char f21;
    unsigned char f22;
    unsigned char f23;
    unsigned char f24;
    unsigned char f25;
    unsigned char f26;
    unsigned char f27;
    unsigned char flags;
    unsigned char f29;
    int f2c;
};

struct obex_ops {
    int (*f0)(int x, unsigned char *p, unsigned short n);
    int (*f4)(int x, unsigned char *p, unsigned short n);
    int (*f8)(int x);
    int (*f12)(int x, unsigned char *p, unsigned short *len, int *more);
};

struct obex_req {
    int f0;
    char f4;
    char pad5[3];
    int f8;
};

struct obex {
    char pad0[8];
    struct obex_ops *f8;
    int f0c;
    unsigned char *buf;
    unsigned short f14;
    unsigned char f16;
    unsigned char f17;
    unsigned char tid;
    unsigned char tlen;
    unsigned char tstate;
    unsigned char tbuf[0x11a - 0x1b];
    unsigned char tgot;
    char pad11b;
    const unsigned char *tcur;
    unsigned short tleft;
    char pad122[2];
    unsigned short f124;
    char pad126[2];
    struct obex_ch ch;
    unsigned char f158[0xc8];
    int f220;
    int f224;
    unsigned short f228;
    unsigned short f22a;
    unsigned char f22c;
    char pad22d[3];
    void (*f230)(unsigned char *status);
    unsigned char f234;
    unsigned char f235;
    unsigned char f236;
    char pad237;
    int f238;
    int f23c;
    unsigned char f240;
    unsigned char f241;
    unsigned char f242;
    unsigned char f243[0x51];
    int f294;
    int f298;
    int f29c;
    unsigned short f2a0;
    unsigned short f2a2;
    unsigned char f2a4;
    char pad2a5[3];
    void (*f2a8)(unsigned char *status);
    unsigned char f2ac;
    unsigned char f2ad;
    unsigned char f2ae;
    unsigned char f2af;
    int f2b0;
};

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_valid(struct obex *o) __asm__("FUN_081e5f9c");
int obex_fits(struct obex *o, unsigned short n) __asm__("FUN_081e3dbc");
unsigned short obex_chLimit(struct obex_ch *c, unsigned char mode) __asm__("FUN_081e4ba4");
void obex_chReset(struct obex_ch *c) __asm__("FUN_081e4248");
int obex_run(struct obex *o) __asm__("FUN_081e465c");
