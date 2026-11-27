#include <devctl.h>
#include <fcntl.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/siginfo.h>
#include "trace.h"

#ifdef __USAGE
%C is the chipset layer dll for the H/B-FPGA-Core used by dev-inic-flasher

Call:
-d options

Options:
	dev         - path to i2c-driver, default /dev/i2c0
	freq        - I2C clock frequency, default 400000
	irq         - Inic FPGA Interrupt Level, default 1
	inic_irq_sw - Inic interrupt switch from IOC(ST10,V850) to SH4 CPU, default 0

Examples:

[BMW ulf2 high]
   [dev-i2c-hbfpga -D 0x7524 -A 0x480000 -B 0 -I 5 -V 0x10EE --b 400000 --u 0 &]
   dev-inic-flasher -l libi2c-hbfpga.so -d dev=/dev/i2c0,freq=400000,irq=1,inic_irq_sw=0
or dev-inic-flasher -l libi2c-hbfpga.so

[AUDI MMI3G]
   [dev-i2c-hbfpga -D 0x9308 -A 0x480000 -B 0 -I 5 -V 0x10EE --b 400000 --u 0 &]
   dev-inic-flasher -l libi2c-hbfpga.so -d dev=/dev/i2c0,freq=400000,irq=1,inic_irq_sw=1
or dev-inic-flasher -l libi2c-hbfpga.so -d inic_irq_sw=1
   
[BMW L6 BOLO]
   [dev-i2c-hbfpga -D 0x7534 -A 0x480000 -B 0 -I 5 -V 0x10ee --b 400000 --u 0 &]
   dev-inic-flasher -l libi2c-hbfpga.so -d dev=/dev/i2c0,freq=400000,irq=1,inic_irq_sw=0
or dev-inic-flasher -l libi2c-hbfpga.so 

Script sample with following chip settings: -d dev=/dev/i2c0,freq=400000,irq=1,inic_irq_sw=0

   #!/bin/sh
   
   if [[ ! -r /dev/i2c0 ]]; then
      echo starting dev-i2c-hbfpga
      dev-i2c-hbfpga -D 0x7534 -A 0x480000 -B 0 -I 5 -V 0x10ee --b 400000 --u 0 &
      waitfor /dev/i2c0
   fi
    
   if [[ ! -r /dev/i2c0 ]]; then
      echo could not start dev-i2c-hbfpga
   else
      if [[ ! -r /dev/inic/flasher ]]; then
         echo starting dev-inic-flasher
         dev-inic-flasher -l ./libbmwl6.so -t 1 &      
      fi     
   fi
#endif

#define I2C_MAX_DATA 128
#define I2C_SPEED_STANDARD 100000
#define I2C_SPEED_FAST 400000

#define _DCMD_I2C _DCMD_MISC
#define DCMD_I2C_SET_BUS_SPEED __DIOT(_DCMD_I2C, 2, unsigned int)
#define DCMD_I2C_SEND __DIOT(_DCMD_I2C, 5, i2c_hdr_t)
#define DCMD_I2C_RECV __DIOTF(_DCMD_I2C, 6, i2c_hdr_t)
#define DCMD_SYSREG_SET __DIOT(_DCMD_MISC, 2, int)

typedef struct {
    unsigned int addr;
    unsigned int fmt;
} i2c_addr_t;

typedef struct {
    i2c_addr_t slave;
    unsigned int len;
    unsigned int stop;
} i2c_hdr_t;

typedef struct {
    i2c_hdr_t hdr;
    unsigned char data[I2C_MAX_DATA];
} i2c_msg_t;

static const unsigned int SYSREG_ON = 1;
static const unsigned int SYSREG_OFF = 0;
static const unsigned int RESULT_OK = 1;
static const unsigned int RESULT_FAILED = 0;
static const unsigned int I2C_STOP = 1;
static const unsigned int I2C_NO_STOP = 0;
static const unsigned int I2C_SLAVE_ADDR = 0x20;
static const unsigned int I2C_ADDRFMT = 2;

static int i2cFd = -1;
static int intId = 0;
static unsigned int i2cFreq = I2C_SPEED_FAST;
static unsigned int irq = 1;
static unsigned char initialized = 0;
Trace *TRACE_DEFAULT = NULL;
static char i2cDev[10] = "/dev/i2c0";
static char sysRegSuffix[10] = "";
static unsigned int inicIrqSw = 0;
static struct sigevent intEvent;

