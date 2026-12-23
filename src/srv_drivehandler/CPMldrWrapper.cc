/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN12MldrSettingsC1Ev=0x08063dfc _ZN9CHBStringD1Ev=0x0804fd4c _ZdlPv=0x08054dcc _ZTV13CPMldrWrapper=0x08079544 _ZN13CPMldrWrapperD1Ev=0x08064148 _ZN13CPMldrWrapperD0Ev=0x080640dc _ZN13CPMldrWrapperC1Ev=0x08063e14 _ZZN13CPMldrWrapper8instanceEvE8instance=0x0808091c _ZGVZN13CPMldrWrapper8instanceEvE8instance=0x08080890 __tcf_0=0x08060c54 */
#include "CHBTrace.h"
#include "CHBString.h"

extern "C" {
void *dlopen(const char *path, int mode);
void *dlsym(void *handle, const char *name);
int dlclose(void *handle);
char *dlerror();
}

int lookup0806d3a0(int key) __asm__("FUN_0806d3a0");
int lookup0806d3e8(int key) __asm__("FUN_0806d3e8");
const char *name0806dc8c(int key) __asm__("FUN_0806dc8c");
const char *name0806de24(int key) __asm__("FUN_0806de24");
const char *name0806de7c(int key) __asm__("FUN_0806de7c");

extern const CHBTraceInfo traceMldrCtor __asm__("d_08080a3c");
extern const CHBString noText __asm__("d_08080614");
extern const CHBTraceInfo traceMldrDtor __asm__("d_08080a30");
extern const CHBTraceInfo traceMldrShutdown __asm__("d_08080a0c");
extern const CHBTraceInfo traceMldrState __asm__("d_08080a00");
extern const CHBTraceInfo traceMldrRetract __asm__("d_080809f4");
extern const CHBTraceInfo traceMldrEject __asm__("d_080809e8");
extern const CHBTraceInfo traceMldrLoad __asm__("d_080809dc");
extern const CHBTraceInfo traceMldrSelectSlot __asm__("d_080809d0");
extern const CHBTraceInfo traceMldrEjectSlot __asm__("d_080809c4");
extern const CHBTraceInfo traceMldrCloseDoor __asm__("d_080809b8");
extern const CHBTraceInfo traceMldrDriveAccess __asm__("d_080809ac");
extern const CHBTraceInfo traceMldrDriveSpeed __asm__("d_080809a0");
extern const CHBTraceInfo traceMldrPoll __asm__("d_08080994");
extern const CHBTraceInfo traceMldrInit __asm__("d_08080a18");
extern const CHBTraceInfo traceMldrConfigure __asm__("d_08080a24");

struct MldrConfig {
    unsigned char mode;
    int mask;
    int x8;
    int idx;
    unsigned char thread;
    int x14;
    int flags;
    int pad[6];
};

struct MldrSpeed {
    int medium;
    int speed;
};

struct MldrSpeedArg {
    int speed;
    int pad[12];
};

struct MldrSettings {
    MldrSettings();

    CHBString path;
    unsigned char mode;
    int allFlags;
    int arg;
};

struct MldrVersion {
    unsigned short major;
    unsigned short minor;
    char date[32];
    char time[32];
};

class CPMldrWrapper {
public:
    CPMldrWrapper();
    virtual ~CPMldrWrapper();

    static CPMldrWrapper *instance() __asm__("FUN_08060c70");
    void configure(const MldrSettings &settings) __asm__("FUN_08063e9c");
    bool checkVersion() __asm__("FUN_08063ef8");
    int openDll() __asm__("FUN_08064908");

    bool shutdown() __asm__("FUN_08063fd8");
    int state() __asm__("FUN_080641a8");
    bool retract() __asm__("FUN_080641e0");
    bool eject() __asm__("FUN_08064268");
    bool load() __asm__("FUN_080642f0");
    bool selectSlot(const unsigned char &slot) __asm__("FUN_08064378");
    bool ejectSlot(const unsigned char &slot) __asm__("FUN_0806440c");
    bool closeDoor() __asm__("FUN_080644a0");
    bool setDriveAccess(const int &access) __asm__("FUN_08064528");
    bool setDriveSpeed(const MldrSpeed &req) __asm__("FUN_080645c8");
    bool pollDrive() __asm__("FUN_080646ac");
    bool open() __asm__("FUN_08064738");
    bool init() __asm__("FUN_080647a8");

