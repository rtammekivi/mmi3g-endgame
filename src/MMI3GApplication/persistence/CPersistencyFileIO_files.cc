/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c strncmp=0x0804b0cc strlen=0x0804cc08 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN22CPersistencyFileHeaderC1Ev=0x08518d78 _ZN22CPersistencyFileHeaderD1Ev=0x08518dc8 */
#include "CPersistencyFileIO.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CHBTraceInfo tiFiles __asm__("d_09cdf540");
extern const char *const sTemporaryPrefix __asm__("d_09a379b0");
extern const CHBString sGeneralSuffix __asm__("d_09cdf580");
extern const CHBString sProfilePrefix __asm__("d_09cdf57c");
extern const char sSlash[] __asm__("s_0954be28");
extern const char sRemoveFailed[] __asm__("s_0954be2c");
extern const char sRemoved[] __asm__("s_0954be54");
extern const char sOpendirFailed[] __asm__("s_0954be78");
extern const char sRemovedTemporary[] __asm__("s_0954bea4");
extern const char sTemporaryNotRemoved[] __asm__("s_0954bec8");
extern const char sCouldNotRemove[] __asm__("s_0954bef0");
extern const char sReaddirFailed[] __asm__("s_0954bf20");
extern const char sDirstreamNotClosed[] __asm__("s_0954bf3c");
extern const char sClosedirFailed[] __asm__("s_0954bf6c");
extern const char sInvalidRoleName[] __asm__("s_0954bf8c");

struct SDirectory;

struct SDirectoryEntry {
    int m_0[4];
    short m_16;
    short m_nameLength;
    char m_name[1];
};

void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");
int unlink(const char *path) __asm__("FUN_08049c04");
extern "C" unsigned strlen(const char *s);
extern "C" int strncmp(const char *a, const char *b, unsigned size);
SDirectory *opendir(const char *path) __asm__("FUN_0804ba88");
SDirectoryEntry *readdir(SDirectory *directory) __asm__("FUN_08049f4c");
int closedir(SDirectory *directory) __asm__("FUN_0804cee0");
int *getErrnoPtr() __asm__("FUN_0804acc0") __attribute__((const));
int hbErrno() __asm__("FUN_08080a04");
const char *strerror(int error) __asm__("FUN_080491bc");
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");
int getProfileOfFile(const CHBString &name, int &general, unsigned char &profile) __asm__("FUN_0851a00c");
void removeTemporaryFiles(const CHBString &path) __asm__("FUN_0851a1d4");

int CPersistencyFileIO::removeFile(const CHBString &path, const CHBString &name)
{
    int removed = 1;
    CHBTrace trace(&tiFiles);
    CHBString file(path);
    file.append(sSlash);
    file.append(name);
    if (unlink(file.c_str())) {
        trace.error(sRemoveFailed, file.c_str());
        removed = 0;
    } else if (trace.isEnabled(32)) {
        traceNotice(&trace, sRemoved, file.c_str());
    }
    return removed;
}

int getProfileOfFile(const CHBString &name, int &general, unsigned char &profile)
{
    int valid = 0;
    if (strncmp(name.c_str(), sGeneralSuffix.c_str(), sGeneralSuffix.length()) == 0) {
        general = 1;
        profile = 0xff;
        valid = 1;
    }
    if (strncmp(name.c_str(), sProfilePrefix.c_str(), sProfilePrefix.length()) == 0) {
        general = 0;
        CHBString number = name.mid(1);
        profile = 0;
        if (number.length()) {
            profile = *number.c_str() - '0';
            valid = 1;
        }
    }
    return valid;
}

int CPersistencyFileIO::isKnownFile(const CHBString &roleName, unsigned profile) const
{
    int known = 0;
    if (profile) {
        for (unsigned i = 0; i < m_knownFiles->count() && !known; ++i) {
            if ((*m_knownFiles)[i].m_profile >= profile
                && roleName == CHBString((*m_knownFiles)[i].m_roleName))
                known = 1;
        }
    } else {
        known = 1;
    }
    return known;
}

int CPersistencyFileIO::isFileOfProfile(unsigned profile, int files, const CHBString &name)
{
    int general;
    unsigned char fileProfile;
    int matches = 0;
    if (getProfileOfFile(name, general, fileProfile) && isKnownFile(name, profile)) {
        if (files == -3) {
            matches = 1;
        } else if (files == -2) {
            if (general)
                matches = 1;
        } else if (files >= 0) {
            if (general || fileProfile == files)
                matches = 1;
        }
    }
    return matches;
}

void removeTemporaryFiles(const CHBString &path)
{
    CHBTrace trace(&tiFiles);
    int prefixLength = (short)strlen(sTemporaryPrefix);
    SDirectory *directory = opendir(path.c_str());
    if (!directory) {
        trace.error(sOpendirFailed, path.c_str(), hbErrno(), strerror(hbErrno()));
    } else {
        for (SDirectoryEntry *entry = readdir(directory); entry; entry = readdir(directory)) {
            const char *name = entry->m_name;
            int size = prefixLength;
            if (size > entry->m_nameLength)
                size = entry->m_nameLength;
            if (strncmp(name, sTemporaryPrefix, size) == 0) {
                if (unlink((path + sSlash + name).c_str()) == 0) {
                    if (trace.isEnabled(32))
                        traceNotice(&trace, sRemovedTemporary, name, path.c_str());
                } else {
                    trace.error(sTemporaryNotRemoved, name, path.c_str());
                    hbSyslog(0, 1, sCouldNotRemove, name, hbErrno(), strerror(hbErrno()));
                }
            }
        }
        if (*getErrnoPtr()) {
            trace.error(sReaddirFailed, path.c_str());
            hbSyslog(0, 1, sDirstreamNotClosed, hbErrno(), strerror(hbErrno()));
        }
        if (closedir(directory)) {
            trace.warning(sClosedirFailed, hbErrno());
            hbSyslog(0, 4, sClosedirFailed, hbErrno());
        }
    }
}

int CPersistencyFileIO::checkHeader(const CPersistencyFileBuffer &buffer, const CHBString &fileName)
{
    CHBTrace trace(&tiFileIO);
    int valid = 0;
    CPersistencyFileHeader header;
    if (header.read(buffer.m_data, buffer.m_size) == 1) {
        CHBStringIterator start = fileName.begin() + 23;
        CHBString roleName = fileName.mid(start, fileName.length() - 23);
        if (strncmp(roleName.c_str(), header.roleName().c_str(), header.roleName().length()) == 0) {
            m_interfaceId = header.interfaceId();
            valid = 1;
        } else if (trace.isEnabled(2)) {
            trace.critical(sInvalidRoleName, header.roleName().c_str(), fileName.c_str());
        }
    }
    return valid;
}
