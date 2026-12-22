/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_major;
    short m_minor;
    short m_patch;
};

class CGMapAttributeA {
public:
    CGMapAttributeA &operator=(const CGMapAttributeA &other) __asm__("FUN_08166e30");

private:
    int m_data[5];
};

class CGMapScreenAreaList {
public:
    CGMapScreenAreaList &operator=(const CGMapScreenAreaList &other) __asm__("FUN_0811695c");

private:
    int m_data[7];
};

class CIntList {
public:
    CIntList &operator=(const CIntList &other) __asm__("FUN_081153c4");

private:
    int m_data[4];
};

class CGMapAttributeD {
public:
    CGMapAttributeD &operator=(const CGMapAttributeD &other) __asm__("FUN_08d667cc");

private:
    int m_data[4];
};

class CScaleList {
public:
    CScaleList &operator=(const CScaleList &other) __asm__("FUN_081152c8");

private:
    int m_data[4];
};

struct SMapPoint {
    int m_x;
    int m_y;
};

struct SMapOffset {
    SMapOffset &operator=(const SMapOffset &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

class CGMapScreenPoint {
public:
    CGMapScreenPoint &operator=(const CGMapScreenPoint &other) __asm__("FUN_08d66378");

private:
    int m_data[2];
};

class CGMapObjectFlagList {
public:
    CGMapObjectFlagList &operator=(const CGMapObjectFlagList &other) __asm__("FUN_081151f0");

private:
    int m_data[5];
};

class CGMapTransformedObject {
public:
    CGMapTransformedObject &operator=(const CGMapTransformedObject &other) __asm__("FUN_08d67c24");

private:
    int m_data[42];
};

class CMapTypeZoomList {
public:
    CMapTypeZoomList &operator=(const CMapTypeZoomList &other) __asm__("FUN_08121778");

private:
    int m_data[5];
};

class CGMapManeuverViews {
public:
    CGMapManeuverViews &operator=(const CGMapManeuverViews &other) __asm__("FUN_08d68180");

private:
    int m_data[22];
};

class CGMapScrollSettings {
public:
    CGMapScrollSettings &operator=(const CGMapScrollSettings &other) __asm__("FUN_08d6731c");

private:
    int m_data[5];
};

class CGMapCameraAngles {
public:
    CGMapCameraAngles &operator=(const CGMapCameraAngles &other) __asm__("FUN_08d31550");

private:
    int m_data[6];
};

class CGMapRouteStateList {
public:
    CGMapRouteStateList &operator=(const CGMapRouteStateList &other) __asm__("FUN_08123e94");

private:
    int m_data[13];
};

class CFlagLayoutList {
public:
    CFlagLayoutList &operator=(const CFlagLayoutList &other) __asm__("FUN_08166d5c");

private:
    int m_data[6];
};

class CNavLocation {
public:
    CNavLocation &operator=(const CNavLocation &other) __asm__("FUN_0834498c");

private:
    int m_data[8];
};

class CGMapSelectedObject {
public:
    CGMapSelectedObject &operator=(const CGMapSelectedObject &other) __asm__("FUN_081668fc");

private:
    int m_data[45];
};

class CUnsignedList {
public:
    CUnsignedList &operator=(const CUnsignedList &other) __asm__("FUN_080d6bd4");

private:
    int m_data[4];
};

struct SSGMapAppMessageData {
    const int &status() const { return m_status; }
    const bool &isReady() const { return m_isReady; }
    const int &instance() const { return m_instance; }
    const int &mapType() const { return m_mapType; }
    const CGMapAttributeA &availableViews() const { return m_availableViews; }
    const CGMapScreenAreaList &screenAreas() const { return m_screenAreas; }
    const CIntList &visibleLayers() const { return m_visibleLayers; }
    const CIntList &mapTypes() const { return m_mapTypes; }
    const int &trafficState() const { return m_trafficState; }
    const int &brandState() const { return m_brandState; }
    const int &overviewState() const { return m_overviewState; }
    const CGMapAttributeD &camera() const { return m_camera; }
    const CScaleList &scales() const { return m_scales; }
    const int &scaleIndex() const { return m_scaleIndex; }
    const int &colorScheme() const { return m_colorScheme; }
    const int &cardState() const { return m_cardState; }
    const SMapOffset &carPosition() const { return m_carPosition; }
    const CGMapScreenPoint &hotPoint() const { return m_hotPoint; }
    const short &rotation() const { return m_rotation; }
    const int &zoomState() const { return m_zoomState; }
    const CGMapObjectFlagList &objectFlags() const { return m_objectFlags; }
    const CGMapTransformedObject &selection() const { return m_selection; }
    const int &autoZoomState() const { return m_autoZoomState; }
    const CMapTypeZoomList &dayZooms() const { return m_dayZooms; }
    const CMapTypeZoomList &nightZooms() const { return m_nightZooms; }
    const int &maneuverZoomState() const { return m_maneuverZoomState; }
    const CGMapManeuverViews &maneuverViews() const { return m_maneuverViews; }
    const int &viewState() const { return m_viewState; }
    const int &scrollState() const { return m_scrollState; }
    const float &scale() const { return m_scale; }
    const CGMapScrollSettings &scrollSettings() const { return m_scrollSettings; }
    const CGMapCameraAngles &angles() const { return m_angles; }
    const int &orientation() const { return m_orientation; }
    const int &windowState() const { return m_windowState; }
    const CGMapRouteStateList &routes() const { return m_routes; }
    const CFlagLayoutList &flagLayouts() const { return m_flagLayouts; }
    const CNavLocation &topLeft() const { return m_topLeft; }
    const CNavLocation &bottomRight() const { return m_bottomRight; }
    const CGMapSelectedObject &selectedObject() const { return m_selectedObject; }
    const int &jobId() const { return m_jobId; }
    const CUnsignedList &jobIds() const { return m_jobIds; }
    const SMapPoint &position() const { return m_position; }
    const float &distance() const { return m_distance; }

    int m_status;
    bool m_isReady;
    int m_instance;
    int m_mapType;
    CGMapAttributeA m_availableViews;
    CGMapScreenAreaList m_screenAreas;
    CIntList m_visibleLayers;
    CIntList m_mapTypes;
    int m_trafficState;
    int m_brandState;
    int m_overviewState;
    CGMapAttributeD m_camera;
    CScaleList m_scales;
    int m_scaleIndex;
    int m_colorScheme;
    int m_cardState;
    SMapOffset m_carPosition;
    CGMapScreenPoint m_hotPoint;
    short m_rotation;
    int m_zoomState;
    CGMapObjectFlagList m_objectFlags;
    CGMapTransformedObject m_selection;
    int m_autoZoomState;
    CMapTypeZoomList m_dayZooms;
    CMapTypeZoomList m_nightZooms;
    int m_maneuverZoomState;
    CGMapManeuverViews m_maneuverViews;
    int m_viewState;
    int m_scrollState;
    float m_scale;
    CGMapScrollSettings m_scrollSettings;
    CGMapCameraAngles m_angles;
    int m_orientation;
    int m_windowState;
    CGMapRouteStateList m_routes;
    CFlagLayoutList m_flagLayouts;
    CNavLocation m_topLeft;
    CNavLocation m_bottomRight;
    CGMapSelectedObject m_selectedObject;
    int m_jobId;
    CUnsignedList m_jobIds;
    SMapPoint m_position;
    float m_distance;
};

class CSGMapAppMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const SSGMapAppMessageData &data() const { return m_data; }
    const unsigned &type() const { return m_type; }
    const unsigned &id() const { return m_id; }
    const int &sequence() const { return m_sequence; }

private:
    char m_pad0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_pad44[12];
    SSGMapAppMessageData m_data;
};

struct SResponseMap {
    int m_0[7];
    const unsigned *m_ids;
};

class CSGMapAppClient {
public:
    void handleMessage(const CSGMapAppMessage &message) __asm__("FUN_08dcbb48");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_pad0[36];
    CInterfaceVersion m_version;
    char m_pad42[58];
    int m_status;
    bool m_isReady;
    int m_instance;
    int m_mapType;
    CGMapAttributeA m_availableViews;
    CGMapScreenAreaList m_screenAreas;
    CIntList m_visibleLayers;
    CIntList m_mapTypes;
    int m_trafficState;
    int m_brandState;
    int m_overviewState;
    CGMapAttributeD m_camera;
    CScaleList m_scales;
    int m_scaleIndex;
    int m_colorScheme;
    int m_cardState;
    SMapOffset m_carPosition;
    CGMapScreenPoint m_hotPoint;
    short m_rotation;
    int m_zoomState;
    CGMapObjectFlagList m_objectFlags;
    CGMapTransformedObject m_selection;
    int m_autoZoomState;
    CMapTypeZoomList m_dayZooms;
    CMapTypeZoomList m_nightZooms;
    int m_maneuverZoomState;
    CGMapManeuverViews m_maneuverViews;
    int m_viewState;
    int m_scrollState;
    float m_scale;
    CGMapScrollSettings m_scrollSettings;
    CGMapCameraAngles m_angles;
    int m_orientation;
    int m_windowState;
    CGMapRouteStateList m_routes;
    CFlagLayoutList m_flagLayouts;
    char m_pad740[172];
    CNavLocation m_topLeft;
    CNavLocation m_bottomRight;
    CGMapSelectedObject m_selectedObject;
    int m_jobId;
    CUnsignedList m_jobIds;
    SMapPoint m_position;
    float m_distance;
};

extern const SResponseMap responseMap __asm__("d_09d0fa80");

void CSGMapAppClient::handleMessage(const CSGMapAppMessage &message)
{
    unsigned id = message.id();
    unsigned attribute = id;
    unsigned type = message.type();
    int isValid = 0;
    switch (type) {
    case 0x202:
        isValid = 1;
    case 0x203:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_status = message.data().status();
                break;
            case 0xc0000003:
                m_isReady = message.data().isReady();
                break;
            case 0xc0000013:
                m_instance = message.data().instance();
                break;
            case 0xc0000004:
                m_mapType = message.data().mapType();
                break;
            case 0xc000001b:
                m_availableViews = message.data().availableViews();
                break;
            case 0xc0000006:
                m_screenAreas = message.data().screenAreas();
                break;
            case 0xc0000017:
                m_visibleLayers = message.data().visibleLayers();
                break;
            case 0xc0000002:
                m_mapTypes = message.data().mapTypes();
                break;
            case 0xc0000021:
                m_trafficState = message.data().trafficState();
                break;
            case 0xc000001c:
                m_brandState = message.data().brandState();
                break;
            case 0xc000001a:
                m_overviewState = message.data().overviewState();
                break;
            case 0xc0000007:
                m_camera = message.data().camera();
                break;
            case 0xc0000009:
                m_scales = message.data().scales();
                break;
            case 0xc0000008:
                m_scaleIndex = message.data().scaleIndex();
                break;
            case 0xc0000001:
                m_colorScheme = message.data().colorScheme();
                break;
            case 0xc0000020:
                m_cardState = message.data().cardState();
                break;
            case 0xc000000c:
                m_carPosition = message.data().carPosition();
                break;
            case 0xc000001d:
                m_hotPoint = message.data().hotPoint();
                break;
            case 0xc000001f:
                m_rotation = message.data().rotation();
                break;
            case 0xc000000a:
                m_zoomState = message.data().zoomState();
                break;
            case 0xc000000b:
                m_objectFlags = message.data().objectFlags();
                break;
            case 0xc0000018:
                m_selection = message.data().selection();
                break;
            case 0xc0000010:
                m_autoZoomState = message.data().autoZoomState();
                break;
            case 0xc000000d:
                m_dayZooms = message.data().dayZooms();
                break;
            case 0xc0000012:
                m_nightZooms = message.data().nightZooms();
                break;
            case 0xc000000f:
                m_maneuverZoomState = message.data().maneuverZoomState();
                break;
            case 0xc000000e:
                m_maneuverViews = message.data().maneuverViews();
                break;
            case 0xc0000011:
                m_viewState = message.data().viewState();
                break;
            case 0xc0000016:
                m_scrollState = message.data().scrollState();
                break;
            case 0xc0000015:
                m_scale = message.data().scale();
                break;
            case 0xc0000019:
                m_scrollSettings = message.data().scrollSettings();
                break;
            case 0xc0000005:
                m_angles = message.data().angles();
                break;
            case 0xc0000014:
                m_orientation = message.data().orientation();
                break;
            case 0xc000001e:
                m_windowState = message.data().windowState();
                break;
            case 0xc0000022:
                m_routes = message.data().routes();
                break;
            case 0xc0000023:
                m_flagLayouts = message.data().flagLayouts();
                break;
            }
        }
        break;
    case 0x200:
        isValid = 1;
    case 0x201:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0x80000000:
                m_topLeft = message.data().topLeft();
                m_bottomRight = message.data().bottomRight();
                break;
            case 0x80000001:
                m_selectedObject = message.data().selectedObject();
                break;
            case 0x80000002:
                m_jobId = message.data().jobId();
                break;
            case 0x80000003:
                m_jobIds = message.data().jobIds();
                break;
            case 0x80000004:
                m_position = message.data().position();
                m_distance = message.data().distance();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned response = responseMap.m_ids[id];
        if (response < 0xc0000000) {
            setAttributeState(response, 1);
            attribute = response;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.sequence());
}
