/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN22CPersistencyFileHeaderC1Ev=0x08518d78 _ZN22CPersistencyFileHeaderD1Ev=0x08518dc8 _ZN26CPersistencyDataSetStreamsC1ERK23CPersistencyInterfaceId=0x0851aa28 _ZN26CPersistencyDataSetStreamsD1Ev=0x0851a650 sprintf=0x0804bf58 __udivsi3_i4=0x0804a33c _ZN7CHBListI21CPersistencyFileIOJobEixEi=0x0851b67c */
#include "CPersistencyFileIO.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CPersistencyInterfaceId sInterfaceId __asm__("d_09cdf5d0");
extern const char sSlash[] __asm__("s_0954be28");
extern const char sReadProfileData[] __asm__("s_0954c484");
extern const char sProfileFile[] __asm__("s_0954c4b0");
extern const char sUnderscore[] __asm__("s_0954c4c8");
extern const char sProfileNumber[] __asm__("s_0954c4cc");
extern const char sReadGeneralData[] __asm__("s_0954c4d0");
extern const char sGeneralFile[] __asm__("s_0954c4e4");
extern const char sNewFileRequired[] __asm__("s_0954c4fc");
extern const char sRequired[] __asm__("s_0954c520");
extern const char sRemovedAfterClose[] __asm__("s_0954c538");
extern const char sNotRemovedAfterClose[] __asm__("s_0954c558");
extern const char sNotRemoved[] __asm__("s_0954c57c");
extern const char sReadFile[] __asm__("s_0954c594");
extern const char sHeaderFailed[] __asm__("s_0954c5c8");
extern const char sDataSetsFailed[] __asm__("s_0954c5f4");
extern const char sQueueSize[] __asm__("s_0954c60c");
extern const char sCheckingPointer[] __asm__("s_0954c63c");
extern const char sCheckingName[] __asm__("s_0954c660");
extern const char sRoleNameMismatch[] __asm__("s_0954c684");
extern const char sWantedButRead[] __asm__("s_0954c6ac");

extern "C" int sprintf(char *text, const char *fmt, ...);
int close(int fd) __asm__("FUN_0804d12c");
int unlink(const char *path) __asm__("FUN_08049c04");
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");
void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

static inline int isRead(int result)
{
    return result;
}

int CPersistencyFileIO::readProfileData(CHBByteStream &normal, CHBByteStream &early, const CHBString &roleName,
                                        const unsigned char &profile)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sReadProfileData, roleName.c_str(), profile);
    CHBString fileName(sProfileFile);
    fileName.append(roleName);
    fileName.append(sUnderscore);
    char number[8];
    sprintf(number, sProfileNumber, profile);
    fileName.append(number);
    int normalRead = 0;
    int earlyRead = 0;
    if (m_normalPath != m_earlyPath && m_earlyFiles.indexOf(fileName.c_str()) != -1)
        earlyRead = readFile(early, roleName, fileName, 1);
    if (m_normalFiles.indexOf(fileName.c_str()) != -1)
        normalRead = readFile(normal, roleName, fileName, 0);
    return isRead(normalRead) || isRead(earlyRead);
}

int CPersistencyFileIO::readGeneralData(CHBByteStream &normal, CHBByteStream &early, const CHBString &roleName)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sReadGeneralData);
    CHBString fileName(sGeneralFile);
    fileName.append(roleName);
    int normalRead = 0;
    int earlyRead = 0;
    if (m_normalPath != m_earlyPath && m_earlyFiles.indexOf(fileName.c_str()) != -1)
        earlyRead = readFile(early, roleName, fileName, 1);
    if (m_normalFiles.indexOf(fileName.c_str()) != -1)
        normalRead = readFile(normal, roleName, fileName, 0);
    return isRead(normalRead) || isRead(earlyRead);
}

