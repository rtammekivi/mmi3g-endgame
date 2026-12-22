/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17CMapPresenterBaseD2Ev=0x09062650 _ZN17CMapPresenterBaseC2Ev=0x09062728 _ZN19CMapPresenterObjectD2Ev=0x080753b4 _ZN19CMapPresenterObjectC2Ev=0x08075388 _ZN22CMapPresenterAppClientD2Ev=0x08dc92a0 _ZN25CMapPresenterInfoListenerD2Ev=0x09070cc8 _ZN25CMapPresenterInfoListenerC2Ev=0x09070ca4 _ZN24CMapPresenterMapListenerD2Ev=0x08d2d168 _ZN24CMapPresenterMapListenerC2Ev=0x08d2d144 _ZN26CMapPresenterTimerListenerD2Ev=0x080857fc _ZN26CMapPresenterTimerListenerC2Ev=0x0808581c _ZN30CMapPresenterLocationsListenerD2Ev=0x08562b34 _ZN30CMapPresenterLocationsListenerC2Ev=0x08562f04 _ZN25CMapPresenterRouteBrowserD1Ev=0x0856c1d0 _ZN22CMapPresenterLocationsD1Ev=0x08569fa8 _ZN25CMapPresenterTimeSettingsD1Ev=0x08569204 _ZN16CHBPeriodicTimerD1Ev=0x08094ab4 _ZN23CMapPresenterFreezeListD1Ev=0x08562a8c _ZTV17MapPresCtrlObject=0x0955d708 _ZN17MapPresCtrlObjectD1Ev=0x08562da0 _ZN17MapPresCtrlObjectD0Ev=0x08562bc4 _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN29CMapPresenterTimeSettingsBaseD2Ev=0x08569204 */
#include "MapPresCtrlObject.h"

MapPresCtrlObject::~MapPresCtrlObject()
{
    m_infoService->release();
    m_map2D->release();
}
