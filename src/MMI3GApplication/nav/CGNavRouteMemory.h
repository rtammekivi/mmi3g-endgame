#ifndef CGNAVROUTEMEMORY_H
#define CGNAVROUTEMEMORY_H

#pragma interface
#include "CSGNavRouteMemoryProxy.h"
#include "CHBTrace.h"

enum {
    RM_OK,
    RM_FAILED,
    RM_FULL,
    RM_ROUTE_NOT_FOUND,
    RM_METADATA_NOT_FOUND,
    RM_OK_BUT_NOT_PERSISTENT,
    RM_ALREADY_EXIST
};

enum { RM_SORTED, RM_MANUAL };

class CGNavMetaDataStream {
public:
    CGNavMetaDataStream();
    CGNavMetaDataStream(const CGNavMetaDataStream &other);
    ~CGNavMetaDataStream();
    bool operator==(const CGNavMetaDataStream &other) const __asm__("FUN_0807d8e4");
    CGNavMetaDataStream &operator=(const CGNavMetaDataStream &other) __asm__("FUN_0807d6b4");
    int size() const { return m_size; }

private:
    int m_data[4];
    int m_size;
    int m_20;
};

class CGNavMetaData {
public:
    CGNavMetaData();
    CGNavMetaData(const unsigned &key, const CGNavMetaDataStream &value);
    ~CGNavMetaData();

    unsigned m_key;
    CGNavMetaDataStream m_value;
};

class CGNavMetaDataMap {
public:
    CGNavMetaDataMap();
    CGNavMetaDataMap(const CGNavMetaDataMap &other);
    ~CGNavMetaDataMap();
    CGNavMetaDataMap &operator=(const CGNavMetaDataMap &other) __asm__("FUN_08157628");
    const CGNavMetaData &operator[](int index) const __asm__("FUN_081537bc");
    const CGNavMetaDataStream &valueAt(int index) const __asm__("FUN_081537f4");
    int find(const unsigned &key) const __asm__("FUN_08157020");
    int findEntry(const CGNavMetaData &entry) const __asm__("FUN_08156fc8");
    void set(const unsigned &key, const CGNavMetaDataStream &value) __asm__("FUN_0815b2d0");
    void removeAt(int index) __asm__("FUN_0815ac20");
    void clear() __asm__("FUN_0815af90");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[11];
};

class CGNavRouteMemoryKeys {
public:
    CGNavRouteMemoryKeys();
    ~CGNavRouteMemoryKeys();
    unsigned &operator[](int index) __asm__("FUN_0806baf8");
    const unsigned &operator[](int index) const __asm__("FUN_080d3950");
    void resize(int count, const unsigned &fill) __asm__("FUN_0814b1e0");
    void append(const unsigned &key) __asm__("FUN_0806bec8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[3];
};

class CGNavRouteMemoryConfig;

class CGNavRouteInfo {
public:
    CGNavRouteInfo();
    ~CGNavRouteInfo() {}
    CHBString toString() const __asm__("FUN_083396b8");

    unsigned m_id;
    CHBString m_title;
    int m_icon;
    int m_size;
    int m_hasDisplayText;
    int m_isFromMemory;
    int m_isTrail;
    CNavSegmentId m_segmentId;
    int m_isVisible;
};

class CGNavRouteInfoVector {
public:
    CGNavRouteInfoVector();
    ~CGNavRouteInfoVector();
    CGNavRouteInfoVector &operator=(const CGNavRouteInfoVector &other) __asm__("FUN_0817d378");
    const CGNavRouteInfo &operator[](int index) const __asm__("FUN_08153114");
    CGNavRouteInfo &operator[](int index) __asm__("FUN_081532c4");
    int count() const { return m_count; }
    void clear() __asm__("FUN_0815c354");
    void append(const CGNavRouteInfo &info) __asm__("FUN_0815c500");