    int m_state;
    void *m_drvHandle;
    void *m_funcHandle;
    int (*m_initDll)(void **handle, MldrConfig *cfg, int arg);
    int (*m_shutdown)(void *handle);
    int (*m_getVersionInfo)(void *handle, MldrVersion *version);
    int (*m_eject)(void *handle);
    int (*m_retract)(void *handle);
    int (*m_load)(void *handle);
    int (*m_selectSlot)(void *handle, signed char slot);
    int (*m_ejectSlot)(void *handle, signed char slot);
    int (*m_closeDoor)(void *handle);
    int (*m_driveAccessSet)(void *handle, int on);
    int (*m_driveSpeedSet)(void *handle, int medium, MldrSpeedArg *speed);
    int (*m_pollDrive)(void *handle);
    MldrSettings m_settings;
};

CPMldrWrapper::CPMldrWrapper()
    : m_state(0), m_drvHandle(0), m_funcHandle(0), m_initDll(0), m_shutdown(0), m_getVersionInfo(0), m_eject(0),
      m_retract(0), m_load(0), m_selectSlot(0), m_ejectSlot(0), m_closeDoor(0), m_driveAccessSet(0),
      m_driveSpeedSet(0), m_pollDrive(0)
{
    CHBTrace trace(&traceMldrCtor);
    m_settings.mode = 0;
    m_settings.path = noText;
    m_settings.allFlags = 0;
    m_settings.arg = 0;
}

CPMldrWrapper::~CPMldrWrapper()
{
    CHBTrace trace(&traceMldrDtor);
    trace.info("Destructor of CPMldrWrapper called!");
    shutdown();
}

bool CPMldrWrapper::shutdown()
{
    CHBTrace trace(&traceMldrShutdown);
    bool ok = true;
    if (m_state == 1) {
        m_state = 0;
        if (m_funcHandle) {
            if (m_shutdown) {
                trace.info("Calling DLL function mldr_shutdown");
                int err = m_shutdown(m_funcHandle);
                if (err) {
                    trace.warning("mldr_shutdown returned error %d", err);
                    ok = false;
                }
            } else {
                trace.error("Error: handle mFptrShutdown not initialized");
                ok = false;
            }
        } else {
            trace.error("Error: handle mFuncHandle not initialized");
            ok = false;
        }
        if (m_drvHandle) {
            trace.info("Closing the DLL");
            if (dlclose(m_drvHandle)) {
                trace.error("Error: dlclose failed!");
                ok = false;
            }
        } else {
            trace.error("Error: handle mDrvHandle not initialized");
            ok = false;
        }
        m_drvHandle = 0;
        m_funcHandle = 0;
        m_initDll = 0;
        m_shutdown = 0;
        m_getVersionInfo = 0;
        m_eject = 0;
        m_retract = 0;
        m_load = 0;
        m_selectSlot = 0;
        m_ejectSlot = 0;
        m_closeDoor = 0;
        m_driveAccessSet = 0;
        m_driveSpeedSet = 0;
        m_pollDrive = 0;
    }
    return ok;
}

int CPMldrWrapper::state()
{
    CHBTrace trace(&traceMldrState);
    return m_state;
}

bool CPMldrWrapper::retract()
{
    CHBTrace trace(&traceMldrRetract);
    bool ok = true;
    trace.info("Calling DLL function mldr_retract");
    if (m_funcHandle && m_retract) {
        int err = m_retract(m_funcHandle);
        if (err) {
            trace.warning("mldr_retract returned error %d", err);
            ok = false;
        }
    } else {
        trace.error("Error: handle not initialized");
        ok = false;
    }
    return ok;
}

bool CPMldrWrapper::eject()
{
    CHBTrace trace(&traceMldrEject);
    bool ok = true;
    trace.info("Calling DLL function mldr_eject");
    if (m_funcHandle && m_eject) {
        int err = m_eject(m_funcHandle);
        if (err) {
            trace.warning("mldr_eject returned error %d", err);
            ok = false;
        }
    } else {
        trace.error("Error: handle not initialized");
        ok = false;
    }
    return ok;
}

