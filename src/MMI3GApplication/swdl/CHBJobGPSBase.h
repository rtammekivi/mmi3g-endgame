#ifndef CHBJOBGPSBASE_H
#define CHBJOBGPSBASE_H

#include "CGSwdlIODeviceQNX.h"
#include "CHBSWDLJobBase.h"

#pragma interface

struct CGpsVersions {
    unsigned m_hardwareModel;
    unsigned m_hardwareVersion;
    unsigned m_softwareVersion;
    unsigned m_configVersion;
    char m_configFile[32];
    char m_software[30];
    char m_hardware[10];
    char m_auxiliary[30];
    char m_auxiliary2[30];
};

class CHBJobGPSBase : public CHBSWDLJobBase {
public:
    CHBJobGPSBase();
    CHBJobGPSBase(CHBSWDLDataObject *dataObject);
    virtual ~CHBJobGPSBase();
    void operator delete(void *object) __asm__("FUN_0807e414");
    virtual void execute() __asm__("FUN_08fa29c8");
    virtual int isThreadRunning();
    virtual int sendData(const CHBString &data);
    virtual int scanProgress(unsigned *progress);
    virtual int isFinished();

protected:
    void init(CHBSWDLDataObject *dataObject, const CHBString &driver, int error) __asm__("FUN_08fa1ee0");
    void release() __asm__("FUN_08fa1c84");
    int isOpened() __asm__("FUN_08fa2238");
    int isBusy() __asm__("FUN_08fa22b0");
    int close() __asm__("FUN_08fa231c");
    int read(void *buffer, int size) __asm__("FUN_08fa240c");
    int isControlOnly() __asm__("FUN_08fa24e0");
    int devctl(int command, void *buffer, int size, int *info) __asm__("FUN_08fa2510");
    int getGpsHwSwVersions(CGpsVersions *versions) __asm__("FUN_08fa25f8");
    int open(CGpsVersions *versions) __asm__("FUN_08fa2874");
    int getStatus(char *status, int size) __asm__("FUN_08fa2cac");

    CGSwdlIODeviceQNX *m_driver;
    CHBString m_driverName;
    CHBJobGPSBase *m_instance;
    CGpsVersions m_versions;
    int m_initialized;
    float m_scale;
    unsigned m_length;
    CHBString m_fileName;
    int m_error;
};

class CHBJobGPSUpdate : public CHBJobGPSBase {
public:
    CHBJobGPSUpdate(CHBSWDLDataObject *dataObject);
    virtual ~CHBJobGPSUpdate();
    virtual int sendData(const CHBString &data) __asm__("FUN_08fa1514");
    virtual int scanProgress(unsigned *progress) __asm__("FUN_08fa1634");
    virtual int isFinished();
    virtual int interpreter(unsigned *progress) __asm__("FUN_08fa1794");

private:
    enum { Idle, Running, Active, Finished, Failed };

    int m_updateState;
    int m_updateError;
};

#endif
