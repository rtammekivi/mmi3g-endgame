/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CSPHMapViewerSAEventnwEj=0x0807e738 _ZN20CSPHMapViewerSAEventC1Eisiiii=0x08700b78 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int nextEventCounter() __asm__("FUN_08700ad0");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo eventTrace __asm__("d_09d7dde0");
extern const char sourceFile[] __asm__("s_099869b8");
extern const char getNumberOfPOIsResponse[] __asm__("s_09988d04");
extern const char unpackPOIContainerResultResponse[] __asm__("s_09988d40");
extern const char configureFlagsResponse[] __asm__("s_09988d84");
extern const char showLandmarkResponse[] __asm__("s_09988dbc");
extern const char getInfoForPositionResponse[] __asm__("s_09988df4");
extern const char readyUpdate[] __asm__("s_09988e30");
extern const char currentViewIndexUpdate[] __asm__("s_09988e60");
extern const char currentViewTypeUpdate[] __asm__("s_09988e9c");
extern const char dayNightViewUpdate[] __asm__("s_09988ed8");
extern const char viewConfiguredListUpdate[] __asm__("s_09988f10");
extern const char viewScreenViewPortUpdate[] __asm__("s_09988f4c");
extern const char viewVisibleUpdate[] __asm__("s_09988f88");
extern const char viewFreezeUpdate[] __asm__("s_09988fc0");
extern const char zoomLevelUpdate[] __asm__("s_09988ff4");
extern const char zoomListUpdate[] __asm__("s_09989028");
extern const char zoomListIndexUpdate[] __asm__("s_0998905c");
extern const char mapRotationUpdate[] __asm__("s_09989094");
extern const char mapPositionUpdate[] __asm__("s_099890cc");
extern const char mapOrientationUpdate[] __asm__("s_09989104");
extern const char carPositionUpdate[] __asm__("s_0998913c");
extern const char tmcVisibleUpdate[] __asm__("s_09989174");
extern const char poiVisibleUpdate[] __asm__("s_099891a8");
extern const char autoZoomEnabledUpdate[] __asm__("s_099891dc");
extern const char manoeuvreZoomEnabledUpdate[] __asm__("s_09989218");
extern const char zoomEngineStateUpdate[] __asm__("s_09989258");
extern const char recommendedZoomUpdate[] __asm__("s_09989294");
extern const char manoeuvreViewsAvailableUpdate[] __asm__("s_099892d0");
extern const char manoeuvreViewActiveUpdate[] __asm__("s_09989314");
extern const char type3DUpdate[] __asm__("s_09989354");
extern const char rBInfoOfSelectedSegmentsUpdate[] __asm__("s_09989384");
extern const char mapModeUpdate[] __asm__("s_099893c8");
extern const char selectedPoiUpdate[] __asm__("s_099893fc");
extern const char speedAndFlowVisibleUpdate[] __asm__("s_09989434");
extern const char availableRoutesUpdate[] __asm__("s_09989474");
extern const char viewPortUpdate[] __asm__("s_099894b0");
extern const char unknownEvent[] __asm__("s_099894e4");

struct GetInfoForPositionResultItem {
    int m_0[34];
};

struct ViewScreenViewPortItem;

struct MapPosition {
    int m_0[2];
};

struct CarPosition {
    int m_0[2];
};

struct PoiVisibleItem;

struct RBInfoOfSelectedSegments {
    int m_0[2];
};

struct AvailableRoutesItem;

struct ViewPort {
    int m_0[4];
};

struct ConfigureFlagsResultList {
    int count() const { return m_0; }
    const unsigned &at(int index) const __asm__("FUN_080d3950");

    int m_0;
    char m_4[12];
};

struct GetInfoForPositionResultList {
    int count() const { return m_0; }
    const GetInfoForPositionResultItem &at(int index) const __asm__("FUN_085645a0");

    int m_0;
};

struct ViewConfiguredListList {
    int count() const { return m_0; }
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");

    int m_0;
    char m_4[12];
};

struct ViewScreenViewPortList {
    int count() const { return m_0; }
    const ViewScreenViewPortItem &at(int index) const __asm__("FUN_085646b8");

