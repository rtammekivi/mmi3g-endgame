/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CGMapViewValuesC1Ev=0x08d2e414 _ZN15CGMapViewValuesD1Ev=0x08d2c184 */
#pragma interface
#include "CGMapViewCommands.h"

extern CMapViewerRequest triggerTestRequest __asm__("d_09d0dbc4");
extern const CMapViewerParameter triggerTestRoleName __asm__("d_09d0dbb4");
extern const CMapViewerParameter triggerTestTestNumber __asm__("d_09d0dba4");
extern const CMapViewerParameter triggerTestVValue1 __asm__("d_09d0db94");
extern const CMapViewerParameter triggerTestVValue2 __asm__("d_09d0db84");
extern const CMapViewerResult triggerTestResult __asm__("d_09d0db7c");
extern CMapViewerRequest requestTestNewFeatureRequest __asm__("d_09d0db60");
extern const CMapViewerParameter requestTestNewFeatureRoleName __asm__("d_09d0db50");
extern const CMapViewerParameter requestTestNewFeatureFeatureType __asm__("d_09d0db40");
extern const CMapViewerParameter requestTestNewFeatureParam __asm__("d_09d0db30");
extern const CMapViewerResult requestTestNewFeatureResult __asm__("d_09d0db28");
extern CMapViewerRequest dataManagementDumpsRequest __asm__("d_09d0db0c");
extern const CMapViewerParameter dataManagementDumpsRoleName __asm__("d_09d0dafc");
extern const CMapViewerParameter dataManagementDumpsParam __asm__("d_09d0daec");
extern const CMapViewerResult dataManagementDumpsResult __asm__("d_09d0dae4");
extern CMapViewerRequest dumpDebugMsgRequest __asm__("d_09d0d4ec");
extern const CMapViewerParameter dumpDebugMsgRoleName __asm__("d_09d0d4dc");
extern const CMapViewerResult dumpDebugMsgResult __asm__("d_09d0d4d4");
extern CMapViewerRequest dumpStyleDBStatusRequest __asm__("d_09d0d4b8");
extern const CMapViewerParameter dumpStyleDBStatusRoleName __asm__("d_09d0d4a8");
extern const CMapViewerResult dumpStyleDBStatusResult __asm__("d_09d0d4a0");
extern CMapViewerRequest routeBrowserRequestSetRouteAttributesRequest __asm__("d_09d0d978");
extern const CMapViewerParameter routeBrowserRequestSetRouteAttributesRoleName __asm__("d_09d0d968");
extern const CMapViewerParameter routeBrowserRequestSetRouteAttributesResetOtherAttributes __asm__("d_09d0d958");
extern const CMapViewerParameter routeBrowserRequestSetRouteAttributesFromCar __asm__("d_09d0d948");
extern const CMapViewerParameter routeBrowserRequestSetRouteAttributesAutoUpdate __asm__("d_09d0d938");
extern const CMapViewerResult routeBrowserRequestSetRouteAttributesResult __asm__("d_09d0d930");
extern CMapViewerRequest routeBrowserRequestZoomToRoutesRequest __asm__("d_09d0d914");
extern const CMapViewerParameter routeBrowserRequestZoomToRoutesRoleName __asm__("d_09d0d904");
extern const CMapViewerParameter routeBrowserRequestZoomToRoutesResetOtherAttributes __asm__("d_09d0d8f4");
extern const CMapViewerParameter routeBrowserRequestZoomToRoutesFromCar __asm__("d_09d0d8e4");
extern const CMapViewerParameter routeBrowserRequestZoomToRoutesAutoUpdate __asm__("d_09d0d8d4");
extern const CMapViewerResult routeBrowserRequestZoomToRoutesResult __asm__("d_09d0d8cc");
extern const CGMapViewFeatures testFeatures __asm__("d_09d0ec08");

int handleTriggerTest() __asm__("FUN_08d43268");

