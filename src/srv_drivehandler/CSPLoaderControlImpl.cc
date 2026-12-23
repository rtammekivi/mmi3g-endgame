/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c */
#include "CHBTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned n);

extern const CHBTraceInfo traceLoaderCommands __asm__("d_08080910");
extern const CHBTraceInfo traceLoaderDoorStatus __asm__("d_080808f8");
extern const CHBTraceInfo traceLoaderSlotInfo __asm__("d_080808d4");
extern const CHBTraceInfo traceLoaderMechanicalStatus __asm__("d_080808e0");
extern const CHBTraceInfo traceLoaderDiscStatus __asm__("d_080808ec");
extern const CHBTraceInfo traceLoaderDiscInfo __asm__("d_080808bc");
extern const CHBTraceInfo traceLoaderDriveInfo __asm__("d_080808c8");
extern const CHBTraceInfo traceLoaderTemperature __asm__("d_080808a4");
extern const CHBTraceInfo traceLoaderErrorCode __asm__("d_080808b0");
extern const CHBTraceInfo traceLoaderConnection __asm__("d_08080898");

int lookup0806d160(int key) __asm__("FUN_0806d160");
int lookup0806d1f0(int key) __asm__("FUN_0806d1f0");
int lookup0806d238(int key) __asm__("FUN_0806d238");
int lookup0806d280(int key) __asm__("FUN_0806d280");
int lookup0806d310(int key) __asm__("FUN_0806d310");
int lookup0806d358(int key) __asm__("FUN_0806d358");
const char *name0806da60(int key) __asm__("FUN_0806da60");
const char *name0806db04(int key) __asm__("FUN_0806db04");
const char *name0806dbac(int key) __asm__("FUN_0806dbac");
const char *name0806dc14(int key) __asm__("FUN_0806dc14");
const char *name0806dc8c(int key) __asm__("FUN_0806dc8c");
const char *name0806dd04(int key) __asm__("FUN_0806dd04");
const char *name0806dd9c(int key) __asm__("FUN_0806dd9c");

struct MldrDiscInfo {
    int type;
    char pad[2];
    char bca[188];
};

struct MldrDriveInfo {
    unsigned char id;
    int x4;
    char vendorId[9];
    char productId[17];
    char productVersion[5];
    char vendorSpecific[21];
    char vendorSpecificAdditional[1];
};

struct MldrTemperature {
    int status;
    int value;
    int highest;
    int lowest;
};

struct MldrSlotInfo {
    int getStatus(unsigned i) const { return status[i]; }

    unsigned char count;
    unsigned char current;
    int status[10];
};

struct LoaderEvent {
    char m_0[20];
    union {
        int value;
        MldrSlotInfo slots;
        MldrDiscInfo disc;
        MldrDriveInfo drive;
        MldrTemperature temperature;
    };
};

struct LoaderTemperature {
    int status;
    int value;
};

struct DriveInfo;
void convertTemperature(LoaderTemperature *dst, const MldrTemperature *src) __asm__("FUN_0806d430");
void convertDriveInfo(DriveInfo *dst, const MldrDriveInfo *src) __asm__("FUN_0806d45c");

struct LoaderInfo {
    int mechanical;
    int disc;
    int door;
    unsigned char slotCount;
    unsigned char currentSlot;
    int slots[10];
    int discType;
    char bca[188];
    LoaderTemperature temperature;
    int errorCode;
    int changed;
};

struct DriveInfo {
    char m_0[1];
};

struct LoaderStatus {
    void notify(int mask) __asm__("FUN_08062d10");
    LoaderInfo &getInfo() { return info; }

    char m_0[108];
    LoaderInfo info;
    char m_372[4];
    DriveInfo drive;
    char m_377[379];
    int connection;
};

struct MldrSpeed;

