/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CPMediaListModelC2Ev=0x0918cb20 _ZN16CHBComponentBaseC2Ev=0x08075388 _ZN19CPMediaListNotifierC2EPKc=0x089bd52c _ZN17CHardwareListenerC2Ev=0x0871a370 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN19CMediastoreListenerC2Ev=0x084666e0 _ZN12CRipListenerC2Ev=0x0845ccc4 _ZN15CPlayerListenerC2Ev=0x08463170 _ZN13CZoneListenerC2Ev=0x08459970 _ZN16CPMediaListQueryC1EP15CPMediaListCtrli=0x08771a54 _ZN16CPMediaListDriveC1EP11SDriveModeli=0x0879d104 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN16CPMediaListSyncsC1EP16SMediastoreModel=0x0879edc0 _ZN19CPlaybackDeviceListC1Ev=0x0876e58c _ZN19CPlaybackDeviceListD1Ev=0x0876e5ac _ZN15CPMediaListCtrlC1Ev=0x087731bc _ZTV15CPMediaListCtrl=0x095e5954 _ZTV21CPMediaListActivation=0x095e5b08 _ZTV20CPlayerErrorListener=0x095e5b14 */
#include "CPMediaListCtrl.h"

extern const char sUsbSdDevCtrl[] __asm__("s_095e79a8");
extern const char sInternalDrive[] __asm__("s_095e79b8");
extern const char sExternalDrive[] __asm__("s_095e79c8");
extern const char sMmeDevCtrl[] __asm__("s_095e79d8");
extern const char sMmeZoneDevCtrl[] __asm__("s_095e79e4");
extern const char sPersistencePresCtrl[] __asm__("s_095e79f4");
extern CPMediaListCtrl *mediaListCtrl __asm__("d_09a39684");

SDriveModel *lookupDrive(const char *name) __asm__("FUN_0844cbe8");
SMediastoreModel *lookupMediastore(const char *name) __asm__("FUN_08465ab4");
SRipModel *lookupRip(const char *name) __asm__("FUN_0845bd9c");
SPlayerModel *lookupPlayer(const char *name) __asm__("FUN_08461f58");
SHardwareModel *lookupPersistence(const char *name) __asm__("FUN_0871951c");
SZoneModel *lookupZone(const char *name) __asm__("FUN_08458ec4");

enum { AMICABLECODE_UNKNOWN = 254 };

CPMediaListCtrl::CPMediaListCtrl()
    : CPMediaListNotifier(sUsbSdDevCtrl), m_query(self(), 0), m_internalDrive(lookupDrive(sInternalDrive)),
      m_externalDrive(lookupDrive(sExternalDrive)), m_mediastore(lookupMediastore(sMmeDevCtrl)),
      m_rip(lookupRip(sMmeDevCtrl)), m_player(lookupPlayer(sMmeZoneDevCtrl)),
      m_hardware(lookupPersistence(sPersistencePresCtrl)), m_cableCode(AMICABLECODE_UNKNOWN), m_isAuxPlugged(0),
      m_516(0), m_internalMedia(m_internalDrive, 0), m_externalMedia(m_externalDrive, 1), m_auxAvailable(0),
      m_timer(self()), m_auxCount(0), m_syncs(m_mediastore), m_isAuxHidden(0), m_isAudioFailed(1), m_848(0), m_852(0),
      m_lastErrorFid(0), m_driveIndex(-1), m_usbIndex(-1), m_zone(lookupZone(sMmeZoneDevCtrl))
{
    setMediaState(0);
    setEnabled(0);
    m_internalMedia.setListener(this);
    m_externalMedia.setListener(this);
    m_syncs.setListener(this);
    CPlaybackDeviceList devices;
    setPlaybackDevices(devices);
    setUsbFlags(0);
    setDriveFlags(0);
    setSlotFlags(0);
    setAuxFlags(0);
    mediaListCtrl = this;
}