    int m_count;

private:
    int m_capacity;
    CGNavRouteInfo *m_data;
    CGNavRouteInfo m_default;
};

class CGNavRouteMemoryContainer {
public:
    CGNavRouteMemoryContainer();
    CGNavRouteMemoryContainer(const CGNavRouteMemoryConfig *config);
    CGNavRouteMemoryContainer(const CGNavRouteMemoryContainer &other);
    ~CGNavRouteMemoryContainer();
    CGNavRouteMemoryContainer &operator=(const CGNavRouteMemoryContainer &other) __asm__("FUN_08158828");
    CHBString toString() const __asm__("FUN_08158530");
    void getRouteInfo(CGNavRouteInfo &info) const __asm__("FUN_08158640");
    const CGNavRouteMemoryConfig *defaultConfig() const __asm__("FUN_081584fc");
    void setId(unsigned id) { m_id = id; }
    void setRoute(const CNavRoute &route) { m_route = route; }
    void setTitle(const CHBString &title) { m_title = title; }
    void setSegmentId(const CNavSegmentId &segmentId) { m_segmentId = segmentId; }

    unsigned m_id;
    CNavRoute m_route;
    int m_icon;
    CHBString m_title;
    CGNavMetaDataMap m_metaData;
    int m_isVisible;
    int m_isTrail;
    CNavSegmentId m_segmentId;
    const CGNavRouteMemoryConfig *const m_config;
    long long m_creationTime;
    long long m_lastChangeTime;
    long long m_lastAccessTime;
    int m_changeCount;
    int m_accessCount;
};

class CGNavRouteMemoryComparator {
public:
    int compare(const CGNavRouteMemoryContainer &a, const CGNavRouteMemoryContainer &b) const __asm__("FUN_0815c040");

private:
    int m_data[2];
};

class CGNavPersistenceClient;
class CGNavRouteMemoryPersistence;
class CGNavRouteMemoryVector;

class CGNavRouteMemoryConfig {
public:
    virtual unsigned getCapacity() const = 0;
    virtual unsigned getId() const = 0;
    virtual int getPersistency() const = 0;
    virtual int compare(CGNavRouteMemoryContainer a, CGNavRouteMemoryContainer b) const = 0;
    virtual int getSortOrder() const = 0;
    virtual int getStorageMode() const = 0;
    virtual CHBString generateTitle(const CGNavRouteMemoryContainer &container) const = 0;
    virtual void onConfig7();
    virtual CGNavRouteMemoryPersistence *createPersistence(CGNavRouteMemoryVector &routes,
                                                           CGNavPersistenceClient *client) const = 0;
};

class CGNavRouteMemoryVector {
public:
    CGNavRouteMemoryVector();
    ~CGNavRouteMemoryVector();
    CGNavRouteMemoryContainer &operator[](int index) __asm__("FUN_08152ed0");
    void clear() __asm__("FUN_081553e0");
    void append(const CGNavRouteMemoryContainer &container) __asm__("FUN_0815c824");
    void insert(int index, int n, const CGNavRouteMemoryContainer *containers) __asm__("FUN_0815c6c4");
    void remove(int first, int last) __asm__("FUN_0815b6b4");
    void reserve(int capacity) __asm__("FUN_08155298");
    void resize(int count, const CGNavRouteMemoryContainer &container) __asm__("FUN_08155368");
    CGNavRouteMemoryVector &operator=(const CGNavRouteMemoryVector &other) __asm__("FUN_08159a18");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGNavRouteMemoryContainer *m_data;
    CGNavRouteMemoryContainer m_default;
};

class CGNavSortedRouteMemoryVector {
public:
    CGNavSortedRouteMemoryVector(int order);
    ~CGNavSortedRouteMemoryVector();
    const CGNavRouteMemoryContainer &operator[](int index) const __asm__("FUN_0815ba50");
    bool insert(const CGNavRouteMemoryContainer &container) __asm__("FUN_0815c9cc");
    void remove(int first, int last) __asm__("FUN_0815b6b4");
    void reserve(int capacity) __asm__("FUN_08155298");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGNavRouteMemoryContainer *m_data;
    CGNavRouteMemoryContainer m_default;
    CGNavRouteMemoryComparator m_comparator;
};

class CGNavRouteData {
public:
    CGNavRouteData();
    ~CGNavRouteData();