bool CPMldrWrapper::load()
{
    CHBTrace trace(&traceMldrLoad);
    bool ok = true;
    trace.info("Calling DLL function mldr_load");
    if (m_funcHandle && m_load) {
        int err = m_load(m_funcHandle);
        if (err) {
            trace.warning("mldr_load returned error %d", err);
            ok = false;
        }
    } else {
        trace.error("Error: handle not initialized");
        ok = false;
    }
    return ok;
}

bool CPMldrWrapper::selectSlot(const unsigned char &slot)
{
    CHBTrace trace(&traceMldrSelectSlot);
    bool ok = true;
    trace.info("Calling DLL function mldr_select_slot(%d)", slot);
    if (m_funcHandle && m_selectSlot) {
        int err = m_selectSlot(m_funcHandle, slot);
        if (err) {
            trace.warning("mldr_select_slot returned error %d", err);
            ok = false;
        }
    } else {
        trace.error("Error: handle not initialized");
        ok = false;
    }
    return ok;
}

bool CPMldrWrapper::ejectSlot(const unsigned char &slot)
{
    CHBTrace trace(&traceMldrEjectSlot);
    bool ok = true;
    trace.info("Calling DLL function mldr_eject_slot(%d)", slot);
    if (m_funcHandle && m_ejectSlot) {
        int err = m_ejectSlot(m_funcHandle, slot);
        if (err) {
            trace.warning("mldr_eject_slot returned error %d", err);
            ok = false;
        }
    } else {
        trace.error("Error: handle not initialized");
        ok = false;
    }
    return ok;
}

bool CPMldrWrapper::closeDoor()
{
    CHBTrace trace(&traceMldrCloseDoor);
    bool ok = true;
    trace.info("Calling DLL function mldr_close_door");
    if (m_funcHandle && m_closeDoor) {
        int err = m_closeDoor(m_funcHandle);
        if (err) {
            trace.warning("mldr_close_door returned error %d", err);
            ok = false;
        }
    } else {
        trace.error("Error: handle not initialized");
        ok = false;
    }
    return ok;
}

bool CPMldrWrapper::setDriveAccess(const int &access)
{
    CHBTrace trace(&traceMldrDriveAccess);
    bool ok = true;
    int on = access == 1;
    trace.info("Calling DLL function mldr_driveaccess_set(%s)", name0806de24(on));
    if (m_funcHandle && m_driveAccessSet) {
        int err = m_driveAccessSet(m_funcHandle, on);
        if (err) {
            trace.warning("mldr_driveaccess_set returned error %d", err);
            ok = false;
        }
    } else {
        trace.error("Error: handle not initialized");
        ok = false;
    }
    return ok;
}

bool CPMldrWrapper::setDriveSpeed(const MldrSpeed &req)
{
    CHBTrace trace(&traceMldrDriveSpeed);
    bool ok = true;
    int medium;
    if (req.medium == 1 || req.medium == 2) {
        medium = req.medium;
    } else {
        medium = 2;
        trace.warning("Not supported disc type passed as parameter. Disc type set to HBDRV_MEDIUM_CD");
    }
    MldrSpeedArg speed;
    speed.speed = lookup0806d3a0(req.speed);
    int type = lookup0806d3e8(medium);
    trace.info("Calling DLL function mldr_drivespeed_set(%s,%s)", name0806dc8c(type), name0806de7c(speed.speed));
    if (m_funcHandle && m_driveSpeedSet) {
        int err = m_driveSpeedSet(m_funcHandle, type, &speed);
        if (err) {
            trace.warning("mldr_drivespeed_set returned error %d", err);
            ok = false;
        }
    } else {
        trace.error("Error: handle not initialized");
        ok = false;
    }
    return ok;
}

bool CPMldrWrapper::pollDrive()
{
    CHBTrace trace(&traceMldrPoll);
    bool ok = true;
    if (m_pollDrive && m_funcHandle) {
        trace.info("Calling DLL function mldr_poll_drive()");
        int err = m_pollDrive(m_funcHandle);
        if (err) {
            trace.warning("mldr_poll_drive returned error %d", err);
            ok = false;
        }
    } else {
        trace.error("Error: handle not initialized");
        ok = false;
    }
    return ok;
}

bool CPMldrWrapper::open()
{
    CHBTrace trace(&traceMldrInit);
    bool ok = true;
    m_drvHandle = dlopen(m_settings.path.c_str(), 2);
    if (!m_drvHandle) {
        ok = false;
        trace.warning("dlopen failed (error %s)", dlerror());
    }
    return ok;
}

