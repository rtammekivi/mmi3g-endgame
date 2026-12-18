/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN12ErrorCodeMsgC1Ei=0x08064fe4 _ZN12ErrorCodeMsgD1Ev=0x080653ba _ZN14TemperatureMsgC1ERK15MldrTemperature=0x08064f28 _ZN14TemperatureMsgD1Ev=0x080653ac _ZN12DriveInfoMsgC1ERK13MldrDriveInfo=0x08064d68 _ZN12DriveInfoMsgD1Ev=0x08065390 _ZN11DiscInfoMsgC1ERK12MldrDiscInfo=0x08064e6c _ZN11DiscInfoMsgD1Ev=0x0806539e _ZN11SlotInfoMsgC1ERK12MldrSlotInfo=0x08065090 _ZN11SlotInfoMsgD1Ev=0x08065366 _ZN13DiscStatusMsgC1Ei=0x08065154 _ZN13DiscStatusMsgD1Ev=0x08065382 _ZN13DoorStatusMsgC1Ei=0x080652ac _ZN13DoorStatusMsgD1Ev=0x08065358 _ZN19MechanicalStatusMsgC1Ei=0x08065200 _ZN19MechanicalStatusMsgD1Ev=0x08065374 */
#include "CHBTrace.h"

const char *name0806da60(int key) __asm__("FUN_0806da60");
const char *name0806db04(int key) __asm__("FUN_0806db04");
const char *name0806dbac(int key) __asm__("FUN_0806dbac");
const char *name0806dc14(int key) __asm__("FUN_0806dc14");
const char *name0806dc8c(int key) __asm__("FUN_0806dc8c");
const char *name0806dd04(int key) __asm__("FUN_0806dd04");
const char *name0806dd9c(int key) __asm__("FUN_0806dd9c");

struct MldrSlotInfo {
    unsigned char count;
    unsigned char current;
    int status[10];
};

struct MldrDiscInfo {
    int type;
    char pad[2];
    char bca[188];
};

struct MldrDriveInfo {
    unsigned char slots;
    int id;
    char vendorId[9];
    char productId[17];
    char productVersion[5];
    char vendorSpecific[21];
    char vendorSpecificAdditional[128];
};

struct MldrTemperature {
    int status;
    int value;
    int highest;
    int lowest;
};

struct ErrorCodeMsg {
    ErrorCodeMsg(int v);
    ~ErrorCodeMsg();
    void post() __asm__("FUN_08065714");
    char m_0[4];
};

struct TemperatureMsg {
    TemperatureMsg(const MldrTemperature & v);
    ~TemperatureMsg();
    void post() __asm__("FUN_08065888");
    char m_0[16];
};

struct DriveInfoMsg {
    DriveInfoMsg(const MldrDriveInfo & v);
    ~DriveInfoMsg();
    void post() __asm__("FUN_08065a44");
    char m_0[188];
};

struct DiscInfoMsg {
    DiscInfoMsg(const MldrDiscInfo & v);
    ~DiscInfoMsg();
    void post() __asm__("FUN_08065c2c");
    char m_0[196];
};

struct SlotInfoMsg {
    SlotInfoMsg(const MldrSlotInfo & v);
    ~SlotInfoMsg();
    void post() __asm__("FUN_08065dd8");
    char m_0[44];
};

struct DiscStatusMsg {
    DiscStatusMsg(int v);
    ~DiscStatusMsg();
    void post() __asm__("FUN_08065f98");
    char m_0[4];
};

struct DoorStatusMsg {
    DoorStatusMsg(int v);
    ~DoorStatusMsg();
    void post() __asm__("FUN_08066100");
    char m_0[4];
};

struct MechanicalStatusMsg {
    MechanicalStatusMsg(int v);
    ~MechanicalStatusMsg();
    void post() __asm__("FUN_08066268");
    char m_0[4];
};

extern const CHBTraceInfo traceNotifyErrorCode __asm__("d_08080a6c");
extern const CHBTraceInfo traceNotifyTemperature __asm__("d_08080a78");
extern const CHBTraceInfo traceNotifyDriveInfo __asm__("d_08080a84");
extern const CHBTraceInfo traceNotifyDiscInfo __asm__("d_08080a90");
extern const CHBTraceInfo traceNotifySlotInfo __asm__("d_08080a9c");
extern const CHBTraceInfo traceNotifyDiscStatus __asm__("d_08080aa8");
extern const CHBTraceInfo traceNotifyDoorStatus __asm__("d_08080ab4");
extern const CHBTraceInfo traceNotifyMechanicalStatus __asm__("d_08080ac0");

