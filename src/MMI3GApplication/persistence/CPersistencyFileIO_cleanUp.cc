/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN21CPersistencyFileIOJobC1Ev=0x08523200 _ZN21CPersistencyFileIOJobD1Ev=0x0851a6c0 _ZN7CHBListI21CPersistencyFileIOJobE6appendERKS0_=0x0851ecd4 */
#include "CPersistencyFileIO.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CHBString sEmptyText __asm__("d_09a6b4c0");
extern const long long sLargestSize __asm__("d_0954ce84");
extern const char sSlash[] __asm__("s_0954be28");
extern const char sCleanedUp[] __asm__("s_0954cdbc");
extern const char sJournalRemoved[] __asm__("s_0954cdd0");
extern const char sJournalNotRemoved[] __asm__("s_0954cdf8");
extern const char sWritingFailed[] __asm__("s_0954ce28");
extern const char sUnusedJournalRemoved[] __asm__("s_0954ce5c");

struct SFileInfo {
    int m_0[8];
    unsigned m_size;
    int m_36[9];
};

int unlink(const char *path) __asm__("FUN_08049c04");
int stat(const char *path, SFileInfo *info) __asm__("FUN_0804c55c");
int hbErrno() __asm__("FUN_08080a04");
const char *strerror(int error) __asm__("FUN_080491bc");

int CPersistencyFileIO::cleanUp(const CPersistencyFileIOJob &job)
{
    CHBTrace trace(&tiFileIO);
    int result = 0;
    if (m_jobs.count() == 1) {
        CHBString file;
        if (m_normalFiles.count() == 0) {
            result = 1;
        } else {
            CHBString name(sEmptyText);
            CHBString path(m_normalPath);
            SFileInfo info;
            int early = 0;
            unsigned i;
            long long smallest = sLargestSize;
            int found = -1;
            for (i = 0; i < (unsigned)m_normalFiles.count(); i++) {
                file = m_normalPath;
                file.append(sSlash);
                file.append(m_normalFiles.name(i));
                stat(file.c_str(), &info);
                if (info.m_size < smallest) {
                    smallest = info.m_size;
                    found = i;
                }
            }
            if (found != -1) {
                name = m_normalFiles.name(found);
                path = m_normalPath;
                found = -1;
            }
            for (i = 0; i < (unsigned)m_earlyFiles.count(); i++) {
                file = m_earlyPath;
                file.append(sSlash);
                file.append(m_earlyFiles.name(i));
                stat(file.c_str(), &info);
                if (info.m_size < smallest) {
                    smallest = info.m_size;
                    found = i;
                    early = 1;
                }
            }
            if (found != -1) {
                name = m_earlyFiles.name(found);
                path = m_earlyPath;
            }
            if (sEmptyText != name) {
                if (rewriteFile(path, name, early, 0)) {
                    trace.info(sCleanedUp);
                    CHBString journal(m_journalPath);
                    journal.append(sSlash);
                    journal.append(m_journalName);
                    if (unlink(journal.c_str()) == 0)
                        trace.warning(sJournalRemoved);
                    else {
                        if (trace.isEnabled(2))
                            trace.critical(sJournalNotRemoved, journal.c_str(), hbErrno(), strerror(hbErrno()));
                        result = 0;
                    }
                } else {
                    trace.error(sWritingFailed, name.c_str());
                }
            } else {
                CHBString journal(m_journalPath);
                journal.append(sSlash);
                journal.append(m_journalName);
                if (unlink(journal.c_str()) == 0)
                    trace.warning(sUnusedJournalRemoved);
                else {
                    if (trace.isEnabled(2))
                        trace.critical(sJournalNotRemoved, journal.c_str(), hbErrno(), strerror(hbErrno()));
                    result = 0;
                }
            }
        }
    } else {
        CPersistencyFileIOJob cleanUpJob;
        cleanUpJob.m_type = 4;
        m_jobs.append(cleanUpJob);
        result = 1;
    }
    return result;
}