    int m_0;
    char m_4[24];
};

struct ViewVisibleList {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_081c8ddc");

    int m_0;
    char m_4[12];
};

struct ViewFreezeList {
    int count() const { return m_0; }
    const int &at(int index) const __asm__("FUN_081c8ddc");

    int m_0;
    char m_4[12];
};

struct ZoomListList {
    int count() const { return m_0; }
    const float &at(int index) const __asm__("FUN_08124e74");

    int m_0;
    char m_4[12];
};

struct PoiVisibleList {
    int count() const { return m_0; }
    const PoiVisibleItem &at(int index) const __asm__("FUN_08563c2c");

    int m_0;
    char m_4[16];
};

struct ManoeuvreViewsAvailableList {
    int count() const { return m_0; }
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");

    int m_0;
    char m_4[12];
};

struct AvailableRoutesList {
    int count() const { return m_0; }
    const AvailableRoutesItem &at(int index) const __asm__("FUN_09056c68");

    int m_0;
    char m_4[32];
};

struct CSPHMapViewerSAEvent {
    CSPHMapViewerSAEvent(int service, short id, int a, int b, int counter, int session);
    void *operator new(unsigned size) throw();
    virtual void destroyInPlace();
    virtual void destroy();
    void setType(int kind, short type)
    {
        m_kind = kind;
        m_type = type;
    }
    void putInt64(long long value) __asm__("FUN_09052abc");
    template <class T> void writeInt64(const T &value) { putInt64(value); }
    void putBool(int value) __asm__("FUN_09052b14");
    template <class T> void writeBool(const T &value) { putBool(value); }
    void putInt32(int value) __asm__("FUN_08700a80");
    template <class T> void writeInt32(const T &value) { putInt32(value); }
    void putFloat(float value) __asm__("FUN_09052b6c");
    template <class T> void writeFloat(const T &value) { putFloat(value); }
    void putInt16(short value) __asm__("FUN_08703dcc");
    void writeInt16(const short &value) { putInt16(value); }
    void put(const GetInfoForPositionResultItem &value) __asm__("FUN_090554b8");
    void put(const ViewScreenViewPortItem &value) __asm__("FUN_090551e4");
    void put(const MapPosition &value) __asm__("FUN_090552dc");
    void put(const CarPosition &value) __asm__("FUN_090550ec");
    void put(const PoiVisibleItem &value) __asm__("FUN_090553b8");
    void put(const RBInfoOfSelectedSegments &value) __asm__("FUN_09054fe8");
    void put(const AvailableRoutesItem &value) __asm__("FUN_0905561c");
    void put(const ViewPort &value) __asm__("FUN_0905569c");

    char m_4[28];
    int m_kind;
    short m_type;
    char m_38[42];
};

