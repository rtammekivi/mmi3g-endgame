/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: open=0x0804cc5c close=0x0804d12c read=0x0804af98 write=0x0804a72c lseek=0x0804a17c tell=0x0804aae4 lseek64=0x0804cc24 mkdir=0x0804d110 unlink=0x0804b1e4 _ZN9CNTMTrailC1Ev=0x0820ccf0 _ZN10CTrailTextC1EPKvt=0x08e9d2bc _ZGVZ9trailPathvE4path=0x09b0dcb0 _ZZ9trailPathvE4path=0x09b0dcb8 */
#include "CNTMTrail.h"
#include "navTrace.h"

extern "C" {
int formatText(char *text, const char *format, ...) __asm__("FUN_08e85900");
int open(const char *path, int flags, ...);
int close(int file);
int read(int file, void *buffer, unsigned size);
int write(int file, const void *buffer, unsigned size);
long lseek(int file, long offset, int whence);
long tell(int file);
long long lseek64(int file, long long offset, int whence);
int mkdir(const char *path, int mode);
int unlink(const char *path);
}

struct SNavPaths {
    int m_0[3];
    const char *m_trails;
};

extern SNavPaths navPaths __asm__("d_09874a68");
extern const int trailVersion __asm__("d_0941da54");
extern char trailTrace[] __asm__("d_09b0dae8");
extern char trailErrorTrace[] __asm__("d_09b0dad8");
extern const char s_filePath[] __asm__("s_0941da58");
extern const char s_directory[] __asm__("s_0941da64");
extern const char s_openFailed[] __asm__("s_0941da68");
extern const char s_metaInfo[] __asm__("s_0941daa8");
extern const char s_wayPoints[] __asm__("s_0941dab0");
extern const char s_removeInvalid[] __asm__("s_0941dab8");
extern const char s_removeNotLocked[] __asm__("s_0941dae0");
extern const char s_removeFailed[] __asm__("s_0941db08");
extern const char s_removeNotReleased[] __asm__("s_0941db24");
extern const char s_versionInvalid[] __asm__("s_0941db4c");
extern const char s_appendEmpty[] __asm__("s_0941db78");
extern const char s_appendInvalid[] __asm__("s_0941dbbc");
extern const char s_appendNotLocked[] __asm__("s_0941dbec");
extern const char s_appendVersion[] __asm__("s_0941dc1c");
extern const char s_appendNotReleased[] __asm__("s_0941dc4c");
extern const char s_retrieveInvalid[] __asm__("s_0941dc7c");
extern const char s_retrieveNotLocked[] __asm__("s_0941dcac");
extern const char s_retrieveVersion[] __asm__("s_0941dce0");
extern const char s_retrieveNotReleased[] __asm__("s_0941dd10");

CNTMTrail::CNTMTrail() : m_id(0), m_wayPointCount(0), m_versionChecked(0), m_mutex(CNavMutex::unlocked())
{
    m_mutex.create();
}

int CNTMTrail::openFile(const char *extension, int flags) const
{
    char path[260];
    char directory[260];
    formatText(path, s_filePath, trailPath(), m_id, extension);
    formatText(directory, s_directory, trailPath());
    int file = open(path, flags, 0600);
    if (file < 0) {
        mkdir(directory, flags);
        file = open(path, flags, 0600);
        if (file < 0)
            navTrace(trailTrace, s_openFailed, path, directory);
    }
    return file;
}

int CNTMTrail::create(const CTrailMetaInfo &info)
{
    if (m_id && m_mutex.acquire() == 0) {
        bool written = false;
        int file = openFile(s_wayPoints, 0x311);
        if (file >= 0) {
            written = write(file, &trailVersion, sizeof trailVersion) == sizeof trailVersion;
            close(file);
        }
        m_versionChecked = written;
        m_wayPointCount = 0;
        if (m_mutex.release() == 0 && written)
            return writeMetaInfo(info);
    }
    return false;
}

int CNTMTrail::removeFile(const char *extension) const
{
    char path[260];
    formatText(path, s_filePath, trailPath(), m_id, extension);
    return unlink(path);
}