class CPMldrWrapper {
public:
    int state() __asm__("FUN_080641a8");
    bool retract() __asm__("FUN_080641e0");
    bool eject() __asm__("FUN_08064268");
    bool load() __asm__("FUN_080642f0");
    bool selectSlot(const unsigned char &slot) __asm__("FUN_08064378");
    bool ejectSlot(const unsigned char &slot) __asm__("FUN_0806440c");
    bool closeDoor() __asm__("FUN_080644a0");
    bool setDriveAccess(const int &access) __asm__("FUN_08064528");
    bool setDriveSpeed(const MldrSpeed &req) __asm__("FUN_080645c8");
};

struct HandlerSlot {
    char m_0[16];
};

struct HandlerSlot318 : HandlerSlot { void release() __asm__("FUN_08060db0"); };
struct HandlerSlot328 : HandlerSlot { void release() __asm__("FUN_08060dcc"); };
struct HandlerSlot338 : HandlerSlot { void release() __asm__("FUN_08060de8"); };
struct HandlerSlot348 : HandlerSlot { void release() __asm__("FUN_08060e04"); };
struct HandlerSlot358 : HandlerSlot { void release() __asm__("FUN_08060e58"); };
struct HandlerSlot368 : HandlerSlot { void release() __asm__("FUN_08060e20"); };
struct HandlerSlot378 { void release() __asm__("FUN_08060e3c"); int m_0; };
struct HandlerSlot388 : HandlerSlot { void release() __asm__("FUN_08060e74"); };
struct HandlerSlot398 : HandlerSlot { void release() __asm__("FUN_08060e90"); };

int hbThreadJoin(unsigned short id) __asm__("FUN_08059ea8");

struct CSPLoaderDrive {
    char m_0[12];
    HandlerSlot388 m_388;
    HandlerSlot398 m_398;
    unsigned short m_threadId;
    CPMldrWrapper *m_wrapper;
};

class CSPLoaderControlImpl {
public:
    void stop() __asm__("FUN_08060eb8");
    void processEventDoorStatus(const LoaderEvent &ev) __asm__("FUN_08061358");
    void processEventSlotInfo(const LoaderEvent &ev) __asm__("FUN_08061400");
    void processEventMechanicalStatus(const LoaderEvent &ev) __asm__("FUN_08061508");
    void processEventDiscStatus(const LoaderEvent &ev) __asm__("FUN_080615b0");
    void processEventDiscInfo(const LoaderEvent &ev) __asm__("FUN_08061658");
    void processEventDriveInfo(const LoaderEvent &ev) __asm__("FUN_08061724");
    void processEventTemperature(const LoaderEvent &ev) __asm__("FUN_08061818");
    void processEventErrorCode(const LoaderEvent &ev) __asm__("FUN_080618f0");
    void processEventConnection(const LoaderEvent &ev) __asm__("FUN_08061994");
    void retract() __asm__("FUN_08060fcc");
    void eject() __asm__("FUN_08061038");
    void load() __asm__("FUN_080610a4");
    void selectSlot(const unsigned char &slot) __asm__("FUN_08061110");
    void ejectSlot(const unsigned char &slot) __asm__("FUN_08061188");
    void closeDoor() __asm__("FUN_08061200");
    void setDriveAccess(const int &access) __asm__("FUN_0806126c");
    void setDriveSpeed(const MldrSpeed &req) __asm__("FUN_080612e0");

    char m_0[20];
    LoaderStatus m_status;
    char m_780[12];
    HandlerSlot318 m_318;
    HandlerSlot328 m_328;
    HandlerSlot338 m_338;
    HandlerSlot348 m_348;
    HandlerSlot358 m_358;
    HandlerSlot368 m_368;
    HandlerSlot378 m_378;
    CSPLoaderDrive m_drive;
};

void CSPLoaderControlImpl::stop()
{
    CHBTrace trace(&traceLoaderCommands);
    trace.info("-->Stop");
    m_318.release();
    m_328.release();
    m_338.release();
    m_348.release();
    m_368.release();
    m_378.release();
    m_358.release();
    m_drive.m_388.release();
    m_drive.m_398.release();
    if (hbThreadJoin(m_drive.m_threadId) != 1)
        trace.error("CHBThread::join  returned with error");
}

