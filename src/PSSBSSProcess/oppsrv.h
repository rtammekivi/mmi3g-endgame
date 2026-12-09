#ifndef OPPSRV_H
#define OPPSRV_H

struct oppsrv_ev {
    int code;
    void *a;
    unsigned int b;
};

struct oppsrv_oev;

struct oppsrv {
    void (*event)(struct oppsrv_oev *ev);
    char pad4[0x68 - 4];
    int (*cb)(struct oppsrv_ev *ev, void *ctx);
    void *ctx;
    int state;
    unsigned char name[0x14];
    struct oppsrv_ev ev;
    int f94;
    int active;
    unsigned int st;
};

struct oppsrv_ops {
    int (*connect)(void);
    int (*put)(struct oppsrv *p, void *data, unsigned short len);
    int (*get)(void);
};

extern void *oppsrv_ctx __asm__("d_083d30a4");
extern struct oppsrv_ops oppsrv_ops __asm__("d_083d30a8");

int oppsrv_connectCb(void) __asm__("FUN_0821018a");
int oppsrv_put(struct oppsrv *p, void *data, unsigned short len) __asm__("FUN_0821019c");
int oppsrv_getCb(void) __asm__("FUN_08210210");
struct oppsrv_oev;
void oppsrv_event(struct oppsrv_oev *ev) __asm__("FUN_08210220");
int obex_srvListen(struct oppsrv *p, struct oppsrv_ops *ops) __asm__("FUN_08225888");
int obex_srvAccept(struct oppsrv *p) __asm__("FUN_0822482c");
int obex_srvRespond(struct oppsrv *p, int code) __asm__("FUN_08223570");

int oppsrv_disconnect(struct oppsrv *p) __asm__("FUN_08210010");
int oppsrv_ack(struct oppsrv *p) __asm__("FUN_082100b4");
int oppsrv_notify(struct oppsrv *p) __asm__("FUN_08210150");

#endif
