#include "pss.h"


struct audiopp;

struct audiopp_module {
    void *owner;
    void *config;
    void **dispatcher;
    struct audiopp *instances;
    int count;
    int f20;
    void *codec;
};

struct audiopp {
    struct audiopp_module *module;
    int id;
    int state;
    int f12;
    void *buf;
    struct gcf_header *pending[3];
    void *data;
    int f36;
    int f40;
};

int audiopp_sendGCFResp(struct audiopp_module *m, void *resp, const char *ident, const char *value) __asm__("FUN_081d4080");
void AudioPP_logic_Close(void) __asm__("FUN_081d4af0");
int audiopp_terminateCall(struct audiopp *inst, unsigned slot, const char *ident, const char *value) __asm__("FUN_081d425c");
int audiopp_checkParams(void *comp, void *message) __asm__("FUN_081d3de8");
int audiopp_checkGcfHeaderContent(void *comp, struct gcf_header *message, int type) __asm__("FUN_081d3e00");
void audioppBusyCommon(struct audiopp_module *m, void *req) __asm__("FUN_081d4290");
int audiopp_getParamId(const char *name) __asm__("FUN_081d4428");
int AudioPP_logic_SetParam(int id, const char *param) __asm__("FUN_081d4b8c");
int AudioPP_logic_GetParam(unsigned id) __asm__("FUN_081d4c38");
int AudioPP_logic_SetMode(int mode) __asm__("FUN_081d4b0c");

struct audiopp_logic {
    int f0;
    void (*callback)(int event, void *ctx, const char *param);
    int state;
    int f12;
    int opened;
    int f20;
    void *ctx;
    int busy;
    struct audiopp_param *param;
    unsigned value;
};

struct audiopp_param {
    int id;
    int bytes;
    int offsets[3];
    int (*request)(void *handle);
    int (*write)(void *handle, unsigned char *data, int len);
};

struct cvc_event {
    int type;
    unsigned char *data;
    unsigned short len;
};

extern struct audiopp_logic audiopp_logic __asm__("d_083b6630");
extern void *cvc_handle __asm__("d_083b8654");
extern struct audiopp_param audiopp_params[] __asm__("s_083858d8");

int cvc_setMode(void *handle, int mode) __asm__("FUN_082008e0");
int StarRec_PAL_sscanf(const char *s, const char *fmt, ...) __asm__("FUN_0804920c");
int cvc_close(void **handle) __asm__("FUN_08200da8");
struct audiopp_param *audiopp_findParam(int id) __asm__("FUN_081d4b64");

struct audiopp_sink {
    int f0;
    int f4;
    void (*callback)(const unsigned char *ev);
};

extern struct audiopp_sink audiopp_sink __asm__("d_083b8658");

int cvc_open(void **handle, void (*callback)(void *handle, struct cvc_event *ev), void *ctx) __asm__("FUN_08200cd4");
int audio_sink_register(struct audiopp_sink *sink) __asm__("FUN_081efeb8");
int audio_sink_enable(struct audiopp_sink *sink, int mask) __asm__("FUN_081eff24");
void audiopp_cvc_callback(void *handle, struct cvc_event *ev) __asm__("FUN_081d4d58");
void audiopp_sink_callback(const unsigned char *ev) __asm__("FUN_081d4c9c");
int cvc_connect(void *handle, int sco, int a, int b, int c, int d, int mode, int e) __asm__("FUN_0820079c");
int cvc_disconnect(void *handle) __asm__("FUN_08200818");
void audiopp_logic_notify(int event, void *handle, void *ctx, const char *param) __asm__("FUN_081d4d2c");
int cvc_command(void *handle, int cmd) __asm__("FUN_08200874");
int AudioPP_logic_Open(void (*callback)(int event, void *ctx, const char *param), void *ctx) __asm__("FUN_081d4acc");
void AudioPP_callback(int event, struct audiopp *inst, const char *param) __asm__("FUN_081d4334");

struct audiopp_callback {
    int msg, a, b, c;
};
