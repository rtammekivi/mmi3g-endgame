/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CErrorEnvironmentC1Ei=0x08c7aa24 _ZN17CErrorEnvironmentD1Ev=0x08c7aa60 _ZN9CCharListC1Ev=0x0835cd10 _ZN9CCharListD1Ev=0x0835cd58 _ZN8CHddTextC1ERKS_=0x085399f0 _ZN8CHddTextD1Ev=0x085399a8 */
#include "CHBTrace.h"

class CErrorEnvironment {
public:
    CErrorEnvironment(int size);
    ~CErrorEnvironment();
    int write(const unsigned char *data, int size, int offset) __asm__("FUN_08c7ab14");

private:
    void *m_data;
};

class CCharList {
public:
    CCharList();
    ~CCharList();
    void append(const char &value) __asm__("FUN_0832bf24");

private:
    int m_data[4];
};

class CHddText {
public:
    CHddText(const CHddText &other);
    ~CHddText();
    unsigned length() const { return m_length; }
    const char *data() const __asm__("FUN_0807d964");
    char at(unsigned index) const { return data()[index]; }

private:
    int m_0[4];
    unsigned m_length;
    int m_20[2];
};

class CDiagHddErrorMemory {
public:
    void setStatus(int code, const int &status, const CErrorEnvironment &environment) __asm__("FUN_08589080");

private:
    int m_data[7];
};

class CDiagHddConsumer {
private:
    int m_data[4];
};

class CHddManagerProxy {
public:
    void unsubscribe(CDiagHddConsumer *consumer) __asm__("FUN_0852bd58");
    int modelState() const { return m_modelState; }
    int serialState() const { return m_serialState; }
    int firmwareState() const { return m_firmwareState; }
    const CHddText &model() const { return m_model; }
    const CHddText &serial() const { return m_serial; }
    const CHddText &firmware() const { return m_firmware; }
    int driveState() const { return m_driveState; }

private:
    int m_0[129];
    int m_modelState;
    int m_serialState;
    int m_firmwareState;
    int m_528[34];
    CHddText m_model;
    CHddText m_serial;
    CHddText m_firmware;
    int m_748;
    int m_driveState;
};

class CDiagPersistenceProxy {
public:
    void requestWrite(int area, unsigned key, int flags, const CCharList &values) __asm__("FUN_08719c9c");
};

struct CHddManagerEvent {
    int m_data[6];
    int m_result;
    unsigned m_updateID;
};

class CPDiagHdd {
public:
    void processHddManagerEvent(const CHddManagerEvent &event) __asm__("FUN_085e4350");

private:
    int m_data[36];
    CDiagHddErrorMemory m_errorMemory;
    int m_172[27];
    CDiagHddConsumer m_hddConsumer;
    int m_296[41];
    unsigned short m_driveStateRequested;
    CHddManagerProxy *m_hddManager;
    int m_468;
    CDiagPersistenceProxy *m_persistence;
};

enum { RESULT_OK = 512, RESULT_BUSY = 517, VALUE_VALID = 2, DRIVE_STATE_GOOD = 1, MAXIMUM_REQUESTS = 3 };
enum { ERROR_CODE_DRIVE = 3, ENVIRONMENT_DEVICE_ERROR = 107, STATUS_FAILED = 1 };
enum { KEY_MODEL = 0x20662, KEY_SERIAL = 0x20663, KEY_FIRMWARE = 0x20664 };

const unsigned UPDATE_MODEL = 0x80000009;
const unsigned UPDATE_SERIAL = 0x8000000a;
const unsigned UPDATE_FIRMWARE = 0x8000000b;
const unsigned UPDATE_DRIVE_STATE = 0x8000000f;

extern const CHBTraceInfo traceHddManagerEvent __asm__("d_09ce1ec4");
extern const char sEvent[] __asm__("s_09594574");
extern const char sDeviceError[] __asm__("s_09594590");
extern const char sBusy[] __asm__("s_095945a8");
extern const char sRequestError[] __asm__("s_095945b8");

void CPDiagHdd::processHddManagerEvent(const CHddManagerEvent &event)
{
    CHBTrace trace(&traceHddManagerEvent);
    int status = 0;
    CErrorEnvironment environment(3);
    unsigned char data[3];
    CCharList values;
    if (event.m_updateID == UPDATE_DRIVE_STATE) {
        trace.info(sEvent, event.m_updateID);
        switch (event.m_result) {
        case RESULT_OK: {
            unsigned char code = m_hddManager->driveState();
            trace.info(sDeviceError, code);
            data[0] = ENVIRONMENT_DEVICE_ERROR;
            data[1] = 0;
            data[2] = code;
            environment.write(data, 3, 0);
            if (code != DRIVE_STATE_GOOD)
                status = STATUS_FAILED;
            break;
        }
        case RESULT_BUSY:
            trace.info(sBusy);
            if (m_driveStateRequested++ > MAXIMUM_REQUESTS) {
                status = STATUS_FAILED;
                m_driveStateRequested = 0;
            }
            break;
        default:
            trace.info(sRequestError);
            break;
        }
        if (m_driveStateRequested == 0) {
            m_errorMemory.setStatus(ERROR_CODE_DRIVE, status, environment);
            m_hddManager->unsubscribe(&m_hddConsumer);
        }
    }
    if (event.m_updateID == UPDATE_MODEL) {
        int state = m_hddManager->modelState();
        CHddText text(m_hddManager->model());
        if (state == VALUE_VALID) {
            for (unsigned i = 0; i < text.length(); i++)
                values.append(text.at(i));
            m_persistence->requestWrite(0, KEY_MODEL, 0, values);
        }
    }
    if (event.m_updateID == UPDATE_SERIAL) {
        int state = m_hddManager->serialState();
        CHddText text(m_hddManager->serial());
        if (state == VALUE_VALID) {
            for (unsigned i = 0; i < text.length(); i++)
                values.append(text.at(i));
            m_persistence->requestWrite(0, KEY_SERIAL, 0, values);
        }
    }
    if (event.m_updateID == UPDATE_FIRMWARE) {
        int state = m_hddManager->firmwareState();
        CHddText text(m_hddManager->firmware());
        if (state == VALUE_VALID) {
            for (unsigned i = 0; i < text.length(); i++)
                values.append(text.at(i));
            m_persistence->requestWrite(0, KEY_FIRMWARE, 0, values);
        }
    }
}