int notifyErrorCodeChanged(void *handle, int code) __asm__("FUN_08065734");
int notifyTemperatureInfoChanged(void *handle, const MldrTemperature *t) __asm__("FUN_080658a8");
int notifyDriveInfoChanged(void *handle, const MldrDriveInfo *d) __asm__("FUN_08065a64");
int notifyDiscInfoChanged(void *handle, const MldrDiscInfo *d) __asm__("FUN_08065c4c");
int notifySlotInfoChanged(void *handle, const MldrSlotInfo *s) __asm__("FUN_08065df8");
int notifyDiscStatusChanged(void *handle, int status) __asm__("FUN_08065fb8");
int notifyDoorStatusChanged(void *handle, int status) __asm__("FUN_08066120");
int notifyMechanicalStatusChanged(void *handle, int status) __asm__("FUN_08066288");

int notifyErrorCodeChanged(void *handle, int code)
{
    CHBTrace trace(&traceNotifyErrorCode);
    trace.info("<--Notification from DLL-->");
    trace.info("Callback function: notify_error_code_changed()");
    trace.info("-  Error code: %s", name0806dd04(code));
    ErrorCodeMsg msg(code);
    msg.post();
    return 0;
}

int notifyTemperatureInfoChanged(void *handle, const MldrTemperature *t)
{
    int ret = 0;
    CHBTrace trace(&traceNotifyTemperature);
    trace.info("<--Notification from DLL-->");
    trace.info("Callback function: notify_temperature_info_changed()");
    if (t) {
        TemperatureMsg msg(*t);
        msg.post();
        trace.info("-  Temperature status : %s", name0806dd9c(t->status));
        trace.info("-  Current temperature: %d", t->value);
        trace.info("-  Highest temperature: %d", t->highest);
        trace.info("-  Lowest temperature : %d", t->lowest);
    } else {
        trace.error("-  Error: null pointer!");
        ret = -1;
    }
    return ret;
}

int notifyDriveInfoChanged(void *handle, const MldrDriveInfo *d)
{
    int ret = 0;
    CHBTrace trace(&traceNotifyDriveInfo);
    trace.info("<--Notification from DLL-->");
    trace.info("Callback function: notify_drive_info_changed()");
    if (d) {
        DriveInfoMsg msg(*d);
        msg.post();
        trace.info("-  Number of slots            : %d", d->slots);
        trace.info("-  Drive id                   : %d", d->id);
        trace.info("-  Vendor id                  : %s", d->vendorId);
        trace.info("-  Product id                 : %s", d->productId);
        trace.info("-  Product version            : %s", d->productVersion);
        trace.info("-  Vendor specific            : %s", d->vendorSpecific);
        trace.info("-  Vendor specific additional : %s", d->vendorSpecificAdditional);
    } else {
        trace.error("-  Error: null pointer!");
        ret = -1;
    }
    return ret;
}

int notifyDiscInfoChanged(void *handle, const MldrDiscInfo *d)
{
    int ret = 0;
    CHBTrace trace(&traceNotifyDiscInfo);
    trace.info("<--Notification from DLL-->");
    trace.info("Callback function: notify_disc_info_changed()");
    if (d) {
        DiscInfoMsg msg(*d);
        msg.post();
        trace.info("-  Disc type: %s", name0806dc8c(d->type));
        trace.info("-  BCA code: %s", d->bca);
    } else {
        trace.error("-  Error: null pointer!");
        ret = -1;
    }
    return ret;
}

int notifySlotInfoChanged(void *handle, const MldrSlotInfo *s)
{
    int ret = 0;
    CHBTrace trace(&traceNotifySlotInfo);
    trace.info("<--Notification from DLL-->");
    trace.info("Callback function: notify_slot_info_changed()");
    if (s) {
        trace.info("-  Number of slots: %d", s->count);
        trace.info("-  Current slot: %d", s->current);
        for (unsigned i = 0; i < 10; i++)
            trace.info("-  Slot %d status: %s", i + 1, name0806dc14(s->status[i]));
        SlotInfoMsg msg(*s);
        msg.post();
    } else {
        trace.error("-  Error: null pointer!");
        ret = -1;
    }
    return ret;
}

int notifyDiscStatusChanged(void *handle, int status)
{
    CHBTrace trace(&traceNotifyDiscStatus);
    trace.info("<--Notification from DLL-->");
    trace.info("Callback function: notify_disc_status_changed()");
    trace.info("-  Disc status: %s", name0806db04(status));
    DiscStatusMsg msg(status);
    msg.post();
    return 0;
}

int notifyDoorStatusChanged(void *handle, int status)
{
    CHBTrace trace(&traceNotifyDoorStatus);
    trace.info("<--Notification from DLL-->");
    trace.info("Callback function: notify_door_status_changed()");
    trace.info("-  Door status: %s", name0806dbac(status));
    DoorStatusMsg msg(status);
    msg.post();
    return 0;
}

int notifyMechanicalStatusChanged(void *handle, int status)
{
    CHBTrace trace(&traceNotifyMechanicalStatus);
    trace.info("<--Notification from DLL-->");
    trace.info("Callback function: notify_mechanical_status_changed()");
    trace.info("-  Mechanical status: %s", name0806da60(status));
    MechanicalStatusMsg msg(status);
    msg.post();
    return 0;
}
