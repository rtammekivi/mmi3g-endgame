/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface
#include "CGMapViewCommands.h"

extern CMapViewerRequest setRegionRequest __asm__("d_09d0dcb0");
extern const CMapViewerParameter setRegionRoleName __asm__("d_09d0dca0");
extern const CMapViewerParameter setRegionRegion __asm__("d_09d0dc90");
extern const CMapViewerResult setRegionResult __asm__("d_09d0dc88");
extern const char textUnknownRegion[] __asm__("s_09835234");

int handleSetRegion() __asm__("FUN_08d42f5c");

int handleSetRegion()
{
    CHBString roleName;
    setRegionRequest.argument(setRegionRoleName, roleName);
    int region;
    setRegionRequest.argument(setRegionRegion, region);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        if (region == 0) {
            view->setRegion((EMapViewRegion)region);
            setRegionRequest.setResult(setRegionResult, CHBString(textOk));
        } else if (region == 1) {
            view->setRegion((EMapViewRegion)region);
            setRegionRequest.setResult(setRegionResult, CHBString(textOk));
        } else {
            setRegionRequest.setResult(setRegionResult, CHBString(textUnknownRegion));
        }
    } else {
        setRegionRequest.setResult(setRegionResult, CHBString(textWrongRoleName));
    }
    return 0;
}
