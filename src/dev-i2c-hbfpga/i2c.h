#ifndef I2C_H
#define I2C_H

#include <devctl.h>
#include <inttypes.h>
#include <stddef.h>

typedef enum {
    I2C_STATUS_DONE = 0x01,
    I2C_STATUS_ERROR = 0x02,
    I2C_STATUS_NACK = 0x10,
    I2C_STATUS_ARBL = 0x20,
    I2C_STATUS_BUSY = 0x40
} i2c_status_t;

#define I2C_ADDRFMT_7BIT 0x02
#define I2C_ADDRFMT_10BIT 0x01

#define I2C_SPEED_MODE_STANDARD 0x01
#define I2C_SPEED_MODE_FAST 0x02

typedef struct {
    uint32_t addr;
    uint32_t fmt;
} i2c_addr_t;

typedef struct {
    unsigned char major;
    unsigned char minor;
    unsigned char revision;
} i2c_libversion_t;

typedef struct {
    uint32_t speed_mode;
    uint32_t addr_mode;
    uint32_t reserved[2];
} __attribute__((packed)) i2c_driver_info_t;

typedef struct {
    i2c_addr_t slave;
    uint32_t len;
    uint32_t stop;
} i2c_send_t;

typedef struct {
    i2c_addr_t slave;
    uint32_t len;
    uint32_t stop;
} i2c_recv_t;

typedef struct {
    i2c_addr_t slave;
    uint32_t send_len;
    uint32_t recv_len;
    uint32_t stop;
} i2c_sendrecv_t;

typedef struct {
    uint32_t len;
    uint32_t stop;
} i2c_masterhdr_t;

typedef struct {
    size_t size;
    int (*version_info)(i2c_libversion_t *version);
    void *(*init)(int argc, char *argv[]);
    void (*fini)(void *hdl);
    i2c_status_t (*send)(void *hdl, void *buf, unsigned int len, unsigned int stop);
    i2c_status_t (*recv)(void *hdl, void *buf, unsigned int len, unsigned int stop);
    int (*abort)(void *hdl, int rcvid);
    int (*set_slave_addr)(void *hdl, unsigned int addr, unsigned int fmt);
    int (*set_bus_speed)(void *hdl, unsigned int speed, unsigned int *ospeed);
    int (*driver_info)(void *hdl, i2c_driver_info_t *info);
    int (*ctl)(void *hdl, int cmd, void *msg, int msglen, int *nbytes, int *info);
} i2c_master_funcs_t;

#define _DCMD_I2C _DCMD_MISC
#define DCMD_I2C_SET_SLAVE_ADDR __DIOT(_DCMD_I2C, 1, i2c_addr_t)
#define DCMD_I2C_SET_BUS_SPEED __DIOT(_DCMD_I2C, 2, uint32_t)
#define DCMD_I2C_MASTER_SEND __DIOT(_DCMD_I2C, 3, i2c_masterhdr_t)
#define DCMD_I2C_MASTER_RECV __DIOTF(_DCMD_I2C, 4, i2c_masterhdr_t)
#define DCMD_I2C_SEND __DIOT(_DCMD_I2C, 5, i2c_send_t)
#define DCMD_I2C_RECV __DIOTF(_DCMD_I2C, 6, i2c_recv_t)
#define DCMD_I2C_SENDRECV __DIOTF(_DCMD_I2C, 7, i2c_sendrecv_t)
#define DCMD_I2C_LOCK __DION(_DCMD_I2C, 8)
#define DCMD_I2C_UNLOCK __DION(_DCMD_I2C, 9)
#define DCMD_I2C_DRIVER_INFO __DIOF(_DCMD_I2C, 10, i2c_driver_info_t)

#define I2CLIB_VERSION_MAJOR 1
#define I2CLIB_VERSION_MINOR 0
#define I2CLIB_REVISION 0

#define I2C_ADD_FUNC(tabletype, table, entry, func, tabsize)                                                         \
    if (offsetof(tabletype, entry) + sizeof(void *) <= (tabsize)) {                                                  \
        (table)->entry = (func);                                                                                     \
    }

int i2c_master_getfuncs(i2c_master_funcs_t *funcs, int tabsize);

#endif
