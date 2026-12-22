#ifndef CHBPARAMETER_H
#define CHBPARAMETER_H

#pragma interface
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBOutputStream {
public:
    int write(const void *data, int size) { return writeBytes(data, size); }
    int writeByte(const unsigned char &value) __asm__("FUN_0805e97e");

    int writeShort(const unsigned short &value) __asm__("FUN_0805e9ba");

    virtual ~CHBOutputStream();
    virtual int capacity();
    virtual int free();
    virtual int flush();
    virtual int writeBytes(const void *data, int size);
};

class CHBInputStream {
public:
    int read(void *data, int size) { return readBytes(data, size); }
    int readByte(unsigned char &value) __asm__("FUN_0805e960");

    virtual ~CHBInputStream();
    virtual int size();
    virtual int available();
    virtual int peekBytes(void *data, int size);
    virtual int readBytes(void *data, int size);
};

class CHBStream : public CHBInputStream, public CHBOutputStream {
public:
    int m_8;
    int m_12;
    int m_size;
    int m_position;
};

enum {
    PARAMETER_OK = 0,
    PARAMETER_BAD_LENGTH = 5,
    PARAMETER_OUT_OF_RANGE = 6,
    PARAMETER_NOT_SET = 0xa000,
    PARAMETER_NOT_READ = 0xa001,
    PARAMETER_BAD_POSITION = 0xa002,
    PARAMETER_NO_STREAM = 0xa003,
    PARAMETER_BAD_STREAM = 0xa004
};

class CHBMOSTConfiguration {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int notificationTimeout();
    virtual int maxNotifications();
    virtual int timeout();
    virtual int methodTimeout();
    virtual int processingTimeout();
    virtual int processingMessageTimeout();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual int timeout40();
    virtual int retries40();
    virtual int timeout41();
    virtual int retries41();
    virtual int timeout42();
    virtual int retries42();
    virtual int timeout7();
    virtual int retries7();
    virtual int timeout6();
    virtual int retries6();
    virtual int busyTimeout();
    virtual int maxBusyRetries();
    virtual int retryTimeout();
    virtual int maxRetries();
    virtual void vf64();
    virtual int keepsSetValues();
    virtual void vf6c();
    virtual void vf70();
    virtual int abortTimeout();
};

CHBMOSTConfiguration *mostConfiguration() __asm__("FUN_0855666c");

class CHBParameter {
public:
    CHBParameter();
    virtual ~CHBParameter();
    virtual int type();
    virtual int recover();
    virtual int writeToStream(CHBStream *stream);
    virtual int readFromStream(CHBStream *stream, int statusOnly);
    virtual int validateStream(CHBStream *stream);
    virtual int isValidValue();
    virtual int size();

    void initialize() __asm__("FUN_0809e5c4");
    void resetError() __asm__("FUN_0809e204");
    int isPending() __asm__("FUN_0809e23c");
    void setPending(int pending) __asm__("FUN_0809e25a");
    int isRequested() __asm__("FUN_0809e27e");
    void setRequested(int requested) __asm__("FUN_0809e29c");
    int isValid() __asm__("FUN_0809e2c0");
    void setValid(int valid) __asm__("FUN_0809e2de");
    int isChanged() __asm__("FUN_0809e302");
    void setChanged(int changed) __asm__("FUN_0809e320");

    int m_error;
    unsigned char m_flags;
};

#endif
