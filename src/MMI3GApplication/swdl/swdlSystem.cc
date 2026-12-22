/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_mountTrace __asm__("d_09cf5980");
extern const CHBTraceInfo s_processTrace __asm__("d_09cf595c");
extern const CHBTraceInfo s_deviceTrace __asm__("d_09ce57f0");
extern const CHBTraceInfo s_remountTrace __asm__("d_09cf5974");
extern const CHBTraceInfo s_unmountTrace __asm__("d_09cf5968");
extern const char s_forced[] __asm__("s_095cfc80");
extern const char s_notForced[] __asm__("s_095cfc84");
extern const char s_tryRemount[] __asm__("s_095cfc88");
extern const char s_tryUnmount[] __asm__("s_095cfce8");
extern const char s_remountFailed[] __asm__("s_095cfcd4");
extern const char s_unmountFailed[] __asm__("s_095cfd34");
extern const char s_readOnly[] __asm__("s_095cfc00");
extern const char s_readWrite[] __asm__("s_095cfc0c");
extern const char s_tryMount[] __asm__("s_095cfc18");
extern const char s_busy[] __asm__("s_095cfc54");
extern const char s_noReason[] __asm__("d_095cfc5c");
extern const char s_mountFailed[] __asm__("s_095cfc60");
extern const char s_mounted[] __asm__("s_095cfc70");
extern const char s_processFormat[] __asm__("s_095cfb60");
extern const char s_proc[] __asm__("s_095cfb68");
extern const char s_devctlFailed[] __asm__("s_095cfb70");
extern const char s_cannotOpen[] __asm__("s_095cd1a8");
extern const char s_arrayInfoFailed[] __asm__("s_095cd1b8");
extern const char s_emptyDevice[] __asm__("s_095cd1e0");
extern const char s_readMode[] __asm__("d_095cf338");
extern int s_unitSize __asm__("d_09a394fc");
extern int s_arraySize __asm__("d_09a394f8");

int *errnoAddress() __asm__("FUN_0804acc0");
char *strerror(int error) __asm__("FUN_080491bc");
char *strrchr(char *text, int c) __asm__("FUN_0804a550");
int sprintf(char *to, const char *format, ...) __asm__("FUN_0804bf58");
int openDevice(const char *name, int flags, int mode) __asm__("FUN_086e86f4");
int closeDevice(int fd) __asm__("FUN_086e8aac");
int sendControl(int fd, unsigned code, void *data, int size, int) __asm__("FUN_086e8bdc");
void *openStream(const char *name, const char *mode) __asm__("FUN_086e7b80");
int seekStream(void *file, int offset, int whence) __asm__("FUN_086e835c");
int tellStream(void *file) __asm__("FUN_086e8494");
char *findCharacters(const char *text, const char *set) __asm__("FUN_0804ae2c");

struct CSwdlMount {
    int mount() __asm__("FUN_086ee8b8");
    int remount(int isForced) __asm__("FUN_086ee9d4");
    int unmount(int isForced) __asm__("FUN_086eeaf8");
    const char *typeName() __asm__("FUN_086edaa4");
    CHBString m_device;
    CHBString m_directory;
    int m_isReadOnly;
    int m_c;
    CHBString m_options;
};

int mountFlags(int isReadOnly, int, int, int) __asm__("FUN_086ee880");
int mountDevice(const char *device, const char *directory, int flags, const char *type, const char *options, int size)
    __asm__("FUN_086e932c");

int CSwdlMount::mount()
{
    CHBTrace trace(&s_mountTrace);
    int flags = ::mountFlags(m_isReadOnly, 0, 0, 0);
    if (trace.isEnabled(64)) {
        const char *device = m_device.c_str();
        const char *directory = m_directory.c_str();
        const char *access = m_isReadOnly ? s_readOnly : s_readWrite;
        trace.debug(s_tryMount, device, directory, access, typeName(), flags);
    }
    int isMounted =
        mountDevice(m_device.c_str(), m_directory.c_str(), flags, typeName(), m_options.c_str(), -1) >= 0;
    if (!isMounted)
        trace.info(s_mountFailed, *errnoAddress() == 16 ? s_busy : s_noReason);
    else
        trace.info(s_mounted);
    return isMounted;
}

