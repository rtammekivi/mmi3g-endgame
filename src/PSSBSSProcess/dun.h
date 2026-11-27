#include "pss.h"

struct dun_channel {
    int answer;
    int pad[7];
    int conn;
    int port;
    char *wbuf;
    char *wptr;
    int wlen;
};

struct dun {
    void **owner;
    int id;
    int state;
    int gateway;
    void *codec;
    void *io;
    char *name;
    void *slots[7];
    const char *wcodec;
    const char *rcodec;
    struct dun_channel ch;
};

struct dun_codec {
    void *owner;
    int pad[3];
    void *codec;
};




void dun_SendError(void *owner, const char *msg) __asm__("FUN_081d0b18");
int dun_io_callback(int *event, struct dun *self) __asm__("FUN_081d1a60");
void dun_ReadEvent(struct dun *self) __asm__("FUN_081d0f4c");
void dun_WriteEvent(struct dun *self) __asm__("FUN_081d0e88");
int dun_sendGCFResp(void **owner, void *resp, const char *ident, const char *value) __asm__("FUN_081d0c3c");
int dun_Reply(struct dun *self, int slot, const char *ident, const char *value) __asm__("FUN_081d0cc0");
int dun_AppendData(struct dun *self, int slot, const char *ident, const char *value) __asm__("FUN_081d0b2c");

struct dun_port {
    const char *codec;
    int pad[2];
};

extern struct dun_port dun_ports[] __asm__("d_083b64d0");
char *dun_Encode(struct dun_codec *self, const char *codec, const char *in, int n) __asm__("FUN_081d0d34");
int dun_Decode(struct dun_codec *self, const char *codec, const char *in, char **out) __asm__("FUN_081d0dcc");

struct dun_module {
    void *owner;
    void *config;
    void **dispatcher;
    unsigned count;
    void *codec;
    struct dun *instances;
};

void dun_FreeInstanceData(struct dun *self) __asm__("FUN_081d1060");
int StarRec_PAL_TimerDeInit(void *timer) __asm__("FUN_08046dbc");
int StarRec_PAL_TimerInit(void *timer, int ms) __asm__("FUN_08046c88");
void dun_Reset(struct dun *self) __asm__("FUN_081d0c14");
struct dun_callback {
    int msg;
    int a;
    int b;
    int c;
};
int dun_registerCallbacks(struct dun_module *self, struct dun_callback *cb) __asm__("FUN_081d1228");

struct dun_msg {
    int type;
    int pad;
    char *data;
};

void dun_Disconnect(struct dun *self) __asm__("FUN_081d1580");

struct dun_request {
    int pad[3];
    const char **sender;
};

int dun_SetName(struct dun *self, const char *name) __asm__("FUN_081d0b74");
int dun_SetSlot(struct dun *self, void *resp, int slot) __asm__("FUN_081d0bcc");
struct dun *dun_GetInstance(unsigned flags, struct dun_module *m, int *req) __asm__("FUN_081d1b5c");
struct dun *dun_Connect(struct dun_module *self, int type, char *data) __asm__("FUN_081d1770");

extern int dun_timer __asm__("d_083b8650");

void *dun_Open(const char *path, void *ctx) __asm__("FUN_081d0bec");
int dun_ConnectFailed(void *timer, struct dun *self) __asm__("FUN_081d1700");
