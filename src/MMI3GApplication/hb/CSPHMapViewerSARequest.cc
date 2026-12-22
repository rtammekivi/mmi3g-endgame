/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CSPHMapViewerSARequestC1Ev=0x09056b30 _ZN22CSPHMapViewerSARequestD1Ev=0x09056bf8 _ZN24ConfigureVisiblePOIsListC1Ei=0x09058274 _ZN24ConfigureVisiblePOIsListD1Ev=0x08562a64 _ZN18ConfigureFlagsListC1Ei=0x090582a8 _ZN18ConfigureFlagsListD1Ev=0x09056a78 _ZN18ConfigureFlagsItemC1Ev=0x09052bf4 */
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7ddec");
extern const char sourceFile[] __asm__("s_099869b8");
extern const char unknownRequest[] __asm__("s_09989560");

struct ScreenViewPort {
    int m_0[4];
};

struct MapPosition {
    int m_0[2];
};

struct ScreenPosition {
    int m_0[2];
};

struct MapLocation {
    int m_0[26];
};

struct ConfigureVisiblePOIsItem {
    int m_0[2];
};

struct ConfigureFlagsItem {
    ConfigureFlagsItem();

    int m_0[4];
};

struct ConfigureVisiblePOIsList {
    ConfigureVisiblePOIsList(int count);
    ~ConfigureVisiblePOIsList();
    ConfigureVisiblePOIsList &operator=(const ConfigureVisiblePOIsList &other) __asm__("FUN_090583bc");
    void append(const ConfigureVisiblePOIsItem &item) __asm__("FUN_085667e8");

    int m_0[5];
};

struct ConfigureFlagsList {
    ConfigureFlagsList(int count);
    ~ConfigureFlagsList();
    ConfigureFlagsList &operator=(const ConfigureFlagsList &other) __asm__("FUN_0905865c");
    void append(const ConfigureFlagsItem &item) __asm__("FUN_090585b0");

    int m_0[7];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readShort(short &value) __asm__("FUN_086fcf04");
    void readBool(int &value) __asm__("FUN_09052b3c");
    void readFloat(float &value) __asm__("FUN_09052b94");
    void readLong(long long &value) __asm__("FUN_09052ae4");
    void readString(CHBString &value) __asm__("FUN_08703df4");
    void get(ScreenViewPort &value) __asm__("FUN_09055154");
    void get(MapPosition &value) __asm__("FUN_0905526c");
    void get(ScreenPosition &value) __asm__("FUN_0905507c");
    void get(MapLocation &value) __asm__("FUN_090e4640");
    void get(ConfigureVisiblePOIsItem &value) __asm__("FUN_09055344");
    void get(ConfigureFlagsItem &value) __asm__("FUN_09055424");
};

struct CSPHMapViewerSARequest {
    CSPHMapViewerSARequest();
    ~CSPHMapViewerSARequest();
    void send() __asm__("FUN_09058a74");

    short m_client;
    short m_type;
    char m_4[4];
    char m_viewSetScreenViewportValue;
    ScreenViewPort m_viewSetScreenViewportValue2;
    char m_viewSetVisibleValue;
    int m_viewSetVisibleValue2;
    char m_viewFreezeValue;
    int m_viewFreezeValue2;
    char m_44[2];
    char m_selectViewValue;
    int m_setViewTypeValue;
    int m_setModeValue;
    MapPosition m_setMapPositionValue;
    MapPosition m_setMapViewPortValue;
    short m_setMapViewPortValue2;
    int m_setMapViewPortValue3;
    char m_80[4];
    float m_setZoomLevelValue;
    int m_setZoomLevelValue2;
    short m_setRotationValue;
    int m_setOrientationValue;
    ScreenPosition m_setOrientationValue2;
    MapLocation m_setMapViewportByLDValue;
    MapLocation m_setMapViewportByLDValue2;
    int m_setLocationValue;
    char m_setLocationValue2;
    MapLocation m_setLocationByLocationValue;
    MapLocation m_setLocationByLocationAndViewValue;
    short m_setLocationByLocationAndViewValue2;
    int m_setLocationByLocationAndViewValue3;
    ScreenPosition m_setCarPositionValue;
    char m_548[2];
    short m_startScrollToDirectionValue;
    char m_552[4];
    ConfigureVisiblePOIsList m_configureVisiblePOIsValue;
    int m_showTMCMessagesValue;
    int m_goToTMCMessageValue;
    int m_autoZoomEnableValue;
    int m_manoeuvreZoomEnableValue;
    int m_setType3DValue;
    char m_configureISZValue;
    int m_selectManoeuvreViewValue;
    int m_selectManoeuvreViewValue2;
    char m_608[4];
    CHBString m_setDistanceStringValue;
    char m_616[4];
    int m_rBSelectAlternativeRouteValue;
    int m_rBSetSegmentScalesValue;
    int m_rBSetSegmentScalesValue2;
    char m_632[4];
    ScreenPosition m_showLandmarkValue;
    long long m_showLandmarkValue2;
    char m_652[4];
    long long m_unpackPOIContainerValue;
    char m_664[4];
    int m_configureFlagsValue;
    ConfigureFlagsList m_configureFlagsValue2;
    ScreenViewPort m_setZoomAreaValue;
    char m_716[4];
    int m_showSpeedAndFlowValue;
    int m_rBSetPositionValue;
    int m_setCitymodelVisibleValue;
    int m_changeCarUpdateIntervalValue;
    short m_scrollToDirectionValue;
    int m_scrollToDirectionValue2;
    short m_scrollToDirectionValue3;
    char m_746[2];
};

class CSPHMapViewerSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_09058a94");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHMapViewerSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(2166, sourceFile);
    short type = stream->m_type;
    CSPHMapViewerSARequest request;
    CSPHMapViewerSARequest *message = &request;
    message->m_client = id();
    message->m_type = type;
    if (type == 1000) {
        short value;
        stream->readShort(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_viewSetScreenViewportValue = value;
        stream->get(request.m_viewSetScreenViewportValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1001) {
        short value;
        stream->readShort(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_viewSetVisibleValue = value;
        stream->readBool(request.m_viewSetVisibleValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
        short value;
        stream->readShort(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_viewFreezeValue = value;
        stream->readBool(request.m_viewFreezeValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1003) {
    } else if (type == 1004) {
    } else if (type == 1005) {
        short value;
        stream->readShort(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_selectViewValue = value;
    } else if (type == 1006) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setViewTypeValue = value;
    } else if (type == 1007) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setModeValue = value;
    } else if (type == 1008) {
        stream->get(request.m_setMapPositionValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1009) {
        stream->get(request.m_setMapViewPortValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readShort(request.m_setMapViewPortValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_setMapViewPortValue3);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1010) {
    } else if (type == 1011) {
    } else if (type == 1012) {
        stream->readFloat(request.m_setZoomLevelValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_setZoomLevelValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1013) {
        stream->readShort(request.m_setRotationValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1014) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setOrientationValue = value;
        stream->get(request.m_setOrientationValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1015) {
        stream->get(request.m_setMapViewportByLDValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->get(request.m_setMapViewportByLDValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1016) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setLocationValue = value;
        short value2;
        stream->readShort(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setLocationValue2 = value2;
    } else if (type == 1017) {
        stream->get(request.m_setLocationByLocationValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1018) {
        stream->get(request.m_setLocationByLocationAndViewValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readShort(request.m_setLocationByLocationAndViewValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readInt(request.m_setLocationByLocationAndViewValue3);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1019) {
        stream->get(request.m_setCarPositionValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1020) {
    } else if (type == 1021) {
    } else if (type == 1022) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_startScrollToDirectionValue = value;
    } else if (type == 1023) {
    } else if (type == 1024) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value;
        ConfigureVisiblePOIsList list(count);
        for (int i = 0; i < count; ++i) {
            ConfigureVisiblePOIsItem item;
            stream->get(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(item);
        }
        request.m_configureVisiblePOIsValue = list;
    } else if (type == 1025) {
        stream->readBool(request.m_showTMCMessagesValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1026) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_goToTMCMessageValue = value;
    } else if (type == 1027) {
        stream->readBool(request.m_autoZoomEnableValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1028) {
        stream->readBool(request.m_manoeuvreZoomEnableValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1029) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_setType3DValue = value;
    } else if (type == 1030) {
        short value;
        stream->readShort(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_configureISZValue = value;
    } else if (type == 1031) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_selectManoeuvreViewValue = value;
        stream->readBool(request.m_selectManoeuvreViewValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1032) {
    } else if (type == 1033) {
        stream->readString(request.m_setDistanceStringValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1034) {
    } else if (type == 1035) {
    } else if (type == 1036) {
        stream->readInt(request.m_rBSelectAlternativeRouteValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1037) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_rBSetSegmentScalesValue = value;
        long long value2;
        stream->readLong(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_rBSetSegmentScalesValue2 = value2;
    } else if (type == 1038) {
    } else if (type == 1039) {
    } else if (type == 1040) {
    } else if (type == 1041) {
        stream->get(request.m_showLandmarkValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        stream->readLong(request.m_showLandmarkValue2);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1042) {
    } else if (type == 1043) {
        stream->readLong(request.m_unpackPOIContainerValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1044) {
    } else if (type == 1045) {
    } else if (type == 1046) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_configureFlagsValue = value;
        int value2;
        stream->readInt(value2);
        if (lockStatus(&saLock) != -1)
            return 0;
        int count = value2;
        ConfigureFlagsList list(count);
        for (int i = 0; i < count; ++i) {
            ConfigureFlagsItem item;
            stream->get(item);
            if (lockStatus(&saLock) != -1)
                return 0;
            list.append(item);
        }
        request.m_configureFlagsValue2 = list;
    } else if (type == 1047) {
        stream->get(request.m_setZoomAreaValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1048) {
    } else if (type == 1049) {
        stream->readBool(request.m_showSpeedAndFlowValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1050) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_rBSetPositionValue = value;
    } else if (type == 1051) {
        stream->readBool(request.m_setCitymodelVisibleValue);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1052) {
        long long value;
        stream->readLong(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_changeCarUpdateIntervalValue = value;
    } else if (type == 1053) {
        stream->readShort(request.m_scrollToDirectionValue);
        if (lockStatus(&saLock) != -1)
            return 0;
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_scrollToDirectionValue2 = value;
        stream->readShort(request.m_scrollToDirectionValue3);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
