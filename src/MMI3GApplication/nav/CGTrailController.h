#ifndef CGTRAILCONTROLLER_H
#define CGTRAILCONTROLLER_H

#pragma interface

#include "../hb/CGHydraContainerServer.h"
#include "CGHeapObject.h"

class CMostTrackpoint {
public:
    CMostTrackpoint();
    ~CMostTrackpoint();
    CMostTrackpoint &operator=(const CMostTrackpoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_distance = other.m_distance;
        m_stamp = other.m_stamp;
        m_20 = other.m_20;
        m_course = other.m_course;
        m_28 = other.m_28;
        return *this;
    }

    int m_0;
    int m_x;
    int m_y;
    unsigned m_distance;
    unsigned m_stamp;
    int m_20;
    unsigned short m_course;
    int m_28;
};

class CMostTrackpointList {
public:
    CMostTrackpointList();
    ~CMostTrackpointList();

private:
    int m_0[42];
};

class CMostTrackpointData {
public:
    CMostTrackpointData();
    ~CMostTrackpointData();
    int count() const __asm__("FUN_08e300c8");
    const CMostTrackpoint &at(int index) const __asm__("FUN_08e30304");

private:
    int m_0[277];
};

class CMostTrailDevice {
public:
    CMostTrailDevice(unsigned char instance);
    ~CMostTrailDevice();
    int latestTrackpoint(CMostTrackpoint &trackpoint) __asm__("FUN_08e27db8");
    int trackpoints(int &position, CMostTrackpointData &data) __asm__("FUN_08e279a4");
    void requestTrackpoints(int first, int count, int fields, CMostTrackpointList &list) __asm__("FUN_08e2755c");

private:
    int m_0[47];
};

class CMostTrailNumber {
public:
    int value8() const __asm__("FUN_0809d03c");
    int value16() const __asm__("FUN_0809d2a8");
    unsigned value() const __asm__("FUN_0809d514");
    int set(int value) __asm__("FUN_0809d558");

private:
    int m_0[6];
};

class CMostTrailFlags {
public:
    int isSet(int index) const __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");

private:
    int m_0[23];
};

class CMostTrailInfo {
public:
    const CMostTrailNumber &first() const { return m_first; }
    const CMostTrailNumber &size() const { return m_size; }
    const CMostTrailNumber &last() const { return m_last; }
    const CMostTrailNumber &end() const { return m_end; }

private:
    char m_0[424];
    CMostTrailNumber m_first;
    CMostTrailNumber m_size;
    CMostTrailNumber m_last;
    CMostTrailNumber m_end;
};

class CMostTrailMemory {
public:
    int isReady() __asm__("FUN_0819b3bc");
    int startNotificationCheck() __asm__("FUN_08c6d43a");

    int m_0[83];
    CMostTrailFlags m_flags;
    int m_424[2];
    CMostTrailNumber m_request;
    CMostTrailNumber m_used;
    CMostTrailNumber m_total;
    CMostTrailNumber m_level;
    CMostTrailNumber m_tracks;
    CMostTrailNumber m_points;
    CMostTrailNumber m_free;
};

class CMostTrailErrorInfo {
public:
    ~CMostTrailErrorInfo();
    const unsigned char *data() const __asm__("FUN_0807d964");

private:
    int m_0[6];
};

class CMostTrailState {
public:
    const CMostTrailNumber &value() const { return m_value; }

private:
    char m_0[424];
    CMostTrailNumber m_value;
};

class CMostTrailError {
public:
    CMostTrailErrorInfo info() const __asm__("FUN_08409f6c");
    int code() const __asm__("FUN_080b40c0");
};

class CMostTrailClient {
public:
    CMostTrailInfo *info() const __asm__("FUN_081a91ec");
    CMostTrailInfo *mode() const __asm__("FUN_081a9234");
    CMostTrailInfo *update() const __asm__("FUN_081a921c");
    CMostTrailMemory *memory() const __asm__("FUN_081a918c");
    CMostTrailState *state() const __asm__("FUN_081a8b50");
    CMostTrailError *error() const __asm__("FUN_081a912c");
    void connect() __asm__("FUN_08c6e434");
    unsigned char instance() const { return m_instance; }

private:
    int m_0[16];
    unsigned char m_instance;
};