    unsigned m_id;
    CNavRoute m_route;
    int m_icon;
    CHBString m_title;
    CGNavMetaDataMap m_metaData;
    int m_isVisible;
    int m_isTrail;
    CNavSegmentId m_segmentId;
    long long m_creationTime;
    long long m_lastChangeTime;
    long long m_lastAccessTime;
    int m_changeCount;
    int m_accessCount;
};

class CGNavRouteDataVector {
public:
    CGNavRouteDataVector();
    ~CGNavRouteDataVector();
    CGNavRouteDataVector &operator=(const CGNavRouteDataVector &other) __asm__("FUN_0817dc8c");
    const CGNavRouteData &operator[](int index) const __asm__("FUN_08152f70");
    void append(const CGNavRouteData &route) __asm__("FUN_081578ec");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CGNavRouteData *m_data;
    CGNavRouteData m_default;
};

class CGNavMorphableVector {
public:
    CGNavMorphableVector(const CGNavRouteMemoryConfig *config);
    ~CGNavMorphableVector();
    int size(int &size) __asm__("FUN_0815b540");
    int clear() __asm__("FUN_0815b724");
    int findFreeIdManual(unsigned &id) __asm__("FUN_0815b870");
    int findFreeIdSorted(unsigned &id) __asm__("FUN_0815be8c");
    int get(CGNavRouteMemoryContainer &container, unsigned index) __asm__("FUN_0815ba64");
    int remove(unsigned index) __asm__("FUN_0815bc80");
    int getRouteInfoVector(CGNavRouteInfoVector &infos) __asm__("FUN_0815c51c");
    int getAllRoutes(CGNavRouteMemoryVector &routes) __asm__("FUN_0815c840");
    int set(const CGNavRouteMemoryContainer &container, unsigned index) __asm__("FUN_0815ca48");
    int add(const CGNavRouteMemoryContainer &container, unsigned &index) __asm__("FUN_0815cc78");

private:
    const CGNavRouteMemoryConfig *m_config;
    CGNavRouteMemoryVector m_manual;
    CGNavSortedRouteMemoryVector m_sorted;
    CHBString m_name;
};

class CGNavRouteMemory {
public:
    CGNavRouteMemory(const CGNavRouteMemoryConfig *config);
    int addRoute(const CGNavRouteMemoryContainer &container, unsigned &index) __asm__("FUN_08159b98");
    int addRoute(unsigned id, const CNavRoute &route, int icon, int isVisible, int isTrail, const CHBString &title, int isGenerated) __asm__("FUN_0815a7a0");
    int addRoute(const CNavRoute &route, int icon, int isVisible, int isTrail, const CHBString &title, int generateTitle, unsigned &index) __asm__("FUN_0815a944");
    int getRoute(unsigned id, CGNavRouteMemoryContainer &container) __asm__("FUN_08159c4c");
    int setRoute(unsigned id, const CGNavRouteMemoryContainer &container) __asm__("FUN_08159d14");
    int getRouteInfo(CGNavRouteInfoVector &infos) __asm__("FUN_0815a020");
    int removeRoute(unsigned id) __asm__("FUN_08159ddc");
    int removeAllRoutes() __asm__("FUN_08159e74");
    int size(int &size) __asm__("FUN_08159ef8");
    int capacity(int &capacity) __asm__("FUN_08159f90");
    int getAllRoutes(CGNavRouteMemoryVector &routes) __asm__("FUN_0815a0d0");
    int getMetaDataKeys(unsigned id, CGNavRouteMemoryKeys &keys) __asm__("FUN_0815a204");
    int getRouteStatistics(unsigned id, long long &creationTime, long long &lastChangeTime, long long &lastAccessTime, int &changeCount, int &accessCount) __asm__("FUN_0815a37c");
    int setRouteVisible(unsigned id, int isVisible) __asm__("FUN_0815a52c");
    int setRouteTitle(unsigned id, const CHBString &title) __asm__("FUN_0815a660");
    int removeMetaData(unsigned id, unsigned key) __asm__("FUN_0815ac38");
    int getMetaData(unsigned id, unsigned key, CGNavMetaDataStream &value) __asm__("FUN_0815ad9c");
    int removeAllMetaData(unsigned id) __asm__("FUN_0815afcc");
    int setMetaData(unsigned id, unsigned key, const CGNavMetaDataStream &value) __asm__("FUN_0815b334");

private:
    const CGNavRouteMemoryConfig *m_config;
    CGNavMorphableVector m_routes;
    CHBString m_name;
};

#endif
