/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CPlaybackModeListC1Ev=0x08774138 _ZN17CPlaybackModeListD1Ev=0x08776de8 memcpy=0x08049910 */
#include "CPMMEBaseDBLCtrl.h"

void replaceArgument(const CHBString &argument, const CHBString &value, CHBString &sql) __asm__("FUN_0879cd70");
void *copyBytes(void *to, const void *from, unsigned size) __asm__("memcpy");

extern const CHBTraceInfo traceTracksessionSql __asm__("d_09cf98e8");
extern const char sTracksessionArguments[] __asm__("s_09607f14");
extern const char sEntryMediumOrDevice[] __asm__("s_09607f54");
extern const char sEntryList[] __asm__("s_09607f78");
extern const char sUnknownEntry[] __asm__("s_09607f90");
extern const char sEmptySql[] __asm__("s_09606e88");
extern const char sLongLong[] __asm__("s_09607fac");
extern const char sArgumentMedium[] __asm__("s_09607fb4");
extern const char sArgument3[] __asm__("s_09607fb8");
extern const char sArgument2[] __asm__("s_09607fbc");
extern const char sArgument1[] __asm__("s_09607fc0");
extern const char sNoParams[] __asm__("s_09607fc4");
extern const char sFinalSql[] __asm__("s_09607fdc");

struct SPlaybackModeEntry {
    int mode;
    int kind;
    int m_8[2];
};

class CPlaybackModeList {
public:
    CPlaybackModeList();
    ~CPlaybackModeList();
    CPlaybackModeList &operator=(const CPlaybackModeList &list) __asm__("FUN_087acd44");
    const SPlaybackModeEntry &operator[](int i) const __asm__("FUN_0878541c");

private:
    int m_0[7];
};

class CPMMEPlayerDBLCtrl {
public:
    void tracksessionSql(const int &playbackMode, const int &folderID, const int &entryID, const CHBString &folderString,
                         const CPlaylistEntryList &folderPath, int a, CHBString &sql) __asm__("FUN_087acd84");

private:
    int m_0[13];
    CPMMEDBLListener *m_listener;
    CDmsClientViews m_views;
    char m_views_end[0x104 - 56 - sizeof(CDmsClientViews)];
    unsigned long long m_mediumID;
    int m_10c[(0x238 - 0x10c) / 4];
    CHBString m_defaultSql;
};

void CPMMEPlayerDBLCtrl::tracksessionSql(const int &playbackMode, const int &folderID, const int &entryID,
                                         const CHBString &folderString, const CPlaylistEntryList &folderPath, int a,
                                         CHBString &sql)
{
    CHBTrace trace(&traceTracksessionSql);
    if (trace.isEnabled(64)) {
        trace.debug(sTracksessionArguments, playbackMode, folderID, entryID, folderString.c_str(), folderPath.size());
    }
    CPlaybackModeList modes;
    modes = m_listener->playbackModes();
    SPlaybackModeEntry mode;
    copyBytes(&mode, &modes[playbackMode], sizeof(mode));
    if (folderPath.size() <= 1) {
        sql = m_defaultSql;
        return;
    }
    bool isList = false;
    int viewMode = (int)folderPath[1].id;
    SDmsClientView &view = m_views.at(viewMode);
    switch (mode.kind) {
    case 1:
    case 2:
    case 3:
        trace.info(sEntryMediumOrDevice);
        sql = view.isValid() ? view.m_28 : CHBString(sEmptySql);
        isList = false;
        break;
    case 4:
        trace.info(sEntryList);
        trace.info(sUnknownEntry);
        sql = view.isValid() ? view.m_24 : CHBString(sEmptySql);
        isList = true;
        break;
    default:
        trace.info(sUnknownEntry);
        sql = sEmptySql;
        break;
    }
    CHBString value(sEmptySql);
    value.format(sLongLong, m_mediumID);
    replaceArgument(CHBString(sArgumentMedium), value, sql);
    if (isList) {
        switch (folderPath.size()) {
        case 5:
            value.format(sLongLong, folderPath[4].id);
            replaceArgument(CHBString(sArgument3), value, sql);
        case 4:
            value.format(sLongLong, folderPath[3].id);
            replaceArgument(CHBString(sArgument2), value, sql);
        case 3:
            value.format(sLongLong, folderPath[2].id);
            replaceArgument(CHBString(sArgument1), value, sql);
            break;
        default:
            trace.info(sNoParams);
            break;
        }
    }
    if (trace.isEnabled(64)) {
        trace.debug(sFinalSql, sql.c_str());
    }
}
