#ifndef VDEV_MEDIALAUNCH_H
#define VDEV_MEDIALAUNCH_H

#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/queue.h>

struct ml_ctrl {
    int pad0[2];
    int argc;
    char **argv;
    int pad1;
    int chid;
};

struct ml_attr {
    iofunc_attr_t attr;
    iofunc_notify_t notify[3];
    int net_ready;
    int pad0;
    int dhcp;
    int net_pending;
    int net_free;
    char pad2[0x94 - 0x84];
    int serial_free;
    char pad1[0xbc - 0x98];
    struct ml_ctrl ctrl;
};

struct ml_cfg {
    int pad0[4];
    unsigned vendor;
    unsigned device;
    char pad1[0x4c - 0x18];
    char *driver;
    char *args;
    char *type;
    int en_start;
    char *ip;
    char *netmask;
};

struct ml_dev {
    int pad0[2];
    unsigned flags;
    pid_t pid;
    int unit;
    int pad1;
    struct ml_cfg *cfg;
    int pad2[2];
    unsigned char busno;
    unsigned char devno;
    unsigned vid;
    unsigned did;
    char pad3[0x40 - 0x30];
    int iface;
    int pad4[2];
    char *manufacturer;
    char *product;
};

struct ml_drvopts {
    int pad0[4];
    char *serial_args;
    unsigned char serial_default;
    char *net_args;
    char pad1[0x44 - 0x1c];
    unsigned char net_custom;
};

struct ml_interest {
    struct ml_dev *dev;
    int pad0;
    LIST_ENTRY(ml_interest) link;
};

struct ml_pending {
    TAILQ_ENTRY(ml_pending) link;
    struct ml_dev *dev;
};

struct ml_client {
    char pad0[0x2c];
    LIST_HEAD(, ml_interest) interests;
    int pad1;
    LIST_ENTRY(ml_client) link;
};

extern char *progname __asm__("d_08053854");
extern struct ml_drvopts *drvopts __asm__("d_08053858");
extern int terminate __asm__("d_0805385c");
extern unsigned serial_delay __asm__("d_08053860");
extern TAILQ_HEAD(ml_pendings, ml_pending) pending __asm__("d_08053928");
extern LIST_HEAD(ml_clients, ml_client) clients __asm__("d_08053998");
extern pthread_mutex_t massctrl_mutex __asm__("d_08053894");
extern struct ml_attr ml_attr __asm__("d_080538a0");
extern pthread_mutex_t dev_attr_mutex __asm__("d_080539a8");
extern resmgr_connect_funcs_t connect_funcs __asm__("d_080537c4");
extern resmgr_io_funcs_t io_funcs __asm__("d_080537e8");
extern unsigned char ms_os_signature[16] __asm__("d_080534dc");
extern iofunc_mount_t ml_mount __asm__("d_08053558");

int ml_log(int code, int severity, unsigned level, const char *fmt, ...) __asm__("FUN_08047308");
void cleanup(void) __asm__("FUN_080436e0");
void init_globals(void) __asm__("FUN_0804428c");
void parse_options(void) __asm__("FUN_080446b4");
void read_config(void) __asm__("FUN_08044654");
int check_prerequisites(void) __asm__("FUN_08046bd8");
int ml_instance_running(void) __asm__("FUN_080486dc");
int pulse_handler(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08046db8");
int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra) __asm__("FUN_080452f0");
int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080454b0");
int io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080464b8");
int io_notify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08045060");
int io_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb) __asm__("FUN_08045024");
int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080465fc");

int add_mount(struct ml_dev *dev, int flags, const char *opts, const char *type, const char *path, int ro) __asm__("FUN_08049034");
int add_removal_event(struct ml_interest *n, struct ml_dev *dev) __asm__("FUN_08047004");
void report_event(int type, int sub, struct ml_dev *dev, int extra, const char *fmt, ...) __asm__("FUN_080471b8");
int stop_driver(pid_t pid) __asm__("FUN_08046aa4");

struct ml_cfg *find_config(unsigned vendor, unsigned device, const char *type) __asm__("FUN_08048614");
char *spaces_to_commas(char *s) __asm__("FUN_08046a08");

int net_add_pending(struct ml_dev *dev) __asm__("FUN_0804bbb6");

#endif
