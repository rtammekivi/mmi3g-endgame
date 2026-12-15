#ifndef VDEV_MEDIALAUNCH_H
#define VDEV_MEDIALAUNCH_H

#include <sys/iofunc.h>
#include <sys/dispatch.h>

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
    char pad[0xbc - 0x70];
    struct ml_ctrl ctrl;
};

extern char *progname __asm__("d_08053854");
extern int terminate __asm__("d_0805385c");
extern pthread_mutex_t massctrl_mutex __asm__("d_08053894");
extern struct ml_attr ml_attr __asm__("d_080538a0");
extern pthread_mutex_t dev_attr_mutex __asm__("d_080539a8");
extern resmgr_connect_funcs_t connect_funcs __asm__("d_080537c4");
extern resmgr_io_funcs_t io_funcs __asm__("d_080537e8");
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

#endif