class CTrailDeviceListener;

class CMostTrailClients {
public:
    CMostTrailClient *open(CTrailDeviceListener *listener, int instance) __asm__("FUN_080b45e8");
};

class CMostTrailFactory {
public:
    virtual ~CMostTrailFactory();
    virtual CMostTrailClients *clients();
};

CMostTrailFactory *trailFactory() __asm__("FUN_0818228c");

class CTrailTimerListener;

class CTrailTimer {
public:
    CTrailTimer(CTrailTimerListener *listener);
    ~CTrailTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

class CTrailDeviceListener {
public:
    CTrailDeviceListener();
    virtual ~CTrailDeviceListener();
    virtual void device2();
    virtual void device3();
    virtual void device4();

private:
    int m_4[3];
};

class CTrailTimerListener {
public:
    CTrailTimerListener();
    virtual ~CTrailTimerListener();

private:
    int m_4[3];
};

class CGTrailController;

struct CMostTrailMessage {
    unsigned m_reason;
    short m_4;
    unsigned short m_function;
};

struct CMostTrailEvent {
    int m_0[5];
    CMostTrailMessage m_message;
};

class CGMostTrailSotCom : public CTrailDeviceListener, public CTrailTimerListener {
public:
    CGMostTrailSotCom(CGTrailController &controller);
    virtual ~CGMostTrailSotCom();
    static int create(CGTrailController &controller, CGMostTrailSotCom *&trail) __asm__("FUN_08ca57ac");
    static void destroy(CGMostTrailSotCom *trail) __asm__("FUN_08ca49ec");
    void attach() __asm__("FUN_08ca4b24");
    void detach() __asm__("FUN_08ca4be0");
    void processEvent(const void *event) __asm__("FUN_08ca4a54");
    void processMessage(CMostTrailEvent *event) __asm__("FUN_08ca5088");
    void processOperable(int isOperable) __asm__("FUN_08ca4a9c");
    void processTrackpointMode() __asm__("FUN_08ca4cfc");
    void processTrackpointMemoryUtilization() __asm__("FUN_08ca4dc4");
    void processTrackpointUpdate() __asm__("FUN_08ca4ef4");
    void processTrackpointDataGet() __asm__("FUN_08ca4fac");
    void processTrackInfo() __asm__("FUN_08ca4c9c");
    void processTrackpointLatest() __asm__("FUN_08ca4e88");
    int requestTrackpoints(int first, int count) __asm__("FUN_08ca5500");
    int requestMemoryUtilisation(int size) __asm__("FUN_08ca5578");

private:
    CGTrailController *m_controller;
    CMostTrailClient *m_client;
    CMostTrailDevice m_device;
    CTrailTimer m_timer;
    int m_isConnected;
    int m_isOperable;
};

class CMostTrailList {
public:
    CMostTrailList();
    ~CMostTrailList();
    int size() const { return m_count; }
    CGMostTrailSotCom *&at(int index) __asm__("FUN_0805f3e4");
    void insert(int index, int count, CGMostTrailSotCom *const &trail) __asm__("FUN_0805f480");
    void removeLast() __asm__("FUN_0805f304");
    void add(CGMostTrailSotCom *trail) { insert(m_count, 1, trail); }

private:
    int m_count;
    int m_capacity;
    CGMostTrailSotCom **m_data;
};

class CMostTrailDeviceList : public CMostTrailList {
public:
    CMostTrailDeviceList() : m_default(0) {}

private:
    CGMostTrailSotCom *m_default;
};

class CTrailMutex {
public:
    CTrailMutex(int recursive, int shared);
    ~CTrailMutex();

private:
    int m_0[2];
};

struct CHydraAccessor {
    int m_kind;
    unsigned m_address;
    unsigned m_end;
    int m_id;
    int m_count;
};

class CHydraTypeList {
public:
    int count() const { return m_count; }
    short &operator[](int index) __asm__("FUN_08c9da88");

private:
    int m_count;
};

class CHydraLayerList {
public:
    void insert(int index, int count, const int *layers) __asm__("FUN_0806bdc8");
    void append(const int &layer) { insert(m_count, 1, &layer); }

private:
    int m_count;
};

struct SHydraTrailRange {
    int m_count;
    int m_layer;
    long long m_position;
    long long m_destination;
    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
};

class CGHydraController {
public:
    CGHydraController(CGHydraServer *server);
    virtual ~CGHydraController();
    virtual void controller2();
    virtual void printVersionInformation(int kind);

protected:
    CGHydraServer *m_server;
    int m_8;
};

class CGContainerObject {
public:
    void addReference() __asm__("FUN_080b6ef0");

private:
    int m_0[7];
};

class CTrailBounds {
public:
    CTrailBounds() __asm__("FUN_08ca1598");

