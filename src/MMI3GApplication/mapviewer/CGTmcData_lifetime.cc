/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CGTmcDataC1Ei=0x0934d774 _ZN9CGTmcDataD1Ev=0x0934c97c _ZN9CGTmcDataD0Ev=0x0934c824 _ZThn16_N9CGTmcDataD1Ev=0x0934c970 _ZThn16_N9CGTmcDataD0Ev=0x0934c818 _ZThn28_N9CGTmcDataD1Ev=0x0934c964 _ZThn28_N9CGTmcDataD0Ev=0x0934c80c _ZThn32_N9CGTmcDataD1Ev=0x0934c958 _ZThn32_N9CGTmcDataD0Ev=0x0934c800 _ZThn36_N9CGTmcDataD1Ev=0x0934c94c _ZThn36_N9CGTmcDataD0Ev=0x0934c7f4 _ZTV9CGTmcData=0x09a13670 _ZTV19CGTmcWindowListener=0x093e2408 _ZN23CSGTmcCmdCtrlClientBaseC2EPv=0x080f1750 _ZN23CSGTmcCmdCtrlClientBaseD2Ev=0x080f17bc _ZN22CGTmcSelectionListenerC2Ev=0x080d4348 _ZN22CGTmcSelectionListenerD2Ev=0x080d4360 _ZN19CGTmcWindowListenerD2Ev=0x080d2f20 _ZN17CGTmcTileListenerC2Ev=0x08d35de0 _ZN17CGTmcTileListenerD2Ev=0x08d35d38 _ZN13CGTmcEventMapC1Ev=0x0934c650 _ZN13CGTmcEventMapD1Ev=0x0934a9d0 _ZN18CGTmcEventLinkListC1Ev=0x0934c730 _ZN18CGTmcEventLinkListD1Ev=0x0934c6dc _ZN12CGTmcTileMapC1Ev=0x0934cac0 _ZN12CGTmcTileMapD1Ev=0x0934c7dc _ZN12CGTmcTextMapC1Ev=0x0934d75c _ZN12CGTmcTextMapD1Ev=0x0934c7ac _ZN16CGTmcTileUseListC1Ei=0x09332f74 _ZN16CGTmcTileUseListD1Ev=0x093329fc _ZN11CGTmcIdListC1Ei=0x080dd584 _ZN11CGTmcIdListD1Ev=0x080dd418 _ZN13CGTmcSignListC1Ev=0x092e4938 _ZN13CGTmcSignListD1Ev=0x092e4958 _ZN13CGTmcTextListC1Ev=0x09349aa0 _ZN13CGTmcTextListD1Ev=0x09349ac0 _ZN8CHBMutexC1Eii=0x080847d8 _ZN8CHBMutexD1Ev=0x080847ec _ZN12CGTmcServiceC1EP9CGTmcData=0x09352328 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CGTmcData.h"
#include "CHBString.h"

class CHBProcessName {
public:
    CHBProcessName(int process) : m_process(process) {}
    const char *const &name() const __asm__("FUN_08074a88");

private:
    int m_process;
};

void connectClient(const CTmcCmdCtrlAttributes *broker, const CHBString &name, int device) __asm__("FUN_080f2c8c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int currentProcess() __asm__("FUN_0807543c");

extern CGTmcData *tmcData __asm__("d_09a5f764");
extern const char tmcDataSource[] __asm__("s_09a137d0");
extern const char tmcDeviceName[] __asm__("s_09a13af0");

CGTmcData::CGTmcData(int device)
    : CSGTmcCmdCtrlClientBase((void *)tmcDeviceName), m_uses(200), m_selection(0), m_language(0), m_version(0),
      m_mutex(1, 0), m_observer(0), m_storage(0)
{
    if (!tmcData)
        tmcData = this;
    {
        CHBString name(CHBProcessName(currentProcess()).name());
        if (!attributes())
            hbAssertFailed(446, tmcDataSource);
        else
            connectClient(attributes(), name, device);
    }
    m_service = new CGTmcService(this);
    start();
    if (m_observer)
        m_observer->setEnabled(1);
}

CGTmcData::~CGTmcData()
{
    delete m_service;
}