bool CNTMTrail::remove()
{
    if (!m_id) {
        navTrace(trailTrace, s_removeInvalid);
        return false;
    }
    if (m_mutex.acquire() != 0) {
        navTrace(trailTrace, s_removeNotLocked);
        return false;
    }
    bool metaInfoRemoved = removeFile(s_metaInfo) == 0;
    bool wayPointsRemoved = removeFile(s_wayPoints) == 0;
    bool removed = false;
    if (metaInfoRemoved && wayPointsRemoved)
        removed = true;
    m_id = 0;
    m_wayPointCount = 0;
    m_versionChecked = 0;
    if (!removed)
        navTrace(trailTrace, s_removeFailed);
    if (m_mutex.release() != 0) {
        navTrace(trailTrace, s_removeNotReleased);
        return false;
    }
    return removed;
}

int CNTMTrail::readFile(int file, void *buffer, unsigned size, long long offset) const
{
    int count = 0;
    if (lseek64(file, offset, 0) != -1)
        count = read(file, buffer, size);
    return count;
}

bool CNTMTrail::checkVersion()
{
    if (m_versionChecked)
        return true;
    if (!m_id) {
        navTrace(trailTrace, s_versionInvalid);
        return false;
    }
    int file = openFile(s_wayPoints, 2);
    if (file < 0)
        return false;
    int version;
    bool matches = false;
    if (readFile(file, &version, sizeof version, 0) == sizeof version && version == 0)
        matches = true;
    close(file);
    m_versionChecked = matches;
    return matches;
}

unsigned CNTMTrail::wayPointCount()
{
    if (m_id) {
        if (m_wayPointCount)
            return m_wayPointCount;
        if (m_mutex.acquire() == 0) {
            if (checkVersion()) {
                int file = openFile(s_wayPoints, 2);
                if (file >= 0) {
                    lseek(file, 0, 2);
                    int size = tell(file) - sizeof trailVersion;
                    if (size >= 0)
                        m_wayPointCount = size / sizeof(SWayPoint);
                    close(file);
                }
            }
        }
        if (m_mutex.release() == 0)
            return m_wayPointCount;
    }
    return 0;
}

bool CNTMTrail::appendWayPoints(const SWayPoints *points)
{
    if (!points->m_count) {
        navTrace(trailErrorTrace, s_appendEmpty);
        return true;
    }
    if (!m_id) {
        navTrace(trailTrace, s_appendInvalid);
        return false;
    }
    if (m_mutex.acquire() != 0) {
        navTrace(trailTrace, s_appendNotLocked);
        return false;
    }
    bool appended;
    if (checkVersion()) {
        appended = false;
        int file = openFile(s_wayPoints, 0x19);
        if (file >= 0) {
            int size = points->m_count * sizeof(SWayPoint);
            appended = size == write(file, points->m_points, size);
            if (appended && m_wayPointCount)
                m_wayPointCount += points->m_count;
            close(file);
        }
    } else {
        navTrace(trailTrace, s_appendVersion);
        appended = false;
    }
    if (m_mutex.release() != 0) {
        navTrace(trailTrace, s_appendNotReleased);
        appended = false;
    }
    return appended;
}

bool CNTMTrail::retrieveWayPoints(unsigned first, SWayPoints *points)
{
    int file;
    if (!m_id) {
        navTrace(trailTrace, s_retrieveInvalid);
        return false;
    }
    if (m_mutex.acquire() != 0) {
        navTrace(trailTrace, s_retrieveNotLocked);
        return false;
    }
    int size = 0;
    if (checkVersion()) {
        file = openFile(s_wayPoints, 2);
        if (file >= 0) {
            size = readFile(file, points->m_points, sizeof points->m_points,
                            (unsigned long long)first * sizeof(SWayPoint) + sizeof trailVersion);
            points->m_count = size / (int)sizeof(SWayPoint);
            close(file);
        }
    } else {
        navTrace(trailTrace, s_retrieveVersion);
        return false;
    }
    if (m_mutex.release() != 0) {
        navTrace(trailTrace, s_retrieveNotReleased);
        return false;
    }
    return size > 0;
}

const char *trailPath()
{
    static const char *path = navPaths.m_trails;
    return path;
}
