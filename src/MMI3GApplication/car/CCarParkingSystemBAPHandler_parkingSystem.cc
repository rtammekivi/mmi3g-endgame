/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CVMValueD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceParkingSystem __asm__("d_09cfeec8");
extern const char sParkingRecord[] __asm__("s_0967b0fc");
extern const char sParkingOperationState[] __asm__("s_0967b134");
extern const char sParkingDisplay[] __asm__("s_0967b158");
extern const char sParkingWait[] __asm__("s_0967b180");
extern const char sParkingVisOff[] __asm__("s_0967b1f0");
extern const char sParkingOnlyAps[] __asm__("s_0967b240");
extern const char sParkingWarning[] __asm__("s_0967b26c");
extern const char sParkingNoSwitch[] __asm__("s_0967b2a8");
extern const char sParkingMode[] __asm__("s_0967b2e0");
extern const char sParkingErrorData[] __asm__("s_0967b354");
extern const char sParkingNoData[] __asm__("s_0967b390");
extern const char sParkingError[] __asm__("s_0967b3d4");

extern unsigned char rvcFlags __asm__("d_09a3bb5c");
extern int rvcState __asm__("d_09a3bb68");

class CVMValue {
public:
    ~CVMValue();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool getBytes(unsigned char *buf, int len) const;

    int m_4[3];
    int m_type;
    int m_20;
};

CVMValue errorValue(const void *element) __asm__("FUN_08409f6c");

struct SParkSteps {
    int a;
    int b;
    int c;
    int d;
};

class CCarParkingSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void setParkingMode(const int &mode);
    virtual void setByte6(unsigned char v);
    virtual void setByte7(unsigned char v);
    virtual void setByte8(unsigned char v);
    virtual void setByte9(unsigned char v);
    virtual void setFlag10(int on);
    virtual void v11();
    virtual void v12();
    virtual void setFlag13(int on);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void setRvc(const int &state);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void setRvcOff(const int &state);
    virtual void setRvcPopup(const int &state);

    char pad4[156];
    SParkSteps front;
    SParkSteps rear;
};

int resolveParking(int handle) __asm__("FUN_091e44b6");
char *resolveParkingLink(int handle) __asm__("FUN_091e44ca");
int propByte(const void *element) __asm__("FUN_0809d03c");
int stepOf(const unsigned char &value, const unsigned char &maxStep) __asm__("FUN_0886f7bc");
void notifyParkingSink(CCarParkingSink *sink, int id) __asm__("FUN_0915d290");
int setLinkMode(char *link, int mode) __asm__("FUN_0886e9ac");
int setLinkRange(char *link, int a, int b) __asm__("FUN_08c5c738");

class CCarParkingSystemBAPHandler {
public:
    void processStatusParkingSystem(int pos, int error) __asm__("FUN_08871258");
    void handleBapParkingSystemCapabilities(int pos) __asm__("FUN_0886fdfc");
    int lookupParkingCode(unsigned char *bits, unsigned char e) __asm__("FUN_0886f81c");
    int isRvcBusy() __asm__("FUN_0886eea0");
    void syncRvcDim() __asm__("FUN_0886f854");
    void syncChime() __asm__("FUN_088703b0");
    void pushLevel(int v) __asm__("FUN_08870958");

    int pad[4];
    CCarParkingSink *sink;
    int pad1;
    int handle;
    int pad2;
    int statusReceived;
    int ready;
    int active;
    int pad3;
    unsigned char bits[4];
};

static inline int isPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

static inline int isEither(int pos, int a, int b)
{
    return pos == a || pos == b;
}

