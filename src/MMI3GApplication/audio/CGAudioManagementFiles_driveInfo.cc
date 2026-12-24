/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CAudioDriveInfoC1Ev=0x08f6fb84 _ZN15CAudioDriveInfoD1Ev=0x08f6fbb8 */
#include "CGAudioManagementFiles.h"

enum { DRIVE_UNKNOWN = 0, DRIVE_SINGLE = 1, DRIVE_CHANGER = 2 };

extern const CHBTraceInfo traceDriveInfo __asm__("d_09ce1c60");
extern const char sRequest[] __asm__("s_0958df68");
extern const char sEmpty[] __asm__("s_0958df84");
extern const char sChangerMp3[] __asm__("s_0958d9ec");
extern const char sChanger[] __asm__("s_0958df88");
extern const char sSingle[] __asm__("s_0958df8c");

inline CHBString CGAudioManagementDevCtrl::activeMediumName()
{
    if (m_activeMedium == 0 || m_media.count() == 0)
        return CHBString(sEmpty);
    return m_media[m_activeMedium - 1].m_name;
}

void CGAudioManagementDevCtrl::requestDriveInfo()
{
    CHBTrace trace(&traceDriveInfo);
    trace.info(sRequest);
    CAudioDriveInfo info;
    info.setMedium(activeMediumName());
    if ((CHBString(sChangerMp3) == m_sourceName || CHBString(sChanger) == m_sourceName) != 0)
        info.setType(DRIVE_CHANGER);
    else if (CHBString(sSingle) == m_sourceName)
        info.setType(DRIVE_SINGLE);
    else
        info.setType(DRIVE_UNKNOWN);
    info.setSlots(m_media.count());
    info.setDrive(m_sourceName);
    info.setTitle(CHBString(sEmpty));
    info.setArtist(CHBString(sEmpty));
    info.setGenre(CHBString(sEmpty));
    info.setVersion(CHBString(sEmpty));
    info.setSerial(CHBString(sEmpty));
    info.setVendor(CHBString(sEmpty));
    m_loaderListener->driveInfo(info);
}
