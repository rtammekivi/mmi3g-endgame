#ifndef I2C_H
#define I2C_H

#include <devctl.h>
#include <stdint.h>

#define I2C_ADDRFMT_7BIT 2
#define I2C_BUFFER_SIZE 512

typedef struct {
    uint32_t addr;
    uint32_t fmt;
} i2c_addr_t;

typedef struct {
    i2c_addr_t slave;
    uint32_t len;
    uint32_t stop;
} i2c_send_t;

typedef struct {
    i2c_addr_t slave;
    uint32_t send_len;
    uint32_t recv_len;
    uint32_t stop;
} i2c_sendrecv_t;

#define DCMD_I2C_SEND __DIOT(_DCMD_MISC, 5, i2c_send_t)
#define DCMD_I2C_SENDRECV __DIOTF(_DCMD_MISC, 7, i2c_sendrecv_t)
#define DCMD_I2C_SELECT_BUS __DIOT(_DCMD_MISC, 23, int)

int readI2C(int fd, unsigned address, uint8_t reg, void *data, unsigned length) __asm__("FUN_08042040");
int writeI2C(int fd, unsigned address, const void *data, unsigned length) __asm__("FUN_08042160");
int writeI2CRegister(int fd, unsigned address, uint8_t reg, uint8_t value) __asm__("FUN_08042280");

#endif