void CCarParkingSystemBAPHandler::processStatusParkingSystem(int pos, int error)
{
    CHBTrace trace(&traceParkingSystem);
    if (error == 0) {
        char *obj = (char *)resolveParking(handle);
        trace.info(sParkingRecord, pos);
        statusReceived = 1;
        unsigned char e = propByte(obj + 0x1f0);
        lookupParkingCode(bits, e);
        if (sink) {
            handleBapParkingSystemCapabilities(pos);
            if (isPos(pos, 1)) {
                if ((unsigned char)propByte(obj + 0x1f0) && rvcState) {
                    trace.info(sParkingOperationState);
                    rvcState = 0;
                    sink->setRvcOff(rvcState);
                    sink->setRvc(rvcState);
                    syncRvcDim();
                    rvcFlags &= ~2;
                    active = 0;
                }
            }
            if (isPos(pos, 5)) {
                unsigned char v = propByte(obj + 0x250);
                sink->setByte6(v);
            }
            if (isPos(pos, 6)) {
                unsigned char v = propByte(obj + 0x268);
                sink->setByte8(v);
            }
            if (isPos(pos, 7)) {
                unsigned char v = propByte(obj + 0x280);
                sink->setByte7(v);
            }
            if (isPos(pos, 8)) {
                unsigned char v = propByte(obj + 0x298);
                sink->setByte9(v);
            }
            if (isPos(pos, 9) || isEither(pos, 10, 11) || pos == 12) {
                SParkSteps *s = &sink->front;
                s->a = stepOf(propByte(obj + 0x2b0), 6);
                s->b = stepOf(propByte(obj + 0x2c8), 8);
                s->c = stepOf(propByte(obj + 0x2e0), 8);
                s->d = stepOf(propByte(obj + 0x2f8), 6);
                notifyParkingSink(sink, 0xc0000007);
            }
            if (isPos(pos, 13) || isEither(pos, 14, 15) || pos == 16) {
                SParkSteps *s = &sink->rear;
                s->a = stepOf(propByte(obj + 0x310), 4);
                s->b = stepOf(propByte(obj + 0x328), 11);
                s->c = stepOf(propByte(obj + 0x340), 11);
                s->d = stepOf(propByte(obj + 0x358), 4);
                notifyParkingSink(sink, 0xc0000008);
            }
            if (isPos(pos, 19)) {
                int v = propByte(obj + 0x3a0) & 1;
                sink->setFlag13(v);
            }
            if ((unsigned int)(pos + 1) <= 3 && isRvcBusy())
                pushLevel(0);
            unsigned char aps = propByte(obj + 0x1f0);
            if (!aps) {
                if (pos == 20) {
                    trace.info(sParkingDisplay, 0x35e);
                    syncChime();
                }
                if (isPos(pos, 18)) {
                    char *rec = (char *)resolveParking(handle);
                    if (propByte(rec + 0x388) == 1) {
                        rvcFlags |= 2;
                        if ((rvcFlags & 1) || !ready) {
                            rvcState = aps;
                            switch (propByte(rec + 0x3b8)) {
                            case 1:
                                rvcState = 1;
                                break;
                            case 2:
                                rvcState = 2;
                                break;
                            case 3:
                                rvcState = 3;
                                break;
                            }
                            sink->setRvc(rvcState);
                            syncRvcDim();
                            if (!ready)
                                sink->setRvcPopup(rvcState);
                        } else {
                            trace.info(sParkingWait, rvcFlags, statusReceived);
                        }
                    } else if (propByte(rec + 0x388) == 0) {
                        int busy = isRvcBusy();
                        if (!busy) {
                            if (trace.isEnabled(64))
                                trace.debug(sParkingVisOff, propByte(rec + 0x3b8), pos);
                            if (rvcState)
                                sink->setRvcOff(rvcState);
                            rvcState = busy;
                            sink->setRvc(rvcState);
                            syncRvcDim();
                            rvcFlags &= ~2;
                            active = busy;
                        } else {
                            trace.info(sParkingOnlyAps);
                        }
                    } else {
                        trace.info(sParkingWarning, pos);
                    }
                }
            } else {
                if (!rvcState) {
                    sink->setRvc(rvcState);
                    syncRvcDim();
                }
                trace.info(sParkingNoSwitch);
            }
            if (isPos(pos, 21)) {
                if (!isRvcBusy()) {
                    int mode = 0;
                    switch (propByte(obj + 0x3d0)) {
                    case 1:
                        mode = 1;
                        break;
                    case 2:
                        mode = 2;
                        break;
                    case 3:
                        mode = 3;
                        break;
                    }
                    trace.info(sParkingMode, mode);
                    if (mode == 3) {
                        setLinkMode(resolveParkingLink(handle), 2);
                        setLinkRange(resolveParkingLink(handle), 0, 8);
                    }
                    sink->setParkingMode(mode);
                }
            }
            if (isPos(pos, 22)) {
                int v = propByte(obj + 0x3e8) & 1;
                sink->setFlag10(v);
            }
        }
    } else {
        char *obj = (char *)resolveParking(handle);
        const CVMValue &value = errorValue(obj);
        unsigned char buf[2] = { 0, 0 };
        if (value.m_type == 2) {
            value.getBytes(buf, 2);
            if (buf[1] == 1)
                statusReceived = 1;
            trace.info(sParkingErrorData, buf[0], buf[1]);
        } else {
            trace.info(sParkingNoData);
        }
        trace.warning(sParkingError, pos);
    }
}
