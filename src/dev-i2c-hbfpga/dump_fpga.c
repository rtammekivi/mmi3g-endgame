#include "hb_i2c.h"
#include "hblog.h"

const unsigned int I2C_SPEED_FAST = 400000;
const unsigned int I2C_SPEED_STANDARD = 100000;
const unsigned int DEFAULT_INTR_PRIO = 24;
const unsigned int DEFAULT_VERBOSE = 0;
const unsigned int DEFAULT_INTR = 5;
const unsigned int DEFAULT_BAR = 0;
const unsigned int DEFAULT_OFFSET = 0x480000;
const unsigned int DEFAULT_DEV_ID = 0x9900;
const unsigned int DEFAULT_VEN_ID = 0x10ee;

void dump_fpga(hb_i2c_t *dev)
{
    unsigned int reg;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        reg = dev->regs->int_enable;
        if (reg & FPGA_I2C_INT_TX)
            hb_info("FPGA_I2C_INT_ENABLE: \t TX irq enabled");
        if (reg & FPGA_I2C_INT_RX)
            hb_info("FPGA_I2C_INT_ENABLE: \t RX irq enabled");
        if (reg == 0)
            hb_info("FPGA_I2C_INT_ENABLE: \t all ints disabled");
        reg = dev->regs->int_stat;
        if (reg & FPGA_I2C_INT_TX)
            hb_info("FPGA_I2C_INT_STAT: \t tx int active");
        if (reg & FPGA_I2C_INT_RX)
            hb_info("FPGA_I2C_INT_STAT: \t rx int active");
        if (reg == 0)
            hb_info("FPGA_I2C_INT_STAT: \t no active int");
        reg = dev->regs->cmd_0;
        hb_info("FPGA_I2C_CMD_0: 0x%2x", reg);
        if (reg & FPGA_I2C_CMD_FAST)
            hb_info("FPGA_I2C_CMD_0: \t 400kHz");
        else
            hb_info("FPGA_I2C_CMD_0: \t 100kHz");
        if (reg & FPGA_I2C_CMD_MUX)
            hb_info("FPGA_I2C_CMD_0: \t mux FE3");
        else
            hb_info("FPGA_I2C_CMD_0: \t mux FE2");
        if (reg & FPGA_I2C_CMD_RX_BUF)
            hb_info("FPGA_I2C_CMD_0: \t rx buf enabled");
        else
            hb_info("FPGA_I2C_CMD_0: \t rx buf disabled");
        if (reg & FPGA_I2C_CMD_RX_START)
            hb_info("FPGA_I2C_CMD_0: \t rx op active");
        else
            hb_info("FPGA_I2C_CMD_0: \t rx op inactive");
        if (reg & FPGA_I2C_CMD_TX_BUF)
            hb_info("FPGA_I2C_CMD_0: \t tx buf enabled");
        else
            hb_info("FPGA_I2C_CMD_0: \t tx buf disabled");
        if (reg & FPGA_I2C_CMD_TX_START)
            hb_info("FPGA_I2C_CMD_0: \t tx op active");
        else
            hb_info("FPGA_I2C_CMD_0: \t tx op inactive");
        if (reg & FPGA_I2C_CMD_NACK)
            hb_info("FPGA_I2C_CMD_0: \t ack NOT ok");
        else
            hb_info("FPGA_I2C_CMD_0: \t ack ok");
        reg = dev->regs->cmd_1;
        hb_info("FPGA_I2C_CMD_1: 0x%2x", reg);
        if (reg & FPGA_I2C_CMD_NO_STOP)
            hb_info("FPGA_I2C_CMD_1: \t stop disabled");
        else
            hb_info("FPGA_I2C_CMD_1: \t stop enabled");
        if (reg & FPGA_I2C_CMD_NO_START)
            hb_info("FPGA_I2C_CMD_1: \t start disabled");
        else
            hb_info("FPGA_I2C_CMD_1: \t start enabled");
        hb_info("dev>mode: %d", dev->mode);
        hb_info("dev>len: %d", dev->len);
        hb_info("dev>bytecounter: %d", dev->bytecounter);
    }
}
