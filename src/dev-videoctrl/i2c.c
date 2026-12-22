#include "i2c.h"

#include <string.h>

#include "videoctrl.h"

int readI2C(int fd, unsigned address, uint8_t reg, void *data, unsigned length)
{
    struct {
        i2c_sendrecv_t header;
        uint8_t data[I2C_BUFFER_SIZE];
    } message;
    int ret;

    if (data == NULL || length > I2C_BUFFER_SIZE) {
        logError("readI2C invalid buffer or length");
        return 0;
    }
    if (fd >= 0) {
        message.header.stop = 1;
        message.header.send_len = 1;
        message.header.recv_len = length;
        message.header.slave.addr = address >> 1;
        message.header.slave.fmt = I2C_ADDRFMT_7BIT;
        message.data[0] = reg;
        ret = devctl(fd, DCMD_I2C_SENDRECV, &message, length + sizeof(message.header), NULL);
        if (ret != 0) {
            logError("devctl(DCMD_I2C_SENDRECV): %d", ret);
            return 0;
        }
        memcpy(data, message.data, length);
    } else {
        ret = gf_i2c_writeread(gfDevice, 0, address, &reg, 1, data, length);
        if (ret != 0) {
            logError("gf_i2c_writeread() failed Nr. ret=%d, Adr=%d", ret, address);
            return 0;
        }
    }
    return 1;
}

int writeI2C(int fd, unsigned address, const void *data, unsigned length)
{
    struct {
        i2c_send_t header;
        uint8_t data[I2C_BUFFER_SIZE];
    } message;
    int ret;

    if (data == NULL || length + 3 > I2C_BUFFER_SIZE) {
        logError("writeI2C invalid buffer or length");
        return 0;
    }
    if (fd >= 0) {
        message.header.slave.addr = address >> 1;
        message.header.slave.fmt = I2C_ADDRFMT_7BIT;
        message.header.len = length;
        message.header.stop = 1;
        memcpy(message.data, data, length);
        ret = devctl(fd, DCMD_I2C_SEND, &message, message.header.len + sizeof(message.header), NULL);
        if (ret != 0) {
            logError("devctl(DCMD_I2C_SEND): %d", ret);
            return 0;
        }
    } else {
        ret = gf_i2c_write(gfDevice, 0, address, data, length);
        if (ret != 0) {
            logError("gf_i2c_write() failed Nr. ret=%d, Adr=%d", ret, address);
            return 0;
        }
    }
    return 1;
}

int writeI2CRegister(int fd, unsigned address, uint8_t reg, uint8_t value)
{
    uint8_t data[2];

    data[0] = reg;
    data[1] = value;
    return writeI2C(fd, address, data, sizeof(data));
}