struct CSPHMapViewerSAAttributes {
    char m_0[100];
    int m_ready;
    unsigned char m_currentViewIndex;
    char m_105[3];
    int m_currentViewType;
    int m_dayNightView;
    ViewConfiguredListList m_viewConfiguredList;
    ViewScreenViewPortList m_viewScreenViewPort;
    ViewVisibleList m_viewVisible;
    ViewFreezeList m_viewFreeze;
    float m_zoomLevel;
    ZoomListList m_zoomList;
    int m_zoomListIndex;
    short m_mapRotation;
    char m_218[2];
    MapPosition m_mapPosition;
    int m_mapOrientation;
    CarPosition m_carPosition;
    int m_tmcVisible;
    PoiVisibleList m_poiVisible;
    int m_autoZoomEnabled;
    int m_manoeuvreZoomEnabled;
    int m_zoomEngineState;
    float m_recommendedZoom;
    ManoeuvreViewsAvailableList m_manoeuvreViewsAvailable;
    int m_manoeuvreViewActive;
    int m_type3D;
    RBInfoOfSelectedSegments m_rBInfoOfSelectedSegments;
    int m_mapMode;
    GetInfoForPositionResultItem m_selectedPoi;
    int m_speedAndFlowVisible;
    AvailableRoutesList m_availableRoutes;
    ViewPort m_viewPort;
    int m_zoomLevelValid;
    int m_mapRotationValid;
    int m_readyValid;
    int m_mapOrientationValid;
    int m_mapPositionValid;
    int m_viewFreezeValid;
    int m_currentViewIndexValid;
    int m_viewVisibleValid;
    int m_viewScreenViewPortValid;
    int m_zoomListValid;
    int m_zoomListIndexValid;
    int m_carPositionValid;
    int m_tmcVisibleValid;
    int m_poiVisibleValid;
    int m_autoZoomEnabledValid;
    int m_manoeuvreZoomEnabledValid;
    int m_manoeuvreViewsAvailableValid;
    int m_manoeuvreViewActiveValid;
    int m_currentViewTypeValid;
    int m_type3DValid;
    int m_dayNightViewValid;
    int m_recommendedZoomValid;
    int m_zoomEngineStateValid;
    int m_viewConfiguredListValid;
    int m_rBInfoOfSelectedSegmentsValid;
    int m_mapModeValid;
    int m_selectedPoiValid;
    int m_speedAndFlowVisibleValid;
    int m_availableRoutesValid;
    int m_viewPortValid;
    char m_628[20];
    unsigned m_getNumberOfPOIsResult;
    int m_unpackPOIContainerResultResult;
    ConfigureFlagsResultList m_configureFlagsResult;
    float m_showLandmarkResult;
    GetInfoForPositionResultList m_getInfoForPositionResult;
};

class CSPHMapViewerSA {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int session(unsigned id);
    void onEvent(unsigned id) __asm__("FUN_09056ca0");

private:
    const CSPHMapViewerSAAttributes *attributes() const { return m_attributes; }
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
    int flag(int valid) __asm__("FUN_086fcffe");
    int send(CSPHMapViewerSAEvent *event) __asm__("FUN_086fe934");

    char m_4[176];
    CSPHMapViewerSAAttributes *m_attributes;
};

static inline CSPHMapViewerSAEvent *createEvent(int session, const short &id, int counter)
{
    CSPHMapViewerSAEvent *event = new CSPHMapViewerSAEvent(17, id, 0, 0, counter, session);
    if (!event)
        hbAssertFailed(2700, sourceFile);
    return event;
}

