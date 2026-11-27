/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct graph_err {
    int code;
    int a;
    unsigned long long b;
};

struct dp_transition {
    unsigned long long a;
    unsigned long long b;
};

struct discplayer {
    int x0;
    int x4;
    unsigned flags;
};

struct iom_graph {
    int x0;
    int x4;
    unsigned long long track;
    void *owner;
    void *err_handle;
    char pad[0x44 - 0x18];
    struct discplayer *cl;
    char pad1[0x238 - 0x48];
    struct dp_transition transition;
};

extern const char msg_get_resources[] __asm__("s_0829f6b4");
extern const char msg_set_resources[] __asm__("s_0829f6d4");
extern const char msg_set_transition[] __asm__("s_0829f6f0");
extern const char msg_get_transition[] __asm__("s_0829f728");

void graph_error(void *h, struct graph_err *e, const char *msg, ...) __asm__("FUN_0807c5e0");

int discplayer_get_resources(struct iom_graph *g, int a, int b, int c) __asm__("FUN_080748b4");
int discplayer_set_resources(struct iom_graph *g, int a, int b, int c) __asm__("FUN_08074908");
int discplayer_set_transition(struct iom_graph *g, struct dp_transition *t) __asm__("FUN_0807495c");
int discplayer_get_transition(struct iom_graph *g, struct dp_transition *t) __asm__("FUN_080749e4");

int discplayer_get_resources(struct iom_graph *g, int a, int b, int c)
{
    struct graph_err err;

    err.code = 0x10003;
    err.a = 0;
    err.b = 0;
    graph_error(g->err_handle, &err, msg_get_resources);
    return -1;
}

int discplayer_set_resources(struct iom_graph *g, int a, int b, int c)
{
    struct graph_err err;

    err.code = 0x10003;
    err.a = 0;
    err.b = 0;
    graph_error(g->err_handle, &err, msg_set_resources);
    return -1;
}

int discplayer_set_transition(struct iom_graph *g, struct dp_transition *t)
{
    struct graph_err err;

    if (g->cl->flags & 2) {
        g->transition = *t;
        return 0;
    }
    err.code = 0x10003;
    err.a = 0;
    err.b = 0;
    graph_error(g->err_handle, &err, msg_set_transition);
    return -1;
}

int discplayer_get_transition(struct iom_graph *g, struct dp_transition *t)
{
    struct graph_err err;

    if (g->cl->flags & 2) {
        *t = g->transition;
        return 0;
    }
    err.code = 0x10003;
    err.a = 0;
    err.b = 0;
    graph_error(g->err_handle, &err, msg_get_transition);
    return -1;
}