int handleTriggerTest()
{
    CHBString roleName;
    int number = 0;
    int first = 0;
    int second = 0;
    triggerTestRequest.argument(triggerTestRoleName, roleName);
    triggerTestRequest.argument(triggerTestTestNumber, number);
    triggerTestRequest.argument(triggerTestVValue1, first);
    triggerTestRequest.argument(triggerTestVValue2, second);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->triggerTest(number, first, second);
        triggerTestRequest.setResult(triggerTestResult, CHBString(textOk));
    } else {
        triggerTestRequest.setResult(triggerTestResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleRequestTestNewFeature() __asm__("FUN_08d43350");

int handleRequestTestNewFeature()
{
    CHBString roleName;
    requestTestNewFeatureRequest.argument(requestTestNewFeatureRoleName, roleName);
    int type;
    requestTestNewFeatureRequest.argument(requestTestNewFeatureFeatureType, type);
    int parameter;
    requestTestNewFeatureRequest.argument(requestTestNewFeatureParam, parameter);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewParameters parameters;
        parameters.append(parameter);
        view->dump((EMapViewDump)type, parameters);
        requestTestNewFeatureRequest.setResult(requestTestNewFeatureResult, CHBString(textOk));
    } else {
        requestTestNewFeatureRequest.setResult(requestTestNewFeatureResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleDataManagementDumps() __asm__("FUN_08d43458");

int handleDataManagementDumps()
{
    CHBString roleName;
    dataManagementDumpsRequest.argument(dataManagementDumpsRoleName, roleName);
    int parameter;
    dataManagementDumpsRequest.argument(dataManagementDumpsParam, parameter);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewParameters parameters;
        parameters.append(parameter);
        view->dump(eDumpDataManagement, parameters);
        dataManagementDumpsRequest.setResult(dataManagementDumpsResult, CHBString(textOk));
    } else {
        dataManagementDumpsRequest.setResult(dataManagementDumpsResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleDumpDebugMsg() __asm__("FUN_08d440e0");

int handleDumpDebugMsg()
{
    CHBString roleName;
    dumpDebugMsgRequest.argument(dumpDebugMsgRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewParameters parameters;
        view->dump(eDumpDebugMessages, parameters);
        dumpDebugMsgRequest.setResult(dumpDebugMsgResult, CHBString(textOk));
    } else {
        dumpDebugMsgRequest.setResult(dumpDebugMsgResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleDumpStyleDBStatus() __asm__("FUN_08d441bc");

int handleDumpStyleDBStatus()
{
    CHBString roleName;
    dumpStyleDBStatusRequest.argument(dumpStyleDBStatusRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewParameters parameters;
        view->dump(eDumpStyles, parameters);
        dumpStyleDBStatusRequest.setResult(dumpStyleDBStatusResult, CHBString(textOk));
    } else {
        dumpStyleDBStatusRequest.setResult(dumpStyleDBStatusResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleRouteBrowserRequestSetRouteAttributes() __asm__("FUN_08d43800");

int handleRouteBrowserRequestSetRouteAttributes()
{
    CHBString roleName;
    routeBrowserRequestSetRouteAttributesRequest.argument(routeBrowserRequestSetRouteAttributesRoleName, roleName);
    int isReset;
    routeBrowserRequestSetRouteAttributesRequest.argument(routeBrowserRequestSetRouteAttributesResetOtherAttributes, isReset);
    int isFromCar;
    routeBrowserRequestSetRouteAttributesRequest.argument(routeBrowserRequestSetRouteAttributesFromCar, isFromCar);
    int isUpdated;
    routeBrowserRequestSetRouteAttributesRequest.argument(routeBrowserRequestSetRouteAttributesAutoUpdate, isUpdated);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setRouteAttributes(testFeatures, isReset != 0, isFromCar != 0, isUpdated != 0);
        routeBrowserRequestSetRouteAttributesRequest.setResult(routeBrowserRequestSetRouteAttributesResult, CHBString(textOk));
    } else {
        routeBrowserRequestSetRouteAttributesRequest.setResult(routeBrowserRequestSetRouteAttributesResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleRouteBrowserRequestZoomToRoutes() __asm__("FUN_08d438fc");

int handleRouteBrowserRequestZoomToRoutes()
{
    CHBString roleName;
    routeBrowserRequestZoomToRoutesRequest.argument(routeBrowserRequestZoomToRoutesRoleName, roleName);
    int isReset;
    routeBrowserRequestZoomToRoutesRequest.argument(routeBrowserRequestZoomToRoutesResetOtherAttributes, isReset);
    int isFromCar;
    routeBrowserRequestZoomToRoutesRequest.argument(routeBrowserRequestZoomToRoutesFromCar, isFromCar);
    int isUpdated;
    routeBrowserRequestZoomToRoutesRequest.argument(routeBrowserRequestZoomToRoutesAutoUpdate, isUpdated);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->zoomToRoutes(testFeatures, isReset != 0, isFromCar != 0, isUpdated != 0);
        routeBrowserRequestZoomToRoutesRequest.setResult(routeBrowserRequestZoomToRoutesResult, CHBString(textOk));
    } else {
        routeBrowserRequestZoomToRoutesRequest.setResult(routeBrowserRequestZoomToRoutesResult, CHBString(textWrongRoleName));
    }
    return 0;
}
