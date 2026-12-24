/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 close=0x0804d12c devctl=0x0804acdc memcpy=0x08049910 open=0x0804cc5c strerror=0x080491bc strlen=0x0804cc08 write=0x0804a72c ThreadCtl=0x0804bfe4 InterruptAttachEvent=0x0804d1f0 usleep=0x08049638 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "HBNalSys.h"
#include "CHBTrace.h"

#define errno (*__get_errno_ptr())

enum {
    NAL_SUCCESS = 0,
    NAL_ERROR = 3
};

enum {
    O_NONBLOCK = 0x0080,
    O_LARGEFILE = 0x2000,
    O_WRONLY = 0x0001
};

enum {
    DCMD_MLB_RESET = 0x00000501,
    DCMD_MLB_SET_QUEUE_SIZE = 0x80040505,
    DCMD_MLB_LOAD_FILTER = 0x80c80506,
    DCMD_I2C_SEND = 0x80100505
};

enum {
    _NTO_TCTL_IO = 1,
    _NTO_INTR_FLAGS_TRK_MSK = 8,
    EPERM = 1,
    I2C_INTERRUPT = 2,
    I2C_TIMEOUT = 5000,
    MLB_QUEUE_SIZE = 1100
};

extern "C" {
int *__get_errno_ptr() __attribute__((const));
int open(const char *path, int flags, ...);
int close(int file);
int write(int file, const void *data, unsigned size);
int devctl(int file, int command, void *data, unsigned size, int *info);
char *strerror(int error);
unsigned strlen(const char *text);
void *memcpy(void *to, const void *from, unsigned size);
int ThreadCtl(int command, void *data);
int InterruptAttachEvent(int interrupt, const void *event, unsigned flags);
unsigned usleep(unsigned microseconds);
}

struct CGNalNetServices {
    int init(int isMaster, void (*onReceived)(), void (*onError)(), int boundary, int nodeAddress)
        __asm__("FUN_093c78e4");
};

