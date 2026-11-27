#ifndef OBSRV_H
#define OBSRV_H
#include "dlist.h"

struct obsrv_ev {
    int code;
    void *a;
    unsigned int b;
};

struct obsrv {
    void (*event)(void *ev);
    unsigned char type;
    int f8;
    unsigned char f0c;
    unsigned char f0d;
    char pad0e[0x24 - 0x0e];
    struct obsrv_sec {
        struct dl dl;
        void (*cb)(void *ev);
        int fc;
        void *ctx;
        int f14;
    } sec;
    char pad3c[4];
    struct obsrv_hs {
        char f0[0x20];
        int cid;
        unsigned char f24;
        char f25[3];
    } hs;
    int state;
    int f6c;
    int busy;
    int (*cb)(struct obsrv_ev *ev, void *ctx);
    void *ctx;
    struct obsrv_ev ev;
    int f88;
    struct obsrv_conn {
        unsigned char op;
        char pad1[3];
        unsigned char addr[6];
        unsigned char type;
        unsigned char f1;
        unsigned short f2;
        int f10;
        const void *target;
        unsigned short tlen;
        unsigned char f1a;
    } conn;
    unsigned int st;
    unsigned int kind;
    char fb0[0x14];
    int fc4;
    char fc8[0x14];
    char fdc[0x10];
    char fec[0x11];
    char ffd[0x15];
    char f112[0x16];
    char f128[0x100];
    char f228[0x14];
    struct obsrv_get {
        int f0;
        int f4;
        int f8;
        int more;
        char *buf;
        unsigned int left;
        unsigned int off;
    } get;
};

struct obsrv_sdpRec {
    struct dl dl;
    unsigned char nattr;
    void *attrs;
    int f10;
};

extern struct obsrv_sdpRec obsrv_sdpRec __asm__("d_083d3070");
extern char obsrv_sdpAttrs[] __asm__("d_083b7388");

int obsrv_notify(struct obsrv *p) __asm__("FUN_0820e9f2");
int obsrv_close(struct obsrv *p) __asm__("FUN_0820ea38");
int obsrv_resume(struct obsrv *p) __asm__("FUN_0820ea98");
char obex_srvClose(struct obsrv *p) __asm__("FUN_08223c38");
int obex_srvResume(struct obsrv *p) __asm__("FUN_0822477c");
void *obsrv_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
int sppch_sdpAdd(struct obsrv_sdpRec *r) __asm__("FUN_081fa20c");
int sppch_sdpRemove(struct obsrv_sdpRec *r) __asm__("FUN_081fa124");

struct obsrv_ops {
    int f0;
    int (*put)(struct obsrv *p, void *data, unsigned short len);
    int (*none)(void);
    int (*get)(struct obsrv *p, void *buf, unsigned short *len, int *more);
};

extern void *obsrv_ctx __asm__("d_083d306c");
extern struct obsrv_ops obsrv_ops __asm__("d_083d3094");

int obsrv_put(struct obsrv *p, void *data, unsigned short len) __asm__("FUN_0820eae0");
int obsrv_none(void) __asm__("FUN_0820eb50");
int obsrv_get(struct obsrv *p, void *buf, unsigned short *len, int *more) __asm__("FUN_0820eb60");
int obsrv_sdpRegister(void) __asm__("FUN_0820ebd4");
int obsrv_sdpUnregister(void) __asm__("FUN_0820ec08");

void *obsrv_wideName(const char *s) __asm__("FUN_0820ec28");
int obsrv_abort(struct obsrv *p) __asm__("FUN_0820ee34");
int obsrv_disconnect(struct obsrv *p) __asm__("FUN_0820ee6c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

#endif
