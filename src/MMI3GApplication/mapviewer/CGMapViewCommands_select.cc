/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CGMapViewValuesC1Ev=0x08d2e414 _ZN15CGMapViewValuesD1Ev=0x08d2c184 _ZN9CHBStringC1ERKS_=0x08078b38 */
#pragma interface
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapViewCommands.h"

extern CMapViewerRequest selectPOIRequest __asm__("d_09d0e3b8");
extern const CMapViewerParameter selectPOIRoleName __asm__("d_09d0e3a8");
extern const CMapViewerParameter selectPOIXpos __asm__("d_09d0e398");
extern const CMapViewerParameter selectPOIYpos __asm__("d_09d0e388");
extern const CMapViewerParameter selectPOIDiameter __asm__("d_09d0e378");
extern const CMapViewerResult selectPOIResult __asm__("d_09d0e370");
extern CMapViewerRequest selectTMCRequest __asm__("d_09d0e354");
extern const CMapViewerParameter selectTMCRoleName __asm__("d_09d0e344");
extern const CMapViewerParameter selectTMCOffset __asm__("d_09d0e334");
extern const CMapViewerResult selectTMCResult __asm__("d_09d0e32c");
extern CMapViewerRequest selectPOIByIDRequest __asm__("d_09d0e310");
extern const CMapViewerParameter selectPOIByIDRoleName __asm__("d_09d0e300");
extern const CMapViewerParameter selectPOIByIDHigh __asm__("d_09d0e2f0");
extern const CMapViewerParameter selectPOIByIDLow __asm__("d_09d0e2e0");
extern const CMapViewerParameter selectPOIByIDTilehandle __asm__("d_09d0e2d0");
extern const CMapViewerParameter selectPOIByIDElementIndex __asm__("d_09d0e2c0");
extern const CMapViewerParameter selectPOIByIDGeoX __asm__("d_09d0e2b0");
extern const CMapViewerParameter selectPOIByIDGeoY __asm__("d_09d0e2a0");
extern const CMapViewerParameter selectPOIByIDPOIType __asm__("d_09d0e290");
extern const CMapViewerResult selectPOIByIDResult __asm__("d_09d0e288");
extern CMapViewerRequest initPOIHoppingRequest __asm__("d_09d0d42c");
extern const CMapViewerParameter initPOIHoppingRoleName __asm__("d_09d0d41c");
extern const CMapViewerResult initPOIHoppingResult __asm__("d_09d0d414");
extern CMapViewerRequest nextPOIRequest __asm__("d_09d0d3f8");
extern const CMapViewerParameter nextPOIRoleName __asm__("d_09d0d3e8");
extern const CMapViewerResult nextPOIResult __asm__("d_09d0d3e0");
extern CMapViewerRequest prevPOIRequest __asm__("d_09d0d370");
extern const CMapViewerParameter prevPOIRoleName __asm__("d_09d0d360");
extern const CMapViewerResult prevPOIResult __asm__("d_09d0d358");
extern CMapViewerRequest selectTargetRequest __asm__("d_09d0d3c4");
extern const CMapViewerParameter selectTargetRoleName __asm__("d_09d0d3b4");
extern const CMapViewerParameter selectTargetType __asm__("d_09d0d3a4");
extern const CMapViewerParameter selectTargetNumber __asm__("d_09d0d394");
extern const CMapViewerResult selectTargetResult __asm__("d_09d0d38c");
extern const char textMap2D[] __asm__("s_098351e4");
extern int isTmcShown __asm__("d_09a5b018");

int handleSelectPOI() __asm__("FUN_08d41b3c");

