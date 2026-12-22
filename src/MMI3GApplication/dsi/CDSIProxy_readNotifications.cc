/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN20CDSINotificationListC1Ev=0x08099b5c */
#include "CHBString.h"
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);

extern const CHBTraceInfo s_notificationTrace __asm__("d_09cf6064");
extern const char s_noText[] __asm__("d_095d4fa4");
extern const char s_zeroId[] __asm__("s_095d4fa8");
extern const char s_requestResponse[] __asm__("s_095d4fd0");
extern const char s_errorId[] __asm__("s_095d5014");
extern const char s_selftest[] __asm__("s_095d504c");
extern const char s_unknownId[] __asm__("s_095d50b0");
extern int s_channelState __asm__("d_09cf5e04");
int waitForState(int *state) __asm__("FUN_086fb6d4");
void setState(int *state, int value) __asm__("FUN_086fb7b4");
void clearState(int *state) __asm__("FUN_086fb854");

struct CDSIReader;
void readInt(CDSIReader &reader, int &value) __asm__("FUN_086fcf34");
void readShort(CDSIReader &reader, short &value) __asm__("FUN_086fcf04");

struct CDSINotification;

class CDSINotificationList {
public:
    CDSINotificationList();
    void append(CDSINotification *const &notification) __asm__("FUN_0806dfe8");
    int m_0[4];
};

class CDSIProxy {
public:
    virtual void v0();
    virtual void v1();
    virtual void setNotifications(CDSINotificationList *notifications, int isOn);
    void readNotifications(CDSIReader &reader, int isOn) __asm__("FUN_086fdf04");
    CDSINotification *notification(short id) __asm__("FUN_086fcfe8");
    const char *interfaceName() __asm__("FUN_086fcfd8");
};

void CDSIProxy::readNotifications(CDSIReader &reader, int isOn)
{
    CHBTrace trace(&s_notificationTrace);
    int count;
    readInt(reader, count);
    if (waitForState(&s_channelState) != -1)
        return;
    CHBString text(s_noText);
    if (count == 0)
        return;
    if (count < 0) {
        setState(&s_channelState, 10);
        return;
    }
    CDSINotificationList *notifications = new CDSINotificationList;
    for (int i = 0; i < count; i++) {
        short id;
        readShort(reader, id);
        if (waitForState(&s_channelState) != -1)
            return;
        switch (id) {
        case 0:
            trace.info(s_zeroId, id);
            break;
        case -1:
            trace.info(s_requestResponse, id);
            break;
        case 999:
            trace.info(s_errorId, id);
            break;
        case 9999:
            trace.info(s_selftest, id);
            break;
        default: {
            CDSINotification *item = notification(id);
            if (waitForState(&s_channelState) != -1) {
                if (trace.isEnabled(64))
                    trace.debug(s_unknownId, interfaceName(), id);
                clearState(&s_channelState);
            } else {
                notifications->append(item);
            }
            break;
        }
        }
    }
    setNotifications(notifications, isOn);
}
