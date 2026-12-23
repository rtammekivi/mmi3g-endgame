/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 atexit=0x0804bfac _ZN15CGMapViewClientC2Ev=0x08d2d144 _ZN15CGMapViewClientD2Ev=0x08d2d168 _ZTV23CGDummyMapEventConsumer=0x098347ac __tcf_0=0x08d41620 _ZGVZ21handleGetAntiAliasingvE8consumer=0x09d0f0d0 _ZZ21handleGetAntiAliasingvE8consumer=0x09d0f0f0 __tcf_1=0x08d42200 _ZGVZ12handleFreezevE8consumer=0x09d0f0c8 _ZZ12handleFreezevE8consumer=0x09d0f100 __tcf_2=0x08d423bc _ZGVZ23handleUnfreezeConfirmedvE8consumer=0x09d0f0c0 _ZZ23handleUnfreezeConfirmedvE8consumer=0x09d0f110 __tcf_3=0x08d42858 _ZGVZ28handleRequestInfoForPositionvE8consumer=0x09d0f0b8 _ZZ28handleRequestInfoForPositionvE8consumer=0x09d0f120 __tcf_4=0x08d42a00 _ZGVZ24handleRequestGeoPositionvE8consumer=0x09d0f0b0 _ZZ24handleRequestGeoPositionvE8consumer=0x09d0f130 __tcf_5=0x08d43d10 _ZGVZ31handleRequestUnpackPOIContainervE8consumer=0x09d0f0a8 _ZZ31handleRequestUnpackPOIContainervE8consumer=0x09d0f140 */
#pragma interface
#include "CGMapViewCommands.h"

extern CMapViewerRequest getAntiAliasingRequest __asm__("d_09d0e550");
extern const CMapViewerParameter getAntiAliasingRoleName __asm__("d_09d0e540");
extern const CMapViewerResult getAntiAliasingResult __asm__("d_09d0e538");
extern CMapViewerRequest freezeRequest __asm__("d_09d0e0c8");
extern const CMapViewerParameter freezeRoleName __asm__("d_09d0e0b8");
extern const CMapViewerResult freezeResult __asm__("d_09d0e0b0");
extern CMapViewerRequest unfreezeConfirmedRequest __asm__("d_09d0e060");
extern const CMapViewerParameter unfreezeConfirmedRoleName __asm__("d_09d0e050");
extern const CMapViewerResult unfreezeConfirmedResult __asm__("d_09d0e048");
extern CMapViewerRequest requestInfoForPositionRequest __asm__("d_09d0df70");
extern const CMapViewerParameter requestInfoForPositionRoleName __asm__("d_09d0df60");
extern const CMapViewerParameter requestInfoForPositionXpos __asm__("d_09d0df50");
extern const CMapViewerParameter requestInfoForPositionYpos __asm__("d_09d0df40");
extern const CMapViewerParameter requestInfoForPositionForPOIs __asm__("d_09d0df30");
extern const CMapViewerParameter requestInfoForPositionForCities __asm__("d_09d0df20");
extern const CMapViewerParameter requestInfoForPositionForStreets __asm__("d_09d0df10");
extern const CMapViewerResult requestInfoForPositionResult __asm__("d_09d0df08");
extern CMapViewerRequest requestGeoPositionRequest __asm__("d_09d0deb8");
extern const CMapViewerParameter requestGeoPositionRoleName __asm__("d_09d0dea8");
extern const CMapViewerResult requestGeoPositionResult __asm__("d_09d0dea0");
extern CMapViewerRequest requestUnpackPOIContainerRequest __asm__("d_09d0d60c");
extern const CMapViewerParameter requestUnpackPOIContainerRoleName __asm__("d_09d0d5fc");
extern const CMapViewerParameter requestUnpackPOIContainerIdlow __asm__("d_09d0d5ec");
extern const CMapViewerParameter requestUnpackPOIContainerIdhigh __asm__("d_09d0d5dc");
extern const CMapViewerResult requestUnpackPOIContainerResult __asm__("d_09d0d5d4");

class CGMapViewClient {
public:
    CGMapViewClient();
    virtual ~CGMapViewClient();
    virtual void processEvent(const void *event) = 0;

private:
    int m_4[3];
};

