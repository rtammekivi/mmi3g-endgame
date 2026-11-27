#ifndef USBPOWERMONITOR_H
#define USBPOWERMONITOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <devctl.h>
#include <sys/queue.h>
#include <sys/slog.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <hw/inout.h>
#include <hw/pci.h>

struct usb_ocb;
struct usb_attr;
#define IOFUNC_OCB_T struct usb_ocb
#define IOFUNC_ATTR_T struct usb_attr
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#include "hblog.h"

struct usb_power_status {
    int port;
    int reserved;
    int overcurrent;
};

struct usb_ocb {
    iofunc_ocb_t hdr;
    int reserved;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    struct usb_power_status status;
    TAILQ_ENTRY(usb_ocb) link;
};

struct usb_attr {
    iofunc_attr_t attr;
    int nocbs;
    int reserved[2];
    TAILQ_HEAD(, usb_ocb) ocbs;
};

struct thread_pool_state {
    thread_pool_attr_t pool_attr;
    unsigned created;
    unsigned waiting;
    unsigned flags;
};

#define DCMD_USB_POWER_ON __DIOT(_DCMD_MISC, 1, int)
#define DCMD_USB_POWER_OFF __DIOT(_DCMD_MISC, 2, int)
#define DCMD_USB_OVERCURRENT_DETECT __DIOF(_DCMD_MISC, 3, struct usb_power_status)
#define DCMD_USB_GET_POWER_STATUS __DIOF(_DCMD_MISC, 4, int)

#define USBPM_SLOG_CODE 0x8000

#define OHCI_PORT_STATUS 0x54
#define EHCI_PORT_STATUS 0x64

extern const char *__progname;
extern uint32_t ohci1_base;
extern uint32_t ohci2_base;
extern uint32_t ehci_base;
extern unsigned long ohci1_port;
extern unsigned long ohci2_port;
extern unsigned long ehci_port;
extern uint32_t ohci1_port_phys;
extern uint32_t ohci2_port_phys;
extern uint32_t ehci_port_phys;
extern int num_rootports;
extern int monitor_mode;
extern unsigned verbose;
extern int registers_mapped;
extern int switch_off_interval;
extern int poll_interval;
extern struct usb_attr dev_attr;

void dbg_slogf(int code, int severity, unsigned level, const char *fmt, ...);
int overcurrent_status(void);
void usb_power_on(void);
void usb_power_off(void);
int pci_init(void);
void map_registers(void);
void unmap_registers(void);
void oc_monitor(void);
int parse_options(int argc, char *argv[]);
int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra);
int io_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb);
int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb);
int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb);
IOFUNC_OCB_T *ocb_calloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr);
void ocb_free(IOFUNC_OCB_T *ocb);

#endif