int CPersistencyFileIO::isNewFileRequired(const CHBString &name, int size, int early)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sNewFileRequired, name.c_str());
    unsigned used = m_normalFiles.usedSize();
    unsigned limit = m_normalLimit;
    CHBString path(m_normalPath);
    int fileSize;
    if (early == 1) {
        path = m_earlyPath;
        limit = m_earlyLimit;
        used = m_earlyFiles.usedSize();
        fileSize = m_earlyFiles.sizeOf(name.c_str());
    } else {
        fileSize = m_normalFiles.sizeOf(name.c_str());
    }
    if (limit == 0)
        return 1;
    path.append(sSlash);
    path.append(name);
    unsigned factor = 200;
    if (m_fillPercentage >= 1 && m_fillPercentage <= 100)
        factor = 10000u / m_fillPercentage;
    if (used + size > limit * 102400 / factor && (unsigned)(fileSize + size) > (unsigned)m_newFileLimit * 1024) {
        trace.info(sRequired);
        return 1;
    }
    return 0;
}

void CPersistencyFileIO::closeAndRemove(int fd, const CHBString &path, const CHBString &name)
{
    CHBTrace trace(&tiFileIO);
    CHBString file(path);
    close(fd);
    file.append(sSlash);
    file.append(name);
    if (unlink(file.c_str()) == 0) {
        if (trace.isEnabled(32))
            traceNotice(&trace, sRemovedAfterClose, file.c_str());
        if (path == m_earlyPath)
            m_earlyFiles.remove(name.c_str());
        else
            m_normalFiles.remove(name.c_str());
    } else {
        if (trace.isEnabled(2))
            trace.critical(sNotRemovedAfterClose, file.c_str());
        hbSyslog(0, 2, sNotRemoved, file.c_str());
    }
}

int CPersistencyFileIO::readFile(CHBByteStream &data, const CHBString &roleName, const CHBString &fileName,
                                 int early)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sReadFile, fileName.c_str(), roleName.c_str(), early);
    int result = 0;
    CPersistencyFileHeader header;
    CHBString path(m_normalPath);
    if (early)
        path = m_earlyPath;
    int fd = openForReading(path, fileName, 0, 1);
    CPersistencyDataSetStreams streams(m_interfaceId);
    if (fd != -1) {
        if (!header.read(m_readBuffer.m_data, m_readBuffer.m_size)) {
            trace.error(sHeaderFailed);
            closeAndRemove(fd, path, fileName);
            return 0;
        }
        if (!streams.read(m_readBuffer.m_data, m_readBuffer.m_size)) {
            trace.error(sDataSetsFailed);
            closeAndRemove(fd, path, fileName);
            return 0;
        }
        close(fd);
    }
    CPersistencyDataSetStreams queued(sInterfaceId);
    m_mutex.lock();
    trace.info(sQueueSize, -1);
    for (int i = 0; i < m_jobs.count(); ++i) {
        CPersistencyFileIOJob &job = m_jobs[i];
        trace.info(sCheckingPointer, job.m_fileName);
        if (job.m_fileName) {
            trace.info(sCheckingName, job.m_fileName->c_str());
            if (job.m_type == 1 && *job.m_fileName == fileName) {
                if (early)
                    queued = job.m_file.earlyData();
                else
                    queued = job.m_file.normalData();
                if (queued.count()) {
                    header = job.m_file.header();
                    if (streams.count()) {
                        void *entry = queued.first();
                        CHBByteStream part;
                        while (entry) {
                            unsigned short id = queued.setId(entry);
                            part = queued.stream(entry);
                            entry = queued.next(entry);
                            streams.add(id, part);
                        }
                    } else {
                        streams = queued;
                    }
                    queued.clear();
                }
            }
        }
    }
    m_mutex.unlock();
    if (streams.count())
        streams.write(data);
    if (roleName.length() == 0 || roleName == header.roleName()) {
        result = 1;
    } else {
        trace.error(sRoleNameMismatch);
        trace.error(sWantedButRead, roleName.c_str(), header.roleName().c_str());
    }
    return result;
}