    int m_length;
    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
    int m_isValid;
};

struct STrailPoint {
    int m_x;
    int m_y;
    unsigned short m_course;
    unsigned short m_distance;
    unsigned m_stamp;
    int m_16;
    unsigned short m_20;
};

class CTrailTile {
public:
    int lastIndex() const __asm__("FUN_08ca15a8");
    void setLastIndex(int index) __asm__("FUN_08ca15ac");
    unsigned pointsSize() const __asm__("FUN_08ca15b6");
    CTrailBounds &bounds() __asm__("FUN_08ca15bc");
    void setBounds(const CTrailBounds &bounds) __asm__("FUN_08ca15c4");
    char *points() __asm__("FUN_08ca15d0");
    STrailPoint *list() __asm__("FUN_08ca15d0");
    STrailPoint &point(int index) { return reinterpret_cast<STrailPoint *>(points())[index]; }
    int isUsed() const __asm__("FUN_08ca15d6");
    int size() const __asm__("FUN_08ca15b0");
    int time() const { return m_time; }
    static void retain(CTrailTile *tile) __asm__("FUN_08cf0d28");
    static void release(CTrailTile *tile) __asm__("FUN_08cf0d50");

private:
    int m_0[4];
    int m_time;
};

class CGTrailTile {
public:
    CGTrailTile();
    CGTrailTile(const CGTrailTile &other);
    ~CGTrailTile();
    void clear() __asm__("FUN_08cc4954");
    CGTrailTile &operator=(const CGTrailTile &other) __asm__("FUN_08cf0c30");
    static CGTrailTile create(int size, int heap) __asm__("FUN_08cf0cc4");
    CTrailTile *operator->() const __asm__("FUN_08cf0c58");
    int isValid() const { return m_object != 0; }
    int isNull() const { return m_object == 0; }

private:
    CTrailTile *m_object;
};

struct STrailBounds {
    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
};

template <class T> struct CHBList;
struct CGLayerInfo;
class CTrailCoordinateList;

struct STrackpointUpdate {
    unsigned m_first;
    unsigned m_last;
    int m_firstIndex;
    int m_lastIndex;
    int m_kind;
    int m_isSync;
    unsigned short m_added;
};

class CGTrailController : public CGHydraController {
public:
    CGTrailController(CGHydraServer *server);
    virtual ~CGTrailController();
    virtual void printVersionInformation(int kind) __asm__("FUN_08ca1624");
    static int create(CGHydraServer *server, CGTrailController *&controller) __asm__("FUN_08ca4588");
    void destroy() __asm__("FUN_08ca4494");
    void resetLatest() __asm__("FUN_08ca15de");
    void requestGetContainersInArea(int session, int context, int layer, const CTrailCoordinateList &area) __asm__("FUN_08ca4688");
    void requestGetLayerInfo(int layer, CHBList<CGLayerInfo> &layers) __asm__("FUN_08ca4838");
    void clearTrackpoints() __asm__("FUN_08ca1a18");
    void extendBounds(int x, int y) __asm__("FUN_08ca1b88");
    void requestGetSingleContainer(int session, int context, int layer, long long container) __asm__("FUN_08ca16d4");
    int findStamp(unsigned stamp, int &index, int &isBefore, int &isAfter) __asm__("FUN_08ca232c");
    void findRange(unsigned first, unsigned last, int &firstIndex, int &lastIndex) __asm__("FUN_08ca2634");
    void cloneTrackpointBuffer() __asm__("FUN_08ca21b0");
    void notifyBounds(long long position, long long destination) __asm__("FUN_08ca283c");
    void addLayers(CHydraTypeList &types, CHydraLayerList &layers) __asm__("FUN_08ca4530");
    void requestFreeContainer(const CHydraAccessor &accessor) __asm__("FUN_08ca17d8");
    void resetTrackpoints() __asm__("FUN_08ca15f2");
    void setBufferSize(unsigned size) __asm__("FUN_08ca160c");
    void allocTrackpointBuffer() __asm__("FUN_08ca1aec");
    void releaseTrackpoints() __asm__("FUN_08ca1ac4");
    int pushTrackpointUpdate(int first, int last, int kind, int isSync) __asm__("FUN_08ca1bf8");
    void addUpdateBounds(int isReset, int first, int last) __asm__("FUN_08ca1870");
    int clearPoints(int first, int last) __asm__("FUN_08ca1d68");
    void invalidateBounds() __asm__("FUN_08ca2180");
    void requestBufferCheck() __asm__("FUN_08ca2b3c");
    void doTrackpointUpdates(int count) __asm__("FUN_08ca2bdc");
    void completeSyncWithNavi() __asm__("FUN_08ca2f14");
    void notifyTrackInfo(unsigned first, unsigned size) __asm__("FUN_08ca1d64");
    void notifyNaviBufferSizeChanged(unsigned size) __asm__("FUN_08ca361c");
    void notifyMemoryUtilizationInfos(unsigned used, unsigned total, unsigned level, unsigned tracks, unsigned points, unsigned free) __asm__("FUN_08ca3500");
    void notifyTrackpointsUpdated(unsigned first, unsigned last, unsigned count, int isDeleted, int isInserted) __asm__("FUN_08ca40bc");
    void notifyTrackpointListArrived(const CMostTrackpointData &data, int isFirst) __asm__("FUN_08ca3708");
    int requestMemoryUtilisation(int size) __asm__("FUN_08ca2ae8");
    int requestTrackpoints(int first, int count) __asm__("FUN_08ca2b80");
    void notifyNewLatestTrackpoint(const CMostTrackpoint &trackpoint) __asm__("FUN_08ca2f94");
    void detachTrails() __asm__("FUN_08ca42f4");
    void attachTrails() __asm__("FUN_08ca4338");
    void updateTrails() __asm__("FUN_08ca437c");
    void notifyLogDevOperabilityChanged(int isOperable) __asm__("FUN_08ca4398");
    void notifyLogDevConnectionChanged(int isConnected) __asm__("FUN_08ca4414");

private:
    CTrailMutex m_mutex;
    CMostTrailDeviceList m_trails;
    int m_isOpen;
    int m_isOperable;
    int m_isConnected;
    unsigned m_bufferSize;
    unsigned m_startIndex;
    unsigned m_56;
    unsigned m_60;
    unsigned m_maximumDifference;
    unsigned m_minimumStart;
    unsigned m_capacity;
    int m_tileSize;
    int m_count;
    int m_start;
    CMostTrackpoint m_first;
    CMostTrackpoint m_latest;
    CMostTrackpoint m_current;
    unsigned m_184;
    unsigned m_188;
    int m_192;
    int m_isUpdating;
    int m_200;
    int m_204;
    unsigned m_readPosition;
    unsigned m_writePosition;
    STrackpointUpdate m_updates[11];
    STrailBounds m_updateBounds;
    int m_isUpdateBoundsValid;
    CGTrailTile m_tile;
    CGTrailTile m_nextTile;
    int m_552;
    int m_556;
    int m_560;
    int m_564;
    int m_568;
};

#endif