const char _QNX_info_i2c_hbfpga[256] =
    "NAME=libi2c-hbfpga.so\0"
    "DESCRIPTION=hbfpga library\0"
    "DATE=2006/10/17-11:42:09-WEDT\0"
    "STATE=Experimental\0"
    "HOST=oekap84h\0"
    "USER=TLink\0"
    "GCC_VERSION=2.95.3\0"
    "QNX_VERSION=630\0"
    "QNX_LABEL=RL_qnx_os_630SP2_PSP8_TDK11_06222A";

void deinit(void);
static unsigned char setSysReg(const char *name, unsigned char value);
static unsigned char openI2c(void);
static void closeI2c(void);
static unsigned char i2cDevctl(int cmd, void *data, unsigned int size);

static const char *getInfo(const char *key)
{
    int len;
    const char *p;
    const char *end;

    if (key) {
        len = strlen(key);
        p = _QNX_info_i2c_hbfpga;
        end = p + sizeof(_QNX_info_i2c_hbfpga);
        while (p < end && *p) {
            if (!strncmp(p, key, len) && p[len] == '=')
                return p + len + 1;
            p += strlen(p) + 1;
        }
    }
    return "?";
}

void setTraceInstance(Trace *trace)
{
    TRACE_DEFAULT = trace;
}

unsigned char init(char *options)
{
    char *opts[] = { "irq", "freq", "dev", "inic_irq_sw", "sysRegSuffix", NULL };
    char *value;

    if (!initialized && options) {
        TRACE_INFO("Label: %s QNX: %s Built: %s", getInfo("PLABEL"), getInfo("QNX_LABEL"), getInfo("DATE"));
        while (*options) {
            switch (getsubopt(&options, opts, &value)) {
            case 0:
                irq = strtoul(value, NULL, 10);
                break;
            case 1:
                i2cFreq = strtoul(value, NULL, 10);
                if (i2cFreq != I2C_SPEED_STANDARD || i2cFreq != I2C_SPEED_FAST)
                    TRACE_INFO("libi2c-hbfpga: Invalid i2c clockspeed %d, expected standard:%d or fast:%d", i2cFreq,
                               I2C_SPEED_STANDARD, I2C_SPEED_FAST);
                break;
            case 2:
                strncpy(i2cDev, value, sizeof(i2cDev));
                break;
            case 3:
                inicIrqSw = strtoul(value, NULL, 10);
                break;
            case 4:
                strncpy(sysRegSuffix, value, sizeof(sysRegSuffix));
                break;
            default:
                deinit();
                return initialized;
            }
        }
        TRACE_INFO("libi2c-hbfpga settings: irq=%d, freq=%d, dev=%s, inic_irq_sw=%d, sysRegSuffix=%s", irq, i2cFreq,
                   i2cDev, inicIrqSw, sysRegSuffix);
        initialized = openI2c();
        if (initialized && inicIrqSw)
            initialized = setSysReg("InicStartI2C", SYSREG_ON);
    }
    if (!initialized)
        deinit();
    return initialized;
}

void deinit(void)
{
    if (inicIrqSw)
        setSysReg("InicStartI2C", SYSREG_OFF);
    closeI2c();
    if (intId != -1) {
        InterruptDetach(intId);
        intId = -1;
    }
    initialized = 0;
}

unsigned char setResetPin(unsigned char state)
{
    return setSysReg("InicRst", state == 0);
}

unsigned char setBootPin(unsigned char state)
{
    return setSysReg("InicBootMode", state == 0);
}

unsigned char i2cWrite(unsigned short len, const unsigned char *data)
{
    i2c_msg_t msg;
    unsigned char ret = 0;

    memset(&msg, 0, sizeof(msg));
    if (i2cFd >= 0 && data && len <= I2C_MAX_DATA) {
        msg.hdr.slave.addr = I2C_SLAVE_ADDR;
        msg.hdr.slave.fmt = I2C_ADDRFMT;
        msg.hdr.len = len;
        msg.hdr.stop = I2C_STOP;
        memcpy(msg.data, data, len);
        ret = i2cDevctl(DCMD_I2C_SEND, &msg, msg.hdr.len + sizeof(msg.hdr));
    }
    if (!ret)
        TRACE_ERROR("i2cWrite error (length=%d): %s", len, strerror(errno));
    return ret;
}