bool CPMldrWrapper::init()
{
    int err = 0;
    CHBTrace trace(&traceMldrInit);
    bool ok = true;
    if (m_drvHandle) {
        m_initDll = (int (*)(void **, MldrConfig *, int))dlsym(m_drvHandle, "mldr_init");
        m_shutdown = (int (*)(void *))dlsym(m_drvHandle, "mldr_shutdown");
        m_getVersionInfo = (int (*)(void *, MldrVersion *))dlsym(m_drvHandle, "mldr_get_version_info");
        m_eject = (int (*)(void *))dlsym(m_drvHandle, "mldr_eject");
        m_retract = (int (*)(void *))dlsym(m_drvHandle, "mldr_retract");
        m_load = (int (*)(void *))dlsym(m_drvHandle, "mldr_load");
        m_selectSlot = (int (*)(void *, signed char))dlsym(m_drvHandle, "mldr_select_slot");
        m_ejectSlot = (int (*)(void *, signed char))dlsym(m_drvHandle, "mldr_eject_slot");
        m_closeDoor = (int (*)(void *))dlsym(m_drvHandle, "mldr_close_door");
        m_driveAccessSet = (int (*)(void *, int))dlsym(m_drvHandle, "mldr_driveaccess_set");
        m_driveSpeedSet = (int (*)(void *, int, MldrSpeedArg *))dlsym(m_drvHandle, "mldr_drivespeed_set");
        m_pollDrive = (int (*)(void *))dlsym(m_drvHandle, "mldr_poll_drive");
        MldrConfig cfg;
        cfg.mode = m_settings.mode;
        cfg.x8 = 1;
        cfg.idx = 0;
        cfg.thread = 0;
        cfg.x14 = 0;
        cfg.mask = -1;
        if (m_settings.allFlags)
            cfg.flags = 0x2ffffff;
        else
            cfg.flags = 0;
        if (m_initDll) {
            err = m_initDll(&m_funcHandle, &cfg, m_settings.arg);
            if (err) {
                trace.warning("mldr_init returned error %d", err);
                ok = false;
            }
        } else {
            trace.error("Error: handle mFptrInitDll not initialized");
            ok = false;
        }
    } else {
        trace.error("Error: handle mDrvHandle not initialized");
        ok = false;
    }
    return ok;
}

CPMldrWrapper *CPMldrWrapper::instance()
{
    static CPMldrWrapper instance;
    return &instance;
}

void CPMldrWrapper::configure(const MldrSettings &settings)
{
    CHBTrace trace(&traceMldrConfigure);
    m_settings.mode = settings.mode;
    m_settings.path = settings.path;
    m_settings.allFlags = settings.allFlags;
    m_settings.arg = settings.arg;
}

bool CPMldrWrapper::checkVersion()
{
    bool ok = true;
    CHBTrace trace(&traceMldrInit);
    if (m_funcHandle) {
        if (m_getVersionInfo) {
            MldrVersion version;
            int err = m_getVersionInfo(m_funcHandle, &version);
            if (err == 0) {
                trace.info("DLL version: %d.%d %s %s", version.major, version.minor, version.date, version.time);
                if (version.major < 1 || version.minor < 64) {
                    trace.error("Not compatible version of DLL! Version %d.%d or later is required.", 1, 64);
                    ok = false;
                }
            } else {
                trace.warning("mldr_get_version_info returned error %d", err);
                ok = false;
            }
        } else {
            trace.error("Error: handle mFptrGetVersionInfo not initialized");
            ok = false;
        }
    } else {
        trace.error("Error: handle mFuncHandle not initialized");
        ok = false;
    }
    return ok;
}

int CPMldrWrapper::openDll()
{
    int ret;
    CHBTrace trace(&traceMldrInit);
    if (m_state == 0) {
        if (open()) {
            if (init()) {
                trace.info("DLL initialized successfully!");
                m_state = 1;
                if (checkVersion()) {
                    trace.info("DLL version OK!");
                    ret = 0;
                } else {
                    trace.error("Wrong DLL version!");
                    ret = 3;
                }
            } else {
                trace.warning("Error initializing the DLL!");
                ret = 2;
            }
        } else {
            trace.warning("Error opening DLL!");
            ret = 2;
        }
    } else {
        trace.warning("DLL already open!");
        ret = 1;
    }
    return ret;
}