int CSwdlMount::remount(int isForced)
{
    CHBTrace trace(&s_remountTrace);
    int flags = ::mountFlags(m_isReadOnly, isForced, 1, 0);
    if (trace.isEnabled(64)) {
        const char *device = m_device.c_str();
        const char *directory = m_directory.c_str();
        const char *access = m_isReadOnly ? s_readOnly : s_readWrite;
        trace.debug(s_tryRemount, device, directory, access, typeName(), flags, isForced ? s_forced : s_notForced);
    }
    int isDone = mountDevice(m_device.c_str(), m_directory.c_str(), flags, typeName(), m_options.c_str(), -1) >= 0;
    if (!isDone)
        trace.info(s_remountFailed, *errnoAddress() == 16 ? s_busy : s_noReason);
    return isDone;
}

int CSwdlMount::unmount(int isForced)
{
    CHBTrace trace(&s_unmountTrace);
    int flags = ::mountFlags(m_isReadOnly, isForced, 0, 1);
    if (trace.isEnabled(64)) {
        const char *device = m_device.c_str();
        const char *directory = m_directory.c_str();
        const char *access = m_isReadOnly ? s_readOnly : s_readWrite;
        trace.debug(s_tryUnmount, device, directory, access, typeName(), flags, isForced ? s_forced : s_notForced);
    }
    int isDone = mountDevice(m_device.c_str(), m_directory.c_str(), flags, typeName(), m_options.c_str(), -1) >= 0;
    if (!isDone)
        trace.info(s_unmountFailed, *errnoAddress() == 16 ? s_busy : s_noReason);
    return isDone;
}

struct CProcessName {
    int m_0[2];
    char m_path[264];
};

char *processName(int, int process, char *name) __asm__("FUN_086ee50c");
char *processName(int, int process, char *name)
{
    CHBTrace trace(&s_processTrace);
    char path[256];
    CProcessName info;
    sprintf(path, s_processFormat, s_proc, process);
    int fd = openDevice(path, 0, 0);
    int error = sendControl(fd, 0x40100803, &info, sizeof(info), 0);
    if (error) {
        if (trace.isEnabled(64))
            trace.debug(s_devctlFailed, strerror(error));
        *errnoAddress() = error;
        closeDevice(fd);
        return 0;
    }
    strcpy(name, strrchr(info.m_path, '/') + 1);
    closeDevice(fd);
    return name;
}

struct CFlashArrayInfo {
    int m_0;
    int m_size;
    int m_unitSize;
    int m_c;
};

struct CSwdlFlashDevice {
    int readArrayInfo() __asm__("FUN_086de0d8");
    CHBString m_name;
};

int CSwdlFlashDevice::readArrayInfo()
{
    CHBTrace trace(&s_deviceTrace);
    int fd = openDevice(m_name.c_str(), 2, 0);
    if (fd < 0) {
        trace.error(s_cannotOpen, m_name.c_str());
        return 0;
    }
    CFlashArrayInfo info;
    info.m_0 = 0;
    int error = sendControl(fd, 0xc0100903, &info, sizeof(info), 0);
    if (error) {
        trace.error(s_arrayInfoFailed, error);
        return 0;
    }
    if (!info.m_size)
        trace.error(s_emptyDevice);
    s_unitSize = info.m_unitSize;
    s_arraySize = info.m_size;
    return 1;
}

struct CSwdlFileName {
    int open(const char *name, const char *mode) __asm__("FUN_086ecd08");
    void add(const CASWDLString &name, void *file) __asm__("FUN_086eccbc");
};

CASWDLString absoluteName(const char *name) __asm__("FUN_086ec2c8");

int CSwdlFileName::open(const char *name, const char *mode)
{
    CASWDLString path = absoluteName(name);
    void *file = openStream(path.c_str(), mode);
    if (!file)
        return -1;
    if (seekStream(file, 0, 2))
        return -1;
    int size = tellStream(file);
    if (size == -1)
        return -1;
    if (!findCharacters(mode, s_readMode)) {
        if (seekStream(file, 0, 0))
            return -1;
    }
    add(path, file);
    return size;
}
