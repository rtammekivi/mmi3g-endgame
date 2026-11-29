/* asmtree-cflags: -O0 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define alloca(n) ((((n) + 3) & ~3) < __stackavail() ? __builtin_alloca(n) : 0)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(fmt, msg)                                                                    \
    do {                                                                                   \
        if (DBG->verbose > 0)                                                              \
            printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg); \
        else                                                                               \
            DBG->verbose = DBG->verbose;                                                   \
    } while (0)

struct a2dp {
    char pad0[8];
    void *owner;
    void *graph;
    void *filter;
    char pad1[0x44 - 0x14];
    int thread;
    char pad2[0xbc - 0x48];
    struct {
        char pad[0x14];
        const char *a;
        char pad1[0x10];
        const char *b;
    } run;
};

extern const char fmt_trace[] __asm__("s_0829819c");
extern const char msg_bluetooth_set_device[] __asm__("s_08298608");
extern const char msg_wms[] __asm__("s_0829862c");
extern const char msg_a2dp_graph_already_running[] __asm__("s_08298634");
extern const char str_a2dp_player[] __asm__("s_0829ba4c");
extern const char msg_a2dp_mmf_control_graph_create_failed[] __asm__("s_08298650");
extern const char str_wms_control[] __asm__("s_08298678");
extern const char msg_couldn_t_load_the_wms_control_filter[] __asm__("s_08298684");
extern const char msg_finalized[] __asm__("s_082986ac");
extern const char msg_wmspath_set_to_s[] __asm__("s_082986d4");
extern const char str_mm_wms_path[] __asm__("s_082a295c");
extern const char msg_attaching_input[] __asm__("s_0829871c");
extern const char msg_input_attached[] __asm__("s_08298750");
extern const char msg_input_attach_failed[] __asm__("s_08298774");
extern const char msg_couldn_t_create_bluetooth_status_thr[] __asm__("s_082987a8");

typedef unsigned int size_t;
void *memset(void *s, int c, size_t n);
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int strnicmp(const char *a, const char *b, size_t n);
char *strdup(const char *s);
size_t __stackavail(void);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
void free(void *p);
int *__get_errno_ptr(void) __attribute__((__const__));
int pthread_create(int *t, void *attr, void *(*fn)(void *), void *arg);
void *MmCreateGraph(const char *type);
void *MmFindFilter(void *graph, const char *name);
int MmFinalizeGraph(void *graph);
int MmDestroyGraph(void *graph);
int MmSetResourceValue(void *mm, const char *name, void *value);
void graph_set_error(void *c, int err, const char *msg) __asm__("FUN_08056080");
void iom_set_error(void *owner, int *err, const char *msg) __asm__("FUN_0807c5e0");
void *a2dp_status_thread(void *arg) __asm__("FUN_08050cf4");
int attach_input(void *c, const char *name, int a, int b) __asm__("FUN_0805d66c");
int wms_bt_rate(const char *url, int *mode) __asm__("FUN_0805e828");
void nvaudio_emit_status(void *c) __asm__("FUN_08050a24");

int a2dp_set_device(struct a2dp *c, const char *device) __asm__("FUN_08051294");

#include "a2dp_avrcp.h"

int strncmp(const char *a, const char *b, size_t n);
char *strncpy(char *d, const char *s, size_t n);
int open64(const char *path, int flags, ...);
int close(int fd);
int devctl(int fd, int cmd, void *data, int n, int *info);

static int avrcp_set_device(struct a2dp *c, const char *device)
{
    struct avrcp_graph *g = (struct avrcp_graph *)c;
    struct avrcp *v = AVRCP(c);
    char name[1024 + 8];
    int state = g->state;
    int fd;
    int i;

    if (v->open && g->state > 1) {
        if (strncmp(v->device, device, sizeof v->device) == 0)
            return 0;
        graph_set_error(c, 0x10, msg_a2dp_graph_already_running);
        return -1;
    }
    if (v->started || v->open || v->mdev)
        a2dp_avrcp_close(g);
    if (v->ctl) {
        close(v->ctl - 1);
        v->ctl = 0;
    }
    if (!v->mdev) {
        for (i = 0; i < 6; i++)
            v->meta.ptr[i] = v->meta.text[i];
        v->mdev = mdev_create(g->bt_mutex, g->cond, &v->limit);
    }
    if (!v->mdev || mdev_open(v->mdev, device, g->speed) != 0)
        goto access;
    if ((fd = open64(device, 0)) == -1)
        goto access;
    v->ctl = fd + 1;
    v->stream[0] = 0;
    if (devctl(fd, 0x40010e6e, v->stream, sizeof v->stream, 0) != 0)
        goto access;
    v->stream[sizeof v->stream - 1] = 0;
    g->state = 1;
    g->flags128 &= ~0x4000;
    strncpy(v->device, device, sizeof v->device - 1);
    v->device[sizeof v->device - 1] = 0;
    v->open = 1;
    if (pthread_create(&c->thread, 0, a2dp_avrcp_thread, c) != 0) {
        v->open = 0;
        a2dp_avrcp_close(g);
        graph_set_error(c, 0x80002, msg_couldn_t_create_bluetooth_status_thr);
        return -1;
    }
    v->started = 1;
    TRACE(fmt_trace, msg_attaching_input);
    name[0] = 0;
    if (strnicmp(v->stream, msg_wms, 4) != 0)
        strcpy(name, msg_wms);
    strcat(name, v->stream);
    if (name[__builtin_strlen(name) - 1] != '/')
        strcat(name, "/");
    if (attach_input(c, name, 1, 0) != 0) {
        TRACE(fmt_trace, msg_input_attach_failed);
        a2dp_avrcp_close(g);
        g->state = state;
        return -1;
    }
    TRACE(fmt_trace, msg_input_attached);
    mdev_get_info(v->mdev, &v->info, 1);
    nvaudio_emit_status(c);
    return 0;
access:
    a2dp_avrcp_close(g);
    ((void (*)(void *, int, const char *, ...))graph_set_error)(
        c, 0x40001, "Couldn't access provide control device for AVRCP protocol: %s", device);
    return -1;
}

int a2dp_set_device(struct a2dp *c, const char *device)
{
    int err[4];
    char *url;
    char *name;

    memset(err, 0, sizeof err);
    TRACE(fmt_trace, msg_bluetooth_set_device);
    if (strncmp(device, "/fs/avrcp", 9) == 0)
        return avrcp_set_device(c, device);
    if (strnicmp(device, msg_wms, 4) != 0) {
        url = strdup(device);
        name = alloca(__builtin_strlen(device) + 5);
        strcpy(name, msg_wms);
        strcat(name, device);
    } else {
        url = strdup(device + 4);
        name = (char *)device;
    }
    if (c->graph) {
        if ((c->run.b && __builtin_strcmp(c->run.b, url) == 0) || (c->run.a && __builtin_strcmp(c->run.a, url) == 0)) {
            free(url);
            return 0;
        }
        free(url);
        graph_set_error(c, 0x10, msg_a2dp_graph_already_running);
        goto fail;
    }
    if (wms_bt_rate(name, 0) < 0) {
        free(url);
        graph_set_error(c, 5, "No bluetooth device connected");
        goto fail;
    }
    if (!(c->graph = MmCreateGraph(str_a2dp_player))) {
        free(url);
        graph_set_error(c, *__get_errno_ptr(), msg_a2dp_mmf_control_graph_create_failed);
        goto fail;
    }
    if (!(c->filter = MmFindFilter(c->graph, str_wms_control))) {
        free(url);
        err[0] = *__get_errno_ptr();
        iom_set_error(c->owner, err, msg_couldn_t_load_the_wms_control_filter);
        goto destroy;
    }
    MmFinalizeGraph(c->graph);
    TRACE(fmt_trace, msg_finalized);
    MmSetResourceValue(c->filter, str_mm_wms_path, url);
    TRACE(msg_wmspath_set_to_s, url);
    free(url);
    TRACE(fmt_trace, msg_attaching_input);
    if (attach_input(c, name, 1, 0) != 0) {
        TRACE(fmt_trace, msg_input_attach_failed);
        goto destroy;
    }
    TRACE(fmt_trace, msg_input_attached);
    if (pthread_create(&c->thread, 0, a2dp_status_thread, c) != 0)
        goto thread;
    nvaudio_emit_status(c);
    return 0;
thread:
    err[0] = *__get_errno_ptr();
    iom_set_error(c->owner, err, msg_couldn_t_create_bluetooth_status_thr);
destroy:
    MmDestroyGraph(c->graph);
    c->graph = 0;
    c->filter = 0;
fail:
    return -1;
}