int handleSelectPOI()
{
    CHBString roleName;
    selectPOIRequest.argument(selectPOIRoleName, roleName);
    int x;
    selectPOIRequest.argument(selectPOIXpos, x);
    int y;
    selectPOIRequest.argument(selectPOIYpos, y);
    int diameter;
    selectPOIRequest.argument(selectPOIDiameter, diameter);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->selectPoi(x, y, diameter, 1, 1);
        selectPOIRequest.setResult(selectPOIResult, CHBString(textOk));
    } else {
        selectPOIRequest.setResult(selectPOIResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSelectTMC() __asm__("FUN_08d41c28");

int handleSelectTMC()
{
    CHBString roleName;
    selectTMCRequest.argument(selectTMCRoleName, roleName);
    int offset;
    selectTMCRequest.argument(selectTMCOffset, offset);
    if (roleName.isEmpty())
        roleName = CHBString(textMap2D);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        if (!offset) {
            CGMapViewSearchArea area;
            area.m_type = offset;
            area.m_x = 400;
            area.m_y = 240;
            area.m_radius = 240;
            view->showTmc(area, isTmcShown);
            isTmcShown ^= 1;
        } else if (offset > 0) {
            view->selectNextTmc();
        } else {
            view->selectPreviousTmc();
        }
        selectTMCRequest.setResult(selectTMCResult, CHBString(textOk));
    } else {
        selectTMCRequest.setResult(selectTMCResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSelectPOIByID() __asm__("FUN_08d41d70");

int handleSelectPOIByID()
{
    CHBString roleName;
    selectPOIByIDRequest.argument(selectPOIByIDRoleName, roleName);
    int high;
    selectPOIByIDRequest.argument(selectPOIByIDHigh, high);
    int low;
    selectPOIByIDRequest.argument(selectPOIByIDLow, low);
    int tile;
    selectPOIByIDRequest.argument(selectPOIByIDTilehandle, tile);
    int element;
    selectPOIByIDRequest.argument(selectPOIByIDElementIndex, element);
    int x;
    selectPOIByIDRequest.argument(selectPOIByIDGeoX, x);
    int y;
    selectPOIByIDRequest.argument(selectPOIByIDGeoY, y);
    int type;
    selectPOIByIDRequest.argument(selectPOIByIDPOIType, type);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->selectPoiById(high, low, CGMapViewTileHandle(tile), element, x, y, type, 0);
        selectPOIByIDRequest.setResult(selectPOIByIDResult, CHBString(textOk));
    } else {
        selectPOIByIDRequest.setResult(selectPOIByIDResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleInitPOIHopping() __asm__("FUN_08d44300");

int handleInitPOIHopping()
{
    CHBString roleName;
    initPOIHoppingRequest.argument(initPOIHoppingRoleName, roleName);
    CGMapViewSearchArea area;
    area.m_type = 0;
    area.m_x = 400;
    area.m_y = 240;
    area.m_radius = 240;
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewParameters parameters;
        view->initPoiHopping(area, view->m_isPoiHoppingActive ^ 1);
        initPOIHoppingRequest.setResult(initPOIHoppingResult, CHBString(textOk));
    } else {
        initPOIHoppingRequest.setResult(initPOIHoppingResult, CHBString(textWrongRoleName));
    }
    initPOIHoppingRequest.setResult(initPOIHoppingResult, CHBString(textOk));
    return 0;
}

int handleNextPOI() __asm__("FUN_08d4440c");

int handleNextPOI()
{
    CHBString roleName;
    nextPOIRequest.argument(nextPOIRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewParameters parameters;
        view->selectNextPoi();
        nextPOIRequest.setResult(nextPOIResult, CHBString(textOk));
    } else {
        nextPOIRequest.setResult(nextPOIResult, CHBString(textWrongRoleName));
    }
    nextPOIRequest.setResult(nextPOIResult, CHBString(textOk));
    return 0;
}

int handlePrevPOI() __asm__("FUN_08d445e0");

int handlePrevPOI()
{
    CHBString roleName;
    prevPOIRequest.argument(prevPOIRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewParameters parameters;
        view->selectPreviousPoi();
        prevPOIRequest.setResult(prevPOIResult, CHBString(textOk));
    } else {
        prevPOIRequest.setResult(prevPOIResult, CHBString(textWrongRoleName));
    }
    prevPOIRequest.setResult(prevPOIResult, CHBString(textOk));
    return 0;
}

int handleSelectTarget() __asm__("FUN_08d444f0");

int handleSelectTarget()
{
    CHBString roleName;
    selectTargetRequest.argument(selectTargetRoleName, roleName);
    int type;
    selectTargetRequest.argument(selectTargetType, type);
    int number;
    selectTargetRequest.argument(selectTargetNumber, number);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->selectTarget((EMapViewTarget)type, number);
        selectTargetRequest.setResult(selectTargetResult, CHBString(textOk));
    } else {
        selectTargetRequest.setResult(selectTargetResult, CHBString(textWrongRoleName));
    }
    selectTargetRequest.setResult(selectTargetResult, CHBString(textOk));
    return 0;
}
