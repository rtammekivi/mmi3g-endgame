struct obex_reg {
    unsigned char f0;
    unsigned char state;
    char pad2[2];
    unsigned char f4[8];
    void *f0c;
    unsigned short f10;
    unsigned char f12;
    char pad13[0x1d - 0x13];
    unsigned char f1d;
    char pad1e[0x88 - 0x1e];
    const void *f88;
    void *f8c;
    void *f90;
    unsigned char f94;
    char pad95[3];
    struct obex *f98;
    int f9c;
    int fa0;
    void *fa4;
    int fa8;
    int fac;
    unsigned short fb0;
    unsigned char fb2;
};

struct obex_creg {
    struct obex_reg r;
    int fb4;
    int fb8;
    int fbc;
    void *fc0;
    int fc4;
    int fc8;
    int fcc;
    int fd0;
    unsigned char fd4;
    char padd5[3];
    int fd8;
    unsigned short fdc;
    char padde[2];
    void *fe0;
    char pade4[0x13c - 0xe4];
    unsigned char chan[2];
    unsigned char cur;
    unsigned char nch;
};

struct obex_sreg {
    struct obex_reg r;
    unsigned char fb4;
    unsigned char fb5[19];
};

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int obex_sinkRegister(void *sink) __asm__("FUN_081efeb8");
int obex_sinkUnregister(void *sink) __asm__("FUN_081efef0");
int obex_regReady(void) __asm__("FUN_081f129c");
int obex_regPublish(void *p) __asm__("FUN_081f04d4");
extern const char obex_regDesc[] __asm__("d_08386cf0");