unsigned char i2cRead(unsigned short len, unsigned char *data)
{
    i2c_msg_t msg;
    unsigned char ret = 0;

    memset(&msg, 0, sizeof(msg));
    if (i2cFd >= 0 && data && len <= I2C_MAX_DATA) {
        msg.hdr.slave.addr = I2C_SLAVE_ADDR;
        msg.hdr.slave.fmt = I2C_ADDRFMT;
        msg.hdr.len = len;
        msg.hdr.stop = I2C_STOP;
        ret = i2cDevctl(DCMD_I2C_RECV, &msg, len + sizeof(msg.hdr));
        if (ret)
            memcpy(data, msg.data, len);
    }
    if (!ret)
        TRACE_ERROR("i2cRead error (length=%d): %s", len, strerror(errno));
    return ret;
}

unsigned char attachInterrupt(void)
{
    unsigned char ret = 0;

    intEvent.sigev_notify = SIGEV_INTR;
    intId = InterruptAttachEvent(irq, &intEvent, _NTO_INTR_FLAGS_TRK_MSK);
    if (intId == -1) {
        TRACE_ERROR("Error in interrupt attach event (int: %d, errno: %s)", irq, strerror(errno));
    } else {
        TRACE_INFO("Interrupt attached (int: %d)", irq);
        ret = 1;
    }
    return ret;
}

void detachInterrupt(void)
{
    if (intId != -1) {
        InterruptDetach(intId);
        intId = -1;
    }
}

unsigned char waitForInterrupt(unsigned short ms)
{
    unsigned char ret = 1;
    uint64_t timeout = ms * 1000000ULL;

    TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_INTR, NULL, &timeout, NULL);
    if (InterruptWait(0, NULL) == -1) {
        TRACE_ERROR("Error in InterruptWait ('%s')", strerror(errno));
        ret = 0;
    }
    return ret;
}

unsigned char clearInterrupt(void)
{
    unsigned char ret = 1;

    if (InterruptUnmask(irq, intId) == -1) {
        TRACE_ERROR("Error in InterruptUnmask ('%s')", strerror(errno));
        ret = 0;
    }
    return ret;
}

static unsigned char setSysReg(const char *name, unsigned char value)
{
    int fd;
    int cmd = DCMD_SYSREG_SET;
    unsigned char ret = 0;

    if (name) {
        char path[100] = "/dev/sysregs/";

        strcat(path, name);
        strcat(path, sysRegSuffix);
        fd = open(path, O_WRONLY);
        if (!fd) {
            TRACE_ERROR("open '%s' failed (%s)", name, strerror(errno));
        } else {
            int val = value;

            if (devctl(fd, cmd, &val, sizeof(val), NULL)) {
                TRACE_ERROR("writing value %d to device '%s' failed (%s)", value, name, strerror(errno));
            } else {
                TRACE_INFO("'%s' successfully opened and set to %d", name, value);
                ret = 1;
            }
            close(fd);
        }
    }
    return ret;
}

static unsigned char openI2c(void)
{
    unsigned char ret = 0;

    closeI2c();
    i2cFd = open(i2cDev, O_RDWR);
    if (i2cFd == -1) {
        TRACE_ERROR("Unable to open device %s (%s)", i2cDev, strerror(errno));
    } else {
        TRACE_INFO("%s successfully opened", i2cDev);
        ret = i2cDevctl(DCMD_I2C_SET_BUS_SPEED, &i2cFreq, sizeof(i2cFreq));
    }
    return ret;
}

static void closeI2c(void)
{
    if (i2cFd >= 0) {
        close(i2cFd);
        i2cFd = -1;
    }
}

static unsigned char i2cDevctl(int cmd, void *data, unsigned int size)
{
    unsigned char ret = 0;

    if (i2cFd >= 0)
        ret = devctl(i2cFd, cmd, data, size, NULL) == 0;
    if (!ret)
        TRACE_ERROR("devctl to device %s failed! (%s)", i2cDev, strerror(errno));
    return ret;
}
