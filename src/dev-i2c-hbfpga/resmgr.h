#ifndef RESMGR_H
#define RESMGR_H

struct i2c_dev;
struct i2c_ocb;
#define IOFUNC_ATTR_T struct i2c_dev
#define IOFUNC_OCB_T struct i2c_ocb
#define RESMGR_OCB_T struct i2c_ocb
#define THREAD_POOL_PARAM_T dispatch_context_t

#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include "i2c.h"

typedef struct i2c_dev {
    iofunc_attr_t hdr;
    dispatch_t *dpp;
    resmgr_context_t *ctp;
    int id;
    i2c_master_funcs_t mfuncs;
    void *buf;
    unsigned int buflen;
    uint32_t bus_speed;
    void *hdl;
    int reserved[2];
} i2c_dev_t;

typedef struct i2c_ocb {
    iofunc_ocb_t hdr;
    i2c_addr_t slave;
    uint32_t bus_speed;
} i2c_ocb_t;

typedef struct {
    unsigned int unit;
    unsigned int msg_max;
    unsigned int nparts_max;
    uint32_t bus_speed;
} resmgr_opts_t;

int devctl_recv(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb);
int devctl_send(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb);
int devctl_sendrecv(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb);
int i2c_devctl(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb);
int i2c_unblock(resmgr_context_t *ctp, io_pulse_t *msg, i2c_ocb_t *ocb);
int i2c_connect_unblock(resmgr_context_t *ctp, io_pulse_t *msg, void *reserved);
int i2c_close_ocb(resmgr_context_t *ctp, void *reserved, i2c_ocb_t *ocb);
i2c_ocb_t *i2c_ocb_calloc(resmgr_context_t *ctp, i2c_dev_t *dev);
void i2c_ocb_free(i2c_ocb_t *ocb);
int i2c_parse_options(resmgr_opts_t *opts, int argc, char *argv[]);
int i2c_getfuncs(i2c_dev_t *dev);
int i2c_attach(i2c_dev_t *dev, resmgr_opts_t *opts);
int i2c_error(const char *fmt, ...);

#endif