void CSPLoaderControlImpl::retract()
{
    CHBTrace trace(&traceLoaderCommands);
    trace.info("-->Retract");
    if (m_drive.m_wrapper->state())
        m_drive.m_wrapper->retract();
}

void CSPLoaderControlImpl::eject()
{
    CHBTrace trace(&traceLoaderCommands);
    trace.info("-->Eject");
    if (m_drive.m_wrapper->state())
        m_drive.m_wrapper->eject();
}

void CSPLoaderControlImpl::load()
{
    CHBTrace trace(&traceLoaderCommands);
    trace.info("-->Load");
    if (m_drive.m_wrapper->state())
        m_drive.m_wrapper->load();
}

void CSPLoaderControlImpl::selectSlot(const unsigned char &slot)
{
    CHBTrace trace(&traceLoaderCommands);
    trace.info("-->SelectSlot(%d)", slot);
    if (m_drive.m_wrapper->state())
        m_drive.m_wrapper->selectSlot(slot);
}

void CSPLoaderControlImpl::ejectSlot(const unsigned char &slot)
{
    CHBTrace trace(&traceLoaderCommands);
    trace.info("-->EjectSlot(%d)", slot);
    if (m_drive.m_wrapper->state())
        m_drive.m_wrapper->ejectSlot(slot);
}

void CSPLoaderControlImpl::closeDoor()
{
    CHBTrace trace(&traceLoaderCommands);
    trace.info("-->CloseDoor");
    if (m_drive.m_wrapper->state())
        m_drive.m_wrapper->closeDoor();
}

void CSPLoaderControlImpl::setDriveAccess(const int &access)
{
    CHBTrace trace(&traceLoaderCommands);
    trace.info("-->SetDriveAccess");
    if (m_drive.m_wrapper->state())
        m_drive.m_wrapper->setDriveAccess(access);
}

void CSPLoaderControlImpl::setDriveSpeed(const MldrSpeed &req)
{
    CHBTrace trace(&traceLoaderCommands);
    trace.info("-->SetDriveSpeed");
    if (m_drive.m_wrapper->state())
        m_drive.m_wrapper->setDriveSpeed(req);
}

void CSPLoaderControlImpl::processEventDoorStatus(const LoaderEvent &ev)
{
    CHBTrace trace(&traceLoaderDoorStatus);
    LoaderStatus &status = m_status;
    trace.info("<--Event from polling thread-->");
    trace.info("Door status changed");
    trace.info("-  Door status: %s", name0806dbac(ev.value));
    LoaderInfo &info = status.info;
    info.door = lookup0806d1f0(ev.value);
    info.changed = 2;
    status.notify(0xc0000000);
}

void CSPLoaderControlImpl::processEventSlotInfo(const LoaderEvent &ev)
{
    CHBTrace trace(&traceLoaderSlotInfo);
    trace.info("<--Event from polling thread-->");
    trace.info("Slot info changed");
    const MldrSlotInfo &slots = ev.slots;
    const unsigned char &current = slots.current;
    trace.info("-  Number of slots: %d", slots.count);
    trace.info("-  Current slot: %d", current);
    for (unsigned i = 0; i < 10; i++)
        trace.info("-  Slot %d status: %s", i + 1, name0806dc14(slots.getStatus(i)));
    LoaderStatus &status = m_status;
    LoaderInfo &info = status.getInfo();
    info.currentSlot = current;
    info.slotCount = slots.count;
    for (unsigned i = 0; i < 10; i++)
        status.getInfo().slots[i] = lookup0806d238(slots.status[i]);
    status.getInfo().changed = 8;
    status.notify(0xc0000000);
}

void CSPLoaderControlImpl::processEventMechanicalStatus(const LoaderEvent &ev)
{
    CHBTrace trace(&traceLoaderMechanicalStatus);
    LoaderStatus &status = m_status;
    trace.info("<--Event from polling thread-->");
    trace.info("Mechanical status changed");
    trace.info("-  Mechanical status: %s", name0806da60(ev.value));
    LoaderInfo &info = status.info;
    info.mechanical = lookup0806d358(ev.value);
    info.changed = 1;
    status.notify(0xc0000000);
}

