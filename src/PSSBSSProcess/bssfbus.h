#include "pss.h"

struct bssfbus_inst {
    struct bssfbus *module;
    int id;
    int used;
    int connected;
    void *io;
    char *dest;
    void *calls[8];
    int reading;
    void *queue;
    int codec;
    void *rxbuf;
    int more;
    int f76;
    int transport;
};

struct bssfbus_msg {
    int type;
    int len;
    const char *addr;
};

struct bssfbus_qmsg {
    void *data;
    int len;
};

int MsgQueue_ReceiveMsg(void *queue, struct bssfbus_qmsg **msg) __asm__("FUN_08047adc");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");

struct fbus_codec {
    const char *name;
    int pad[2];
};

extern struct fbus_codec fbus_codecs[] __asm__("d_083b61bc");

struct bssfbus {
    void *owner;
    void *config;
    void **dispatcher;
    unsigned count;
    int qsize;
    void *codec;
    struct bssfbus_inst *instances;
};

void fbus_SendError(struct bssfbus *self, const char *msg) __asm__("FUN_081c9070");
int fbus_CheckInstance(struct bssfbus *self, void *req) __asm__("FUN_081c92a0");
int fbus_getTransport(const char *s, int *out) __asm__("FUN_081c92b8");
int fbus_checkGcfHeaderContent(int *req, struct bssfbus *self, int **handle) __asm__("FUN_081c9324");
int fbus_sendGCFResp(struct bssfbus *self, void *resp, const char *ident, const char *value) __asm__("FUN_081c9394");
int MsgQueue_GetStatus(void *queue, int *status) __asm__("FUN_08048428");
int MsgQueue_SendMsg(void *queue, void *msg, int flags) __asm__("FUN_08048c94");
void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");
int fbus_handleConnected(struct bssfbus_inst *c, int **ev) __asm__("FUN_081ca104");
int fbus_handleDisconnected(struct bssfbus_inst *c, int **ev) __asm__("FUN_081ca194");
int fbus_handleAppTx(struct bssfbus_inst *inst) __asm__("FUN_081c95bc");
int fbus_getCodec(const char *name) __asm__("FUN_081ca484");
int fbus_handleBtRx(struct bssfbus_inst *inst, int **ev) __asm__("FUN_081c9814");
