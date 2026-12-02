#include "pss.h"

struct oppclient_qmsg {
    void *data;
    int len;
};

struct oppclient_module {
    void *owner;
    void *config;
    void **dispatcher;
    struct oppclient *instances;
    int count;
    int qsize;
    void *codec;
};

struct oppclient {
    struct oppclient_module *module;
    int id;
    int state;
    int f12;
    void *io;
    void *buf;
    struct gcf_header *pending[4];
    void *queue;
    void *data;
    int f48;
    const char *rcodec;
    const char *wcodec;
    int f60;
};

struct oppclient_msg {
    int type;
    const char *name;
    const char *ftype;
    int length;
    int pad[5];
};

int MsgQueue_GetStatus(void *queue, int *status) __asm__("FUN_08048428");
int MsgQueue_ReceiveMsg(void *queue, struct oppclient_qmsg **msg) __asm__("FUN_08047adc");
int MsgQueue_Reset(void *queue) __asm__("FUN_08046cc0");

int oppclient_CheckInstance(struct oppclient_module *m, void *req) __asm__("FUN_081c646c");
int oppclient_checkGcfHeaderContent(struct oppclient_module *m, struct gcf_header *msg, int type) __asm__("FUN_081c6484");
int oppclient_getGcfParamHandle(struct oppclient_module *m, int *req, int *out) __asm__("FUN_081c64a8");
void oppclient_clearMsgQueue(struct oppclient *self) __asm__("FUN_081c651c");
void oppclient_resetInstance(struct oppclient *self) __asm__("FUN_081c658c");
int oppclient_getTransaction(struct oppclient_module *m, struct gcf_header *msg, int *transaction) __asm__("FUN_081c6604");
int oppclient_findPendingCall(struct oppclient_module *m, struct gcf_header *msg, int slot, struct oppclient **out) __asm__("FUN_081c661c");
int oppclient_io_disconnect(struct oppclient *self) __asm__("FUN_081c66b4");
int oppclient_sendGCFResp(struct oppclient_module *m, void *resp, const char *ident, const char *value) __asm__("FUN_081c6a2c");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
struct oppclient_codec {
    const char *codec;
    int pad[2];
};

struct oppclient_callback {
    int msg, a, b, c;
};

struct oppclient_abort_callback {
    int msg, a;
};

int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, int msg, int a, void *ctx) __asm__("FUN_08048e54");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int oppclient_terminateCall(struct oppclient *inst, unsigned slot, const char *ident, const char *value) __asm__("FUN_081c73e4");
struct oppclient_event {
    int type;
    int reason;
};

int OPPCLIENT_callback(struct oppclient_event *ev, struct oppclient *inst) __asm__("FUN_081c7498");
