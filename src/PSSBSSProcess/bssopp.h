#include "pss.h"

struct bssopp {
    void *owner;
    void *config;
    void **dispatcher;
    unsigned count;
    int qsize;
    void *codec;
    struct bssopp_inst *instances;
};

struct bssopp_inst {
    struct bssopp *module;
    int id;
    int state;
    int pad1;
    void *io;
    char *dest;
    void *calls[5];
    int pending;
    void *queue;
    int codec;
    int order;
    int pullState;
    int rxRet;
    int pushing;
};

struct bssopp_pull {
    char *name;
    int len;
    int type;
};

int opp_CheckInstance(struct bssopp *self, void *req) __asm__("FUN_081c5330");
int opp_sendGCFResp(void **owner, void *resp, const char *ident, const char *value) __asm__("FUN_081c549c");
int opp_checkGcfHeaderContent(int *req, struct bssopp *self, int **handle) __asm__("FUN_081c5520");
struct bssopp_event;
int OPP_callback(struct bssopp_event *ev, void *ctx) __asm__("FUN_081c60e4");

struct bssopp_io_config {
    int (*callback)(struct bssopp_event *ev, void *ctx);
    void *ctx;
};

struct bssopp_msg {
    int type;
    const char *addr;
};