void CSPLoaderControlImpl::processEventDiscStatus(const LoaderEvent &ev)
{
    CHBTrace trace(&traceLoaderDiscStatus);
    LoaderStatus &status = m_status;
    trace.info("<--Event from polling thread-->");
    trace.info("Disc status changed");
    trace.info("-  Disc status: %s", name0806db04(ev.value));
    LoaderInfo &info = status.info;
    info.disc = lookup0806d310(ev.value);
    info.changed = 4;
    status.notify(0xc0000000);
}

void CSPLoaderControlImpl::processEventDiscInfo(const LoaderEvent &ev)
{
    CHBTrace trace(&traceLoaderDiscInfo);
    LoaderStatus &status = m_status;
    const char *bca = ev.disc.bca;
    trace.info("<--Event from polling thread-->");
    trace.info("Disc info changed");
    trace.info("-  Disc type: %s", name0806dc8c(ev.disc.type));
    trace.info("-  BCA code: %s", bca);
    LoaderInfo &info = status.info;
    info.discType = lookup0806d160(ev.disc.type);
    memcpy(info.bca, bca, sizeof(info.bca));
    info.changed = 16;
    status.notify(0xc0000000);
}

void CSPLoaderControlImpl::processEventDriveInfo(const LoaderEvent &ev)
{
    CHBTrace trace(&traceLoaderDriveInfo);
    LoaderStatus &status = m_status;
    trace.info("<--Event from polling thread-->");
    trace.info("Drive info changed");
    const MldrDriveInfo &d = ev.drive;
    trace.info("-  Drive id: %d", (unsigned char)d.x4);
    trace.info("-  Number of slots: %d", d.id);
    trace.info("-  Vendor id: %s", d.vendorId);
    trace.info("-  Vendor specific: %s", d.vendorSpecific);
    trace.info("-  Vendor specific additional: %s", d.vendorSpecificAdditional);
    trace.info("-  Product id: %s", d.productId);
    trace.info("-  Product version: %s", d.productVersion);
    convertDriveInfo(&status.drive, &d);
    status.notify(0xc0000001);
}

void CSPLoaderControlImpl::processEventTemperature(const LoaderEvent &ev)
{
    LoaderStatus &status = m_status;
    CHBTrace trace(&traceLoaderTemperature);
    trace.info("<--Event from polling thread-->");
    trace.info("Temperature info changed");
    const MldrTemperature &t = ev.temperature;
    trace.info("-  Temperature status: %s", name0806dd9c(t.status));
    trace.info("-  Temperature value: %d", t.value);
    trace.info("-  Highest temperature: %d", t.highest);
    trace.info("-  Lowest temperature: %d", t.lowest);
    LoaderInfo &info = status.info;
    convertTemperature(&info.temperature, &t);
    info.changed = 32;
    status.notify(0xc0000000);
}

void CSPLoaderControlImpl::processEventErrorCode(const LoaderEvent &ev)
{
    CHBTrace trace(&traceLoaderErrorCode);
    LoaderStatus &status = m_status;
    trace.info("<--Event from polling thread-->");
    trace.info("Error code changed");
    trace.info("-  Error code: %s", name0806dd04(ev.value));
    LoaderInfo &info = status.info;
    info.errorCode = lookup0806d280(ev.value);
    info.changed = 64;
    status.notify(0xc0000000);
}

void CSPLoaderControlImpl::processEventConnection(const LoaderEvent &ev)
{
    CHBTrace trace(&traceLoaderConnection);
    LoaderStatus &status = m_status;
    trace.info("<--Event from polling thread-->");
    trace.info("Connection status changed");
    trace.info("-  Connection status: %d", ev.value);
    status.connection = ev.value;
    status.notify(0xc0000002);
}