void CSPHMapViewerSA::onEvent(unsigned id)
{
    CHBTrace trace(&eventTrace);
    if (!m_attributes)
        hbAssertFailed(2691, sourceFile);
    CSPHMapViewerSAEvent *event = createEvent(session(id), this->id(), nextEventCounter());
    if (id == 0x80000001) {
        trace.info(getNumberOfPOIsResponse, name(), 2000);
        event->setType(4, 2000);
        event->writeInt64(attributes()->m_getNumberOfPOIsResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000000) {
        trace.info(unpackPOIContainerResultResponse, name(), 2001);
        event->setType(4, 2001);
        event->writeBool(attributes()->m_unpackPOIContainerResultResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000002) {
        trace.info(configureFlagsResponse, name(), 2002);
        event->setType(4, 2002);
        const ConfigureFlagsResultList &list = attributes()->m_configureFlagsResult;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->writeInt64(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
    } else if (id == 0x80000003) {
        trace.info(showLandmarkResponse, name(), 2003);
        event->setType(4, 2003);
        event->writeFloat(attributes()->m_showLandmarkResult);
        if (lockStatus(&saLock) != -1)
            goto fail;
    } else if (id == 0x80000004) {
        trace.info(getInfoForPositionResponse, name(), 2004);
        event->setType(4, 2004);
        const GetInfoForPositionResultList &list = attributes()->m_getInfoForPositionResult;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
    } else if (id == 0xc0000002) {
        event->setType(2, 1);
        int valid = attributes()->m_readyValid;
        event->writeBool(attributes()->m_ready);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(readyUpdate, name(), 1, flag(valid));
    } else if (id == 0xc0000006) {
        event->setType(2, 2);
        int valid = attributes()->m_currentViewIndexValid;
        event->putInt16(attributes()->m_currentViewIndex);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(currentViewIndexUpdate, name(), 2, flag(valid));
    } else if (id == 0xc0000012) {
        event->setType(2, 3);
        int valid = attributes()->m_currentViewTypeValid;
        event->writeInt32(attributes()->m_currentViewType);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(currentViewTypeUpdate, name(), 3, flag(valid));
    } else if (id == 0xc0000014) {
        event->setType(2, 4);
        int valid = attributes()->m_dayNightViewValid;
        event->writeBool(attributes()->m_dayNightView);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(dayNightViewUpdate, name(), 4, flag(valid));
    } else if (id == 0xc0000017) {
        event->setType(2, 5);
        int valid = attributes()->m_viewConfiguredListValid;
        const ViewConfiguredListList &list = attributes()->m_viewConfiguredList;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            short value = list.at(i);
            event->writeInt16(value);
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(viewConfiguredListUpdate, name(), 5, flag(valid));
    } else if (id == 0xc0000008) {
        event->setType(2, 6);
        int valid = attributes()->m_viewScreenViewPortValid;
        const ViewScreenViewPortList &list = attributes()->m_viewScreenViewPort;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(viewScreenViewPortUpdate, name(), 6, flag(valid));
    } else if (id == 0xc0000007) {
        event->setType(2, 7);
        int valid = attributes()->m_viewVisibleValid;
        const ViewVisibleList &list = attributes()->m_viewVisible;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->writeBool(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(viewVisibleUpdate, name(), 7, flag(valid));
    } else if (id == 0xc0000005) {
        event->setType(2, 8);
        int valid = attributes()->m_viewFreezeValid;
        const ViewFreezeList &list = attributes()->m_viewFreeze;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->writeBool(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(viewFreezeUpdate, name(), 8, flag(valid));
    } else if (id == 0xc0000000) {
        event->setType(2, 9);
        int valid = attributes()->m_zoomLevelValid;
        event->writeFloat(attributes()->m_zoomLevel);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(zoomLevelUpdate, name(), 9, flag(valid));
    } else if (id == 0xc0000009) {
        event->setType(2, 10);
        int valid = attributes()->m_zoomListValid;
        const ZoomListList &list = attributes()->m_zoomList;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->writeFloat(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(zoomListUpdate, name(), 10, flag(valid));
    } else if (id == 0xc000000a) {
        event->setType(2, 11);
        int valid = attributes()->m_zoomListIndexValid;
        event->writeInt32(attributes()->m_zoomListIndex);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(zoomListIndexUpdate, name(), 11, flag(valid));
    } else if (id == 0xc0000001) {
        event->setType(2, 12);
        int valid = attributes()->m_mapRotationValid;
        event->writeInt16(attributes()->m_mapRotation);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(mapRotationUpdate, name(), 12, flag(valid));
    } else if (id == 0xc0000004) {
        event->setType(2, 13);
        int valid = attributes()->m_mapPositionValid;
        event->put(attributes()->m_mapPosition);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(mapPositionUpdate, name(), 13, flag(valid));
    } else if (id == 0xc0000003) {
        event->setType(2, 14);
        int valid = attributes()->m_mapOrientationValid;
        event->writeInt32(attributes()->m_mapOrientation);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(mapOrientationUpdate, name(), 14, flag(valid));
    } else if (id == 0xc000000b) {
        event->setType(2, 15);
        int valid = attributes()->m_carPositionValid;
        event->put(attributes()->m_carPosition);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(carPositionUpdate, name(), 15, flag(valid));
    } else if (id == 0xc000000c) {
        event->setType(2, 16);
        int valid = attributes()->m_tmcVisibleValid;
        event->writeBool(attributes()->m_tmcVisible);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(tmcVisibleUpdate, name(), 16, flag(valid));
    } else if (id == 0xc000000d) {
        event->setType(2, 17);
        int valid = attributes()->m_poiVisibleValid;
        const PoiVisibleList &list = attributes()->m_poiVisible;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(poiVisibleUpdate, name(), 17, flag(valid));
    } else if (id == 0xc000000e) {
        event->setType(2, 18);
        int valid = attributes()->m_autoZoomEnabledValid;
        event->writeBool(attributes()->m_autoZoomEnabled);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(autoZoomEnabledUpdate, name(), 18, flag(valid));
    } else if (id == 0xc000000f) {
        event->setType(2, 19);
        int valid = attributes()->m_manoeuvreZoomEnabledValid;
        event->writeBool(attributes()->m_manoeuvreZoomEnabled);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(manoeuvreZoomEnabledUpdate, name(), 19, flag(valid));
    } else if (id == 0xc0000016) {
        event->setType(2, 20);
        int valid = attributes()->m_zoomEngineStateValid;
        event->writeInt32(attributes()->m_zoomEngineState);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(zoomEngineStateUpdate, name(), 20, flag(valid));
    } else if (id == 0xc0000015) {
        event->setType(2, 21);
        int valid = attributes()->m_recommendedZoomValid;
        event->writeFloat(attributes()->m_recommendedZoom);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(recommendedZoomUpdate, name(), 21, flag(valid));
    } else if (id == 0xc0000010) {
        event->setType(2, 22);
        int valid = attributes()->m_manoeuvreViewsAvailableValid;
        const ManoeuvreViewsAvailableList &list = attributes()->m_manoeuvreViewsAvailable;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            short value = list.at(i);
            event->writeInt16(value);
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(manoeuvreViewsAvailableUpdate, name(), 22, flag(valid));
    } else if (id == 0xc0000011) {
        event->setType(2, 23);
        int valid = attributes()->m_manoeuvreViewActiveValid;
        event->writeInt32(attributes()->m_manoeuvreViewActive);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(manoeuvreViewActiveUpdate, name(), 23, flag(valid));
    } else if (id == 0xc0000013) {
        event->setType(2, 24);
        int valid = attributes()->m_type3DValid;
        event->writeInt32(attributes()->m_type3D);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(type3DUpdate, name(), 24, flag(valid));
    } else if (id == 0xc0000018) {
        event->setType(2, 25);
        int valid = attributes()->m_rBInfoOfSelectedSegmentsValid;
        event->put(attributes()->m_rBInfoOfSelectedSegments);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(rBInfoOfSelectedSegmentsUpdate, name(), 25, flag(valid));
    } else if (id == 0xc0000019) {
        event->setType(2, 26);
        int valid = attributes()->m_mapModeValid;
        event->writeInt32(attributes()->m_mapMode);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(mapModeUpdate, name(), 26, flag(valid));
    } else if (id == 0xc000001a) {
        event->setType(2, 27);
        int valid = attributes()->m_selectedPoiValid;
        event->put(attributes()->m_selectedPoi);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(selectedPoiUpdate, name(), 27, flag(valid));
    } else if (id == 0xc000001b) {
        event->setType(2, 28);
        int valid = attributes()->m_speedAndFlowVisibleValid;
        event->writeBool(attributes()->m_speedAndFlowVisible);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(speedAndFlowVisibleUpdate, name(), 28, flag(valid));
    } else if (id == 0xc000001c) {
        event->setType(2, 29);
        int valid = attributes()->m_availableRoutesValid;
        const AvailableRoutesList &list = attributes()->m_availableRoutes;
        int count = list.count();
        event->writeInt32(count);
        if (lockStatus(&saLock) != -1)
            goto fail;
        for (int i = 0; i < count; ++i) {
            event->put(list.at(i));
            if (lockStatus(&saLock) != -1)
                goto fail;
        }
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(availableRoutesUpdate, name(), 29, flag(valid));
    } else if (id == 0xc000001d) {
        event->setType(2, 30);
        int valid = attributes()->m_viewPortValid;
        event->put(attributes()->m_viewPort);
        if (lockStatus(&saLock) != -1)
            goto fail;
        event->putInt32(flag(valid));
        if (lockStatus(&saLock) != -1)
            goto fail;
        trace.info(viewPortUpdate, name(), 30, flag(valid));
    } else {
        trace.error(unknownEvent, name(), id);
        goto done;
    }
    if (!event)
        hbAssertFailed(3359, sourceFile);
    if (!send(event))
        hbAssertFailed(3361, sourceFile);
    return;
fail:
    if (lockStatus(&saLock) == -1)
        hbAssertFailed(3368, sourceFile);
done:
    if (event)
        event->destroy();
}
