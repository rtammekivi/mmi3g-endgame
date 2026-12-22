/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZplRK9CHBStringS1_=0x0806a180 _ZTV16CGMmeZoneDevCtrl=0x09501d30 _ZN16CGMmeZoneDevCtrlC1EP15CGMmeZoneConfig=0x083effd0 _ZN19CHBDeviceControllerC2Ev=0x08075388 _ZN22CGMmeZoneEventReceiverC2Ev=0x083effac _ZN16CHBTimerReceiverC2Ev=0x0808581c _ZN17CPropertyListenerC2Ev=0x084666e0 _ZN7CMmeApiC1ERK9CHBStringS2_ijj=0x08f95a20 _ZN18CGMmeZoneDmsAccessC1EP16CGMmeZoneDevCtrlP7CMmeApi=0x083ff948 _ZN17CGMmeZonePlaybackC1EP16CGMmeZoneDevCtrlP7CMmeApiRK9CHBString=0x083f655c _ZN16CGMmeZoneExploreC1EP16CGMmeZoneDevCtrlP7CMmeApiRK9CHBString=0x083f55cc _ZN12CGMmeZoneDvdC1EP16CGMmeZoneDevCtrlP7CMmeApiRK9CHBString=0x083f2cf8 _ZN15CGMmeZoneBrowseC1EP16CGMmeZoneDevCtrlP7CMmeApiRK9CHBString=0x083f0a20 _ZN18CMmeReconnectTimerC1EP16CHBTimerReceiver=0x08094968 strrchr=0x0804a550 */
#include "CGMmeZoneDevCtrl.h"

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");
};

extern "C" char *strrchr(const char *text, int character);
void *findDeviceController(const char *name) __asm__("FUN_08465ab4");
void addPropertyListener(void *controller, unsigned property, CPropertyListener *listener) __asm__("FUN_08465b40");
const char *&processName() __asm__("FUN_0804d424");

extern CHBMutex ownerMutex __asm__("d_09cdaba0");
extern CHBString ownerName __asm__("d_09cdaba8");
extern int isOwnerUnknown __asm__("d_09a37770");
extern const char sGlobalCtrl[] __asm__("s_09501d9c");
extern const char sCtrlSuffix[] __asm__("s_09501de4");

enum { NO_WORKER = 0x7fff, PROPERTY_READY_STATE = 0xc0000001 };

CGMmeZoneDevCtrl::CGMmeZoneDevCtrl(CGMmeZoneConfig *config)
    : m_globalCtrl(findDeviceController(sGlobalCtrl)), m_config(config),
      m_name(strrchr(config->m_device.c_str(), '/') + 1),
      m_api(CHBString(m_config->m_device.c_str()), m_name + CHBString(sCtrlSuffix), m_config->mmePriority(), 0, 0),
      m_dmsAccess(this, &m_api), m_playback(this, &m_api, m_name), m_explore(this, &m_api, m_name),
      m_dvd(this, &m_api, m_name), m_browse(this, &m_api, m_name), m_eventWorker(NO_WORKER), m_state(0), m_timer(this),
      m_isConnected(0), m_isOperational(0)
{
    addPropertyListener(m_globalCtrl, PROPERTY_READY_STATE, this);
    ownerMutex.lock();
    if (isOwnerUnknown) {
        ownerName = processName();
        isOwnerUnknown = 0;
    }
    ownerMutex.unlock();
}