class CGDummyMapEventConsumer : public CGMapViewClient {
public:
    CGDummyMapEventConsumer() {}
    virtual ~CGDummyMapEventConsumer() {}
    virtual void processEvent(const void *event);
};

int handleGetAntiAliasing() __asm__("FUN_08d41644");

int handleGetAntiAliasing()
{
    CHBString roleName;
    getAntiAliasingRequest.argument(getAntiAliasingRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        static CGDummyMapEventConsumer consumer;
        view->requestAntiAliasing(&consumer);
        getAntiAliasingRequest.setResult(getAntiAliasingResult, CHBString(textOk));
    } else {
        getAntiAliasingRequest.setResult(getAntiAliasingResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleFreeze() __asm__("FUN_08d42224");

int handleFreeze()
{
    CHBString roleName;
    freezeRequest.argument(freezeRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        static CGDummyMapEventConsumer consumer;
        view->freeze(&consumer);
        freezeRequest.setResult(freezeResult, CHBString(textOk));
    } else {
        freezeRequest.setResult(freezeResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleUnfreezeConfirmed() __asm__("FUN_08d423e0");

int handleUnfreezeConfirmed()
{
    CHBString roleName;
    unfreezeConfirmedRequest.argument(unfreezeConfirmedRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        static CGDummyMapEventConsumer consumer;
        view->unfreeze(&consumer);
        unfreezeConfirmedRequest.setResult(unfreezeConfirmedResult, CHBString(textOk));
    } else {
        unfreezeConfirmedRequest.setResult(unfreezeConfirmedResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleRequestInfoForPosition() __asm__("FUN_08d4287c");

int handleRequestInfoForPosition()
{
    CHBString roleName;
    int x = 0;
    int y = 0;
    int isForPois = 0;
    int isForCities = 0;
    int isForStreets = 0;
    requestInfoForPositionRequest.argument(requestInfoForPositionRoleName, roleName);
    requestInfoForPositionRequest.argument(requestInfoForPositionXpos, x);
    requestInfoForPositionRequest.argument(requestInfoForPositionYpos, y);
    requestInfoForPositionRequest.argument(requestInfoForPositionForPOIs, isForPois);
    requestInfoForPositionRequest.argument(requestInfoForPositionForCities, isForCities);
    requestInfoForPositionRequest.argument(requestInfoForPositionForStreets, isForStreets);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        static CGDummyMapEventConsumer consumer;
        int layers = (isForPois ? 64 : 0) | (isForCities ? 16 : 0) | (isForStreets ? 4 : 0) | (isForStreets ? 8 : 0);
        view->requestInfo(&consumer, x, y, 0, layers, 1);
        requestInfoForPositionRequest.setResult(requestInfoForPositionResult, CHBString(textOk));
    } else {
        requestInfoForPositionRequest.setResult(requestInfoForPositionResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleRequestGeoPosition() __asm__("FUN_08d42a24");

int handleRequestGeoPosition()
{
    CHBString roleName;
    requestGeoPositionRequest.argument(requestGeoPositionRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        static CGDummyMapEventConsumer consumer;
        view->requestGeoPosition(&consumer);
        requestGeoPositionRequest.setResult(requestGeoPositionResult, CHBString(textOk));
    } else {
        requestGeoPositionRequest.setResult(requestGeoPositionResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleRequestUnpackPOIContainer() __asm__("FUN_08d43d34");

int handleRequestUnpackPOIContainer()
{
    CHBString roleName;
    int low = 0;
    int high = 0;
    requestUnpackPOIContainerRequest.argument(requestUnpackPOIContainerRoleName, roleName);
    requestUnpackPOIContainerRequest.argument(requestUnpackPOIContainerIdlow, low);
    requestUnpackPOIContainerRequest.argument(requestUnpackPOIContainerIdhigh, high);
    unsigned long long id = (unsigned long long)(unsigned)high << 32;
    id += (unsigned)low;
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        static CGDummyMapEventConsumer consumer;
        view->unpackPoiContainer(&consumer, id);
        requestUnpackPOIContainerRequest.setResult(requestUnpackPOIContainerResult, CHBString(textOk));
    } else {
        requestUnpackPOIContainerRequest.setResult(requestUnpackPOIContainerResult, CHBString(textWrongRoleName));
    }
    return 0;
}
