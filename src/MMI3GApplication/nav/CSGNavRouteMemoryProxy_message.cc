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

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_data[1];
};

class CGNavRouteInfoVector {
public:
    CGNavRouteInfoVector &operator=(const CGNavRouteInfoVector &other) __asm__("FUN_0817d378");

private:
    int m_data[15];
};

class CGNavMetaDataStream {
public:
    CGNavMetaDataStream &operator=(const CGNavMetaDataStream &other) __asm__("FUN_0807d6b4");

private:
    int m_data[6];
};

class CGNavMetaDataVector {
public:
    CGNavMetaDataVector &operator=(const CGNavMetaDataVector &other) __asm__("FUN_0817d718");

private:
    int m_data[11];
};

class CNavSegmentId {
public:
    CNavSegmentId &operator=(const CNavSegmentId &other) __asm__("FUN_08339850");

private:
    int m_data[4];
};

class CNavRoute {
public:
    CNavRoute &operator=(const CNavRoute &other) __asm__("FUN_0833f170");

private:
    int m_data[34];
};

class CNavRouteList {
public:
    CNavRouteList &operator=(const CNavRouteList &other) __asm__("FUN_0817dc8c");

private:
    int m_data[25];
};

struct SSGNavRouteMemoryMessageData {
    const int &capacity() const { return m_capacity; }
    const int &size() const { return m_size; }
    const int &state() const { return m_state; }
    const CGNavRouteInfoVector &routeInfos() const { return m_routeInfos; }
    const int &activeRoute() const { return m_activeRoute; }
    const int &key() const { return m_key; }
    const int &metaDataKey() const { return m_metaDataKey; }
    const CGNavMetaDataStream &metaData() const { return m_metaData; }
    const int &result() const { return m_result; }
    const CGNavMetaDataVector &metaDataEntries() const { return m_metaDataEntries; }
    const CNavSegmentId &segmentId() const { return m_segmentId; }
    const CNavRoute &route() const { return m_route; }
    const int &icon() const { return m_icon; }
    const CHBString &title() const { return m_title; }
    const long long &creationTime() const { return m_creationTime; }
    const long long &lastChangeTime() const { return m_lastChangeTime; }
    const long long &lastAccessTime() const { return m_lastAccessTime; }
    const int &changeCount() const { return m_changeCount; }
    const int &accessCount() const { return m_accessCount; }
    const CNavRouteList &routes() const { return m_routes; }

    int m_capacity;
    int m_size;
    int m_state;
    CGNavRouteInfoVector m_routeInfos;
    int m_activeRoute;
    int m_key;
    int m_metaDataKey;
    CGNavMetaDataStream m_metaData;
    int m_result;
    CGNavMetaDataVector m_metaDataEntries;
    CNavSegmentId m_segmentId;
    CNavRoute m_route;
    int m_icon;
    CHBString m_title;
    long long m_creationTime;
    long long m_lastChangeTime;
    long long m_lastAccessTime;
    int m_changeCount;
    int m_accessCount;
    CNavRouteList m_routes;
};

class CSGNavRouteMemoryMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const SSGNavRouteMemoryMessageData &data() const { return m_data; }
    const unsigned &type() const { return m_type; }
    const unsigned &id() const { return m_id; }
    const int &sequence() const { return m_sequence; }

private:
    char m_pad0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    char m_pad44[12];
    SSGNavRouteMemoryMessageData m_data;
};

struct SResponseMap {
    int m_0[7];
    const unsigned *m_ids;
};

class CSGNavRouteMemoryClient {
public:
    void handleMessage(const CSGNavRouteMemoryMessage &message) __asm__("FUN_08dcccb8");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_pad0[36];
    CInterfaceVersion m_version;
    char m_pad42[58];
    int m_capacity;
    int m_size;
    int m_state;
    CGNavRouteInfoVector m_routeInfos;
    int m_activeRoute;
    char m_pad176[80];
    int m_key;
    int m_metaDataKey;
    CGNavMetaDataStream m_metaData;
    int m_result;
    CGNavMetaDataVector m_metaDataEntries;
    CNavSegmentId m_segmentId;
    CNavRoute m_route;
    int m_icon;
    CHBString m_title;
    long long m_creationTime;
    long long m_lastChangeTime;
    long long m_lastAccessTime;
    int m_changeCount;
    int m_accessCount;
    CNavRouteList m_routes;
};

extern const SResponseMap responseMap __asm__("d_09d0faac");

void CSGNavRouteMemoryClient::handleMessage(const CSGNavRouteMemoryMessage &message)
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
            case 0xc0000002:
                m_capacity = message.data().capacity();
                break;
            case 0xc0000004:
                m_size = message.data().size();
                break;
            case 0xc0000003:
                m_state = message.data().state();
                break;
            case 0xc0000000:
                m_routeInfos = message.data().routeInfos();
                break;
            case 0xc0000001:
                m_activeRoute = message.data().activeRoute();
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
            case 0x80000002:
                m_key = message.data().key();
                m_metaDataKey = message.data().metaDataKey();
                m_metaData = message.data().metaData();
                m_result = message.data().result();
                break;
            case 0x80000004:
                m_metaDataEntries = message.data().metaDataEntries();
                m_result = message.data().result();
                break;
            case 0x80000001:
                m_key = message.data().key();
                m_segmentId = message.data().segmentId();
                m_route = message.data().route();
                m_icon = message.data().icon();
                m_title = message.data().title();
                m_result = message.data().result();
                break;
            case 0x80000003:
                m_creationTime = message.data().creationTime();
                m_lastChangeTime = message.data().lastChangeTime();
                m_lastAccessTime = message.data().lastAccessTime();
                m_changeCount = message.data().changeCount();
                m_accessCount = message.data().accessCount();
                m_result = message.data().result();
                break;
            case 0x80000000:
                m_key = message.data().key();
                m_segmentId = message.data().segmentId();
                m_result = message.data().result();
                break;
            case 0x80000005:
                m_result = message.data().result();
                m_routes = message.data().routes();
                break;
            case 0x80000006:
                m_result = message.data().result();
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
