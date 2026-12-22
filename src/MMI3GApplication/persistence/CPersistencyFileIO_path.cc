/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 __sdivsi3_i4=0x08048e3c */
#include "CPersistencyFileIO.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CHBTraceInfo tiMedium __asm__("d_09cdf558");
extern const char sEmpty[] __asm__("s_0954b7a0");
extern const char sTestFileSystem[] __asm__("s_0954b7a4");
extern const char sStillNotReady[] __asm__("s_0954b7b8");
extern const char sReadOnlyFailed[] __asm__("s_0954b7f0");
extern const char sNoMountPoint[] __asm__("s_0954b828");
extern const char sChangePath[] __asm__("s_0954b90c");
extern const char sGetcwd[] __asm__("s_0954b91c");
extern const char sChdir[] __asm__("s_0954b93c");
extern const char sMkdir[] __asm__("s_0954b968");
extern const char sMkdirFailed[] __asm__("s_0954b994");
extern const char sChdirFailed[] __asm__("s_0954b9c8");
extern const char sChdirUnexpected[] __asm__("s_0954b9fc");
extern const char sGetFreeStorage[] __asm__("s_0954bc10");
extern const char sTestMountPoint[] __asm__("s_0954bc24");
extern const char sMountPointFailed[] __asm__("s_0954bc50");

void hbSleep(int ms) __asm__("FUN_08080784");
int *getErrnoPtr() __asm__("FUN_0804acc0") __attribute__((const));
char *getcwd(char *path, unsigned size) __asm__("FUN_0804bdec");
int chdir(const char *path) __asm__("FUN_0804aa3c");
int mkdir(const char *path, int mode) __asm__("FUN_0804d110");
int access(const char *path, int mode) __asm__("FUN_0804c620");
const char *strerror(int error) __asm__("FUN_080491bc");

#define errno (*getErrnoPtr())

enum {
    ENOENT = 2,
    EEXIST = 17
};

int CPersistencyFileIO::waitForPath(const char *path, int mode)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sTestFileSystem);
    int retries = 1000 / m_retryDelay;
    for (int i = 0; i < retries; ++i) {
        if (testMountPoint(path, mode) == 1)
            return 1;
        trace.info(sStillNotReady, path);
        hbSleep(m_retryDelay);
    }
    trace.error(sReadOnlyFailed, path);
    return 0;
}

int CPersistencyFileIO::waitForMedium(const CPersistencyFileIOJob &job)
{
    CHBTrace trace(&tiMedium);
    CHBString path(sEmpty);
    if (!job.m_normalData)
        path = m_earlyPath;
    else
        path = m_normalPath;
    int retries = 1000 / m_retryDelay;
    for (int i = 0; i < retries; ++i) {
        if (testMountPoint(path.c_str(), 2) == 1)
            return 1;
        hbSleep(m_retryDelay);
    }
    trace.error(sNoMountPoint, path.c_str());
    return 0;
}

int CPersistencyFileIO::changePath(const CHBString &path)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sChangePath);
    int changed = 0;
    char directory[1024];
    getcwd(directory, sizeof(directory));
    trace.info(sGetcwd, directory);
    int result = chdir(path.c_str());
    trace.info(sChdir, path.c_str(), result, errno, ENOENT);
    if (result == -1) {
        int error = errno;
        if (error == ENOENT) {
            result = mkdir(path.c_str(), 0744);
            trace.info(sMkdir, path.c_str(), result, errno, EEXIST, ENOENT);
            if (result == -1) {
                trace.error(sMkdirFailed, path.c_str(), errno);
            } else {
                result = chdir(path.c_str());
                trace.info(sChdir, path.c_str(), result, errno, ENOENT);
                if (result == -1)
                    trace.error(sChdirFailed, path.c_str(), errno);
                else
                    changed = 1;
            }
        } else {
            trace.error(sChdirUnexpected, path.c_str(), error);
        }
    }
    return changed;
}

int CPersistencyFileIO::getFreeStorage(int early, int &free)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sGetFreeStorage);
    int used;
    int limit;
    if (early) {
        used = m_earlyFiles.usedSize();
        limit = m_earlyLimit;
    } else {
        used = m_normalFiles.usedSize();
        limit = m_normalLimit;
    }
    limit *= 1024;
    if (limit != used) {
        free = limit - used;
        return 1;
    }
    return 0;
}

int CPersistencyFileIO::testMountPoint(const char *path, int mode)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sTestMountPoint, path);
    if (access(path, mode) == -1) {
        trace.error(sMountPointFailed, -1, strerror(-1));
        return 0;
    }
    return 1;
}