const CGNalConfig *nalConfiguration() __asm__("FUN_09217720");
void nalLldStart() __asm__("FUN_09371818");
void nalOnReceived() __asm__("FUN_09372e68");
void nalOnError() __asm__("FUN_09372ef0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern CGNalMostConfig *mostConfig __asm__("d_09a5f9c8");
extern int isTimingMaster __asm__("d_09a5f9b8");
extern const int netServicesSuccess __asm__("d_09a2776c");
extern CGNalNetServices netServices __asm__("d_09d8c664");
extern CGNalConfig config __asm__("d_09d8e9e8");
extern int controlDevice __asm__("d_09d8dd98");
extern int dataDevice __asm__("d_09d8e598");
extern int isControlRxPending __asm__("d_09d8dd9c");
extern int i2cInterrupt __asm__("d_09d8dda0");
extern CGNalI2cMessage i2cTxMessage __asm__("d_09d8e1a0");
extern unsigned char mlbTxMessage[] __asm__("d_09d8e59c");
extern CGNalI2cDevice i2cDevice __asm__("d_09d8d7ec");
extern const CHBTraceInfo traceInit __asm__("d_09d8d940");
extern const CHBTraceInfo traceDeinit __asm__("d_09d8d934");
extern const CHBTraceInfo traceOnInitialized __asm__("d_09d8d928");
extern const CHBTraceInfo traceLldReset __asm__("d_09d8d910");
extern const CHBTraceInfo traceLldHandleRxMessage __asm__("d_09d8d904");
extern const CHBTraceInfo traceLldSendMlbMessage __asm__("d_09d8d8f8");
extern const CHBTraceInfo traceLldTransmitI2c __asm__("d_09d8d8ec");
extern const CHBTraceInfo traceAttachI2cInterrupt __asm__("d_09d8d8e0");
extern const char fileName[] __asm__("s_09a19670");
extern const char textControlQueueSize[] __asm__("s_09a19680");
extern const char textNoFilterLibrary[] __asm__("s_09a196c0");
extern const char textNotOpened[] __asm__("s_09a196f4");
extern const char textDataQueueSize[] __asm__("s_09a19718");
extern const char textInitialized[] __asm__("s_09a19758");
extern const char textDeinitialized[] __asm__("s_09a19774");
extern const char textNoIoPrivileges[] __asm__("s_09a19790");
extern const char textInterruptError[] __asm__("s_09a197d0");
extern const char textInterruptAttached[] __asm__("s_09a19824");
extern const char textNoDecoder[] __asm__("s_09a19860");
extern const char textNoMostConfig[] __asm__("s_09a1989c");
extern const char commonDevice[] __asm__("s_09a19984");
extern const char textResetError[] __asm__("s_09a19994");
extern const char textResetSuccessful[] __asm__("s_09a199b4");
extern const char textResetOpenError[] __asm__("s_09a199d4");
extern const char textI2cWriteError[] __asm__("s_09a199f8");
extern const char textRxPending[] __asm__("s_09a19a2c");
extern const char textInvalidLength[] __asm__("s_09a19a3c");
extern const char textMlbWriteError[] __asm__("s_09a19c60");
extern const char mlbTxName[] __asm__("s_09a19c88");

int nalSysInit(CGNalMostConfig *mostConfiguration)
{
    CHBTrace trace(&traceInit);
    int result = NAL_SUCCESS;
    mostConfig = mostConfiguration;
    config = *nalConfiguration();
    controlDevice = -1;
    dataDevice = -1;
    isControlRxPending = 0;
    if (config.m_controlDevice && config.m_dataDevice) {
        controlDevice = open(config.m_controlDevice, O_LARGEFILE | O_NONBLOCK);
        if (controlDevice != -1) {
            int queueSize = MLB_QUEUE_SIZE;
            int error = errno = devctl(controlDevice, DCMD_MLB_SET_QUEUE_SIZE, &queueSize, sizeof(queueSize), 0);
            if (error != 0) {
                trace.error(textControlQueueSize, config.m_controlDevice, queueSize, strerror(error));
                close(controlDevice);
                controlDevice = -1;
            } else if (config.m_filterLibrary) {
                error = errno = devctl(controlDevice, DCMD_MLB_LOAD_FILTER, const_cast<char *>(config.m_filterLibrary),
                                       strlen(config.m_filterLibrary) + 1, 0);
                if (error != 0) {
                    trace.error(textNoFilterLibrary, strerror(error));
                    close(controlDevice);
                    controlDevice = -1;
                }
            }
        } else {
            trace.error(textNotOpened, config.m_controlDevice, strerror(errno));
        }
        dataDevice = open(config.m_dataDevice, O_LARGEFILE | O_NONBLOCK | O_WRONLY);
        if (dataDevice != -1) {
            int queueSize = MLB_QUEUE_SIZE;
            int error = errno = devctl(dataDevice, DCMD_MLB_SET_QUEUE_SIZE, &queueSize, sizeof(queueSize), 0);
            if (error != 0) {
                trace.error(textDataQueueSize, config.m_dataDevice, queueSize, strerror(error));
                close(dataDevice);
                dataDevice = -1;
            }
        } else {
            trace.error(textNotOpened, config.m_dataDevice, strerror(errno));
        }
    }
    trace.info(textInitialized);
    return result;
}

int nalSysDeinit()
{
    CHBTrace trace(&traceDeinit);
    if (controlDevice != -1)
        close(controlDevice);
    if (dataDevice != -1)
        close(dataDevice);
    trace.info(textDeinitialized);
    return NAL_SUCCESS;
}

void nalSysAttachI2cInterrupt(const void *event)
{
    CHBTrace trace(&traceAttachI2cInterrupt);
    if (config.m_isI2cUsed && i2cInterrupt == -1) {
        if (ThreadCtl(_NTO_TCTL_IO, 0) == -1 && errno == EPERM)
            trace.error(textNoIoPrivileges);
        i2cInterrupt = InterruptAttachEvent(I2C_INTERRUPT, event, _NTO_INTR_FLAGS_TRK_MSK);
        if (i2cInterrupt == -1)
            trace.info(textInterruptError, I2C_INTERRUPT, strerror(errno));
        else
            trace.info(textInterruptAttached, I2C_INTERRUPT);
    }
}

int nalSysOnInitialized()
{
    CHBTrace trace(&traceOnInitialized);
    if (mostConfig) {
        if (netServicesSuccess != netServices.init(isTimingMaster, nalOnReceived, nalOnError, mostConfig->boundary(),
                                                   mostConfig->nodeAddress())) {
            trace.error(textNoDecoder);
            return NAL_ERROR;
        }
    } else {
        trace.error(textNoMostConfig);
    }
    nalLldStart();
    return NAL_SUCCESS;
}

void nalSysLldReset()
{
    CHBTrace trace(&traceLldReset);
    if (config.m_isMostUsed && config.m_isResetUsed) {
        int device = open(commonDevice, O_LARGEFILE);
        if (device != -1) {
            int error = errno = devctl(device, DCMD_MLB_RESET, 0, 0, 0);
            if (error != 0)
                trace.error(textResetError, strerror(error));
            else
                trace.info(textResetSuccessful);
            close(device);
        } else {
            trace.error(textResetOpenError, strerror(errno));
        }
    }
}

int nalSysLldTransmitI2c(CGNalBuffer *buffer, const unsigned char *data, int length)
{
    CHBTrace trace(&traceLldTransmitI2c);
    int isSent = 0;
    const unsigned char *message = nalBufferData(buffer);
    i2cTxMessage.m_length = nalBufferLength(buffer);
    memcpy(i2cTxMessage.m_data, message, i2cTxMessage.m_length);
    int hasPayload = data && length;
    if (hasPayload) {
        memcpy(i2cTxMessage.m_data + i2cTxMessage.m_length, data, length);
        i2cTxMessage.m_length += length;
    }
    if (!i2cDevice.control(DCMD_I2C_SEND, &i2cTxMessage, i2cTxMessage.m_length + 16, 0, I2C_TIMEOUT)) {
        trace.info(textI2cWriteError, strerror(errno), i2cTxMessage.m_length + 16);
    } else {
        nalTxCompleted(buffer);
        isSent = 1;
    }
    return isSent;
}

int nalSysLldHandleRxMessage(const unsigned char *message, const char *name)
{
    CHBTrace trace(&traceLldHandleRxMessage);
    int handled = -1;
    if (!message) {
        hbAssertFailed(784, fileName);
    } else {
        unsigned short length = ((message[0] << 8) | message[1]) + 2;
        if (length > 2) {
            CGNalBuffer *buffer = nalAllocateRxBuffer(length);
            if (buffer) {
                memcpy(nalBufferData(buffer), message, length);
                nalRxCompleted(buffer);
                handled = length;
            } else {
                trace.info(textRxPending, name);
                handled = 0;
            }
        } else {
            trace.info(textInvalidLength, length);
        }
    }
    return handled;
}

unsigned char nalSysLldSendMlbMessage(CGNalBuffer *buffer, const unsigned char *data, int length)
{
    int device = dataDevice;
    int isSent;
    {
        CHBTrace trace(&traceLldSendMlbMessage);
        isSent = 0;
        const unsigned char *message = nalBufferData(buffer);
        unsigned short messageLength = nalBufferLength(buffer);
        int hasPayload = data && length;
        if (hasPayload) {
            memcpy(mlbTxMessage, message, messageLength);
            memcpy(mlbTxMessage + messageLength, data, length);
            message = mlbTxMessage;
            messageLength += length;
        }
        unsigned char retries = 20;
        do {
            if (write(device, message, messageLength) != -1) {
                nalTxCompleted(buffer);
                isSent = 1;
                break;
            }
            usleep(1);
            retries--;
        } while (retries);
        if (retries == 0)
            trace.error(textMlbWriteError, mlbTxName, errno);
    }
    return isSent;
}
