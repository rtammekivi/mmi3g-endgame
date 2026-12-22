/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZTV9CQdbEvent=0x095002bc _ZN9CQdbEventC1ERKS_=0x083eb074 */
#include "CQdbJob.h"

extern const CHBTraceInfo traceJob __asm__("d_09cdab1c");
void truncateAt(CHBString &s, const CHBStringIterator &at) __asm__("FUN_08078750");
extern const char sNoDatabaseName[] __asm__("s_095002e8");
extern const char sNoDevicePath[] __asm__("s_09500348");
extern const char sSlash[] __asm__("s_09500384");
extern const char sInvalidDevicePath[] __asm__("s_09500388");

CQdbEvent::CQdbEvent(const CQdbEvent &other) : m_session(other.m_session)
{
}

CHBString CQdbJob::databasePath(int database)
{
    CHBTrace trace(&traceJob);
    CHBString name;
    if (database == DATABASE_ALL)
        name = m_config->qdbSection(DATABASE_LIBRARY);
    else
        name = m_config->qdbSection(database);
    if (name.isEmpty()) {
        trace.error(sNoDatabaseName, databaseName(database), name.c_str());
        return emptyPath;
    }
    CHBString path(m_config->m_deviceName.c_str());
    if (!path.length()) {
        trace.error(sNoDevicePath);
        return emptyPath;
    }
    CHBStringIterator slash = path.find(CHBString(sSlash));
    if (path.end() == slash) {
        trace.error(sInvalidDevicePath, path.c_str());
        return emptyPath;
    }
    truncateAt(path, slash);
    path += name;
    return path;
}
