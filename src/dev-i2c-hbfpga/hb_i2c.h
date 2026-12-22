#ifndef HB_I2C_H
#define HB_I2C_H

#include <pthread.h>
#include <sys/neutrino.h>
#include "i2c.h"

typedef struct {
    volatile unsigned long int_enable;
    volatile unsigned long int_stat;
    volatile unsigned long cmd_0;
    volatile unsigned long cmd_1;
    volatile unsigned long tx_len;
    volatile unsigned long rx_len;
    volatile unsigned long tx_buffer;
    volatile unsigned long rx_buffer;
    volatile unsigned long day;
    volatile unsigned long month;
    volatile unsigned long year;
    volatile unsigned long tx_fifo_size;
    volatile unsigned long rx_fifo_size;
    volatile unsigned long version;
} fpga_i2c_regs_t;

#define FPGA_I2C_INT_TX 0x01
#define FPGA_I2C_INT_RX 0x02

#define FPGA_I2C_CMD_FAST 0x01
#define FPGA_I2C_CMD_MUX 0x02
#define FPGA_I2C_CMD_RX_BUF 0x04
#define FPGA_I2C_CMD_RX_START 0x08
#define FPGA_I2C_CMD_TX_BUF 0x10
#define FPGA_I2C_CMD_TX_START 0x20
#define FPGA_I2C_CMD_NACK 0x40
#define FPGA_I2C_CMD_RESET 0x80

#define FPGA_I2C_CMD_NO_STOP 0x40
#define FPGA_I2C_CMD_NO_START 0x80

#define CMODE_FIRST_BYTE_LEN 0x01
#define CMODE_SEND 0x02
#define CMODE_RECV 0x04

#define PULSE_CODE_DONE 10
#define PULSE_CODE_ERROR 11
#define PULSE_CODE_NACK 12

typedef struct {
    unsigned int ven_id;
    unsigned int dev_id;
    unsigned int offset;
    int bar;
    unsigned int verbose;
    int intr;
    int intr_prio;
    int reserved[5];
    fpga_i2c_regs_t *regs;
    unsigned int slave_addr;
    unsigned int bus_speed;
    unsigned int slave_fmt;
    volatile unsigned int mode;
    volatile i2c_status_t status;
    unsigned char *buf;
    unsigned int len;
    unsigned int bytecounter;
    unsigned int tx_fifo_size;
    unsigned int rx_fifo_size;
    pthread_t tid;
    pthread_attr_t attr;
    int iid;
    int chid;
    int coid;
    struct sigevent event;
    unsigned char second_start;
    unsigned char stop;
    unsigned char mux;
    volatile int nack;
} hb_i2c_t;

typedef struct {
    volatile unsigned int addr;
    volatile unsigned int fmt;
    volatile unsigned int len;
    volatile unsigned int stop;
} __attribute__((packed)) serial_cdrom_hdr_t;

typedef struct {
    serial_cdrom_hdr_t hdr;
    unsigned char data[1024];
} serial_cdrom_t;

extern const unsigned int I2C_SPEED_STANDARD;
extern const unsigned int I2C_SPEED_FAST;
extern const unsigned int DEFAULT_VEN_ID;
extern const unsigned int DEFAULT_DEV_ID;
extern const unsigned int DEFAULT_OFFSET;
extern const unsigned int DEFAULT_BAR;
extern const unsigned int DEFAULT_INTR;
extern const unsigned int DEFAULT_VERBOSE;
extern const unsigned int DEFAULT_INTR_PRIO;

int hb_i2c_set_bus_speed(void *hdl, unsigned int speed, unsigned int *ospeed);
int devctl_read_serial_cdrom(hb_i2c_t *dev, serial_cdrom_t *msg, int *nbytes);
int hb_i2c_ctl(void *hdl, int cmd, void *msg, int msglen, int *nbytes, int *info);
int hb_i2c_set_slave_addr(void *hdl, unsigned int addr, unsigned int fmt);
i2c_status_t hb_i2c_send(void *hdl, void *buf, unsigned int len, unsigned int stop);
i2c_status_t hb_i2c_recv(void *hdl, void *buf, unsigned int len, unsigned int stop);
int hb_i2c_driver_info(void *hdl, i2c_driver_info_t *info);

int hb_i2c_version_info(i2c_libversion_t *version);
void *hb_i2c_init(int argc, char *argv[]);
void hb_i2c_fini(void *hdl);
hb_i2c_t *parse_options(hb_i2c_t *dev, int argc, char *argv[]);
int check_options(hb_i2c_t *dev);

int hb_fpga_i2c_init(hb_i2c_t *dev);
int hb_fpga_i2c_create_irq_thread(hb_i2c_t *dev);
void *hb_fpga_i2c_irq_thread(void *arg);
int rx_tx_buf_enabled(hb_i2c_t *dev);
void dump_fpga(hb_i2c_t *dev);

#endif
