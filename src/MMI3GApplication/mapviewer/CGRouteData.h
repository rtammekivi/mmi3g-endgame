#ifndef CGROUTEDATA_H
#define CGROUTEDATA_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGRouteData_cpp[] __asm__("d_09a11834");

struct CGRouteSettingPart {
    int m_isVisible;
    int m_color;
    int m_style;
    int m_isZoomable;
    int m_first;
    int m_last;
    int m_isSelected;
};

extern const CGRouteSettingPart emptyRoutePart __asm__("d_09d8aa3c");

struct CGRouteSettingParts {
    const CGRouteSettingPart &at(int index) const __asm__("FUN_09338a84");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteSettingPart *m_data;
    CGRouteSettingPart m_default;
};

struct CGRouteSettingState {
    int m_isVisible;
    int m_color;
    int m_style;
    int m_isZoomable;
    int m_updates;
    int m_phase;
    CGRouteSettingParts m_parts;
    int m_references;
    int m_68[2];
    int m_isUsed;
};

struct CGRouteSettings {
    CGRouteSettings();
    CGRouteSettings(const CGRouteSettings &other);
    ~CGRouteSettings();
    void operator=(const CGRouteSettings &other) __asm__("FUN_09341ba0");
    CGRouteSettings &assign(const CGRouteSettings &other) __asm__("FUN_09341404");
    void clearStyles() __asm__("FUN_09341774");
    int isUsed() const { return m_setting->m_isUsed; }
    void clearSelection() __asm__("FUN_09341ab0");
    void setWidth(int width) __asm__("FUN_0934112c");
    int isVisible() const
    {
        if (!m_setting)
            hbAssertFailed(324, s_CGRouteData_cpp);
        return m_setting->m_isVisible;
    }
    int color() const
    {
        if (!m_setting)
            hbAssertFailed(333, s_CGRouteData_cpp);
        return m_setting->m_color;
    }
    int style() const
    {
        if (!m_setting)
            hbAssertFailed(342, s_CGRouteData_cpp);
        return m_setting->m_style;
    }
    int isZoomable() const
    {
        if (!m_setting)
            hbAssertFailed(351, s_CGRouteData_cpp);
        return m_setting->m_isZoomable;
    }
    int updates() const
    {
        if (!m_setting)
            hbAssertFailed(360, s_CGRouteData_cpp);
        return m_setting->m_updates;
    }
    int phase() const
    {
        if (!m_setting)
            hbAssertFailed(369, s_CGRouteData_cpp);
        return m_setting->m_phase;
    }
    int partCount() const
    {
        if (!m_setting)
            hbAssertFailed(378, s_CGRouteData_cpp);
        return m_setting->m_parts.count();
    }
    const CGRouteSettingPart &part(int index) const
    {
        if (!m_setting)
            hbAssertFailed(288, s_CGRouteData_cpp);
        if (index >= 0 && partCount() > index)
            return m_setting->m_parts.at(index);
        return emptyRoutePart;
    }

    CGRouteSettingState *m_setting;
};

extern const CGRouteSettings defaultRouteSettings __asm__("d_09d8aa30");

struct CGRoutePoint {
    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }

    int m_x;
    int m_y;
};

struct CGRouteArea {
    CGRoutePoint m_min;
    CGRoutePoint m_max;
};

struct CGRouteMapPoint {
    CGRouteMapPoint() : m_x(0), m_y(0) {}
    CGRouteMapPoint(int x, int y) : m_x(x), m_y(y) {}
    CGRouteMapPoint(const CGRouteMapPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGRouteMapPoint &operator=(const CGRouteMapPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct CGRouteExtent {
    CGRouteExtent(int width, int height) : m_width(width), m_height(height) {}
    CGRouteExtent(const CGRouteExtent &other) : m_width(other.m_width), m_height(other.m_height) {}

    int m_width;
    int m_height;
};

struct CGRouteRect {
    CGRouteRect();
    CGRouteRect(const CGRouteMapPoint &origin, const CGRouteExtent &size);

    CGRouteMapPoint m_origin;
    CGRouteExtent m_size;
};

extern const int maxRouteCoordinate __asm__("d_098336f0");

class CGRouteBox {
public:
    CGRouteBox();
    virtual ~CGRouteBox();
    void add(const CGRouteMapPoint &point) __asm__("FUN_09267e54");
    int isValid() const
    {
        return maxRouteCoordinate > m_minX && maxRouteCoordinate > m_minY && -maxRouteCoordinate < m_maxX &&
               -maxRouteCoordinate < m_maxY;
    }
    CGRouteRect rect() const
    {
        if (isValid())
            return CGRouteRect(CGRouteMapPoint(m_minX, m_minY), CGRouteExtent(m_maxX - m_minX, m_maxY - m_minY));
        return CGRouteRect();
    }
    int minX() const { return m_minX; }
    int minY() const { return m_minY; }
    int maxX() const { return m_maxX; }
    int maxY() const { return m_maxY; }

    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
};

struct CGRouteCoordinate : public CGRoutePoint {
    CGRouteCoordinate()
    {
        m_x = 0;
        m_y = 0;
    }
};

class CGRouteAccessor {
public:
    virtual ~CGRouteAccessor();
    virtual void v2();
    virtual int isEmpty() const;
    virtual int kind() const;
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int updates() const;
    virtual void v15();
    virtual unsigned count() const;
    virtual void point(unsigned index, CGRoutePoint &point) const;
    virtual void area(unsigned first, unsigned last, CGRouteArea &area) const;
    virtual void start(int &index, CGRoutePoint &point) const;
    virtual void entry(CGRoutePoint &point) const;
    virtual void exit(CGRoutePoint &point) const;
    virtual void destination(int &index, int &count, CGRoutePoint &point, unsigned char &kind,
                             unsigned char &subKind) const;
    virtual void v23();
    virtual int project(int distance, int &index, CGRoutePoint &point) const;
};

struct CGRoutePlace {
    CGRoutePlace() : m_kind(-18)
    {
        m_route[0] = 0;
        m_route[1] = 0;
        m_route[2] = 0;
        m_route[3] = 0;
    }
    CGRoutePlace(const CGRoutePlace &other) : m_kind(other.m_kind)
    {
        m_route[0] = other.m_route[0];
        m_route[1] = other.m_route[1];
        m_route[2] = other.m_route[2];
        m_route[3] = other.m_route[3];
    }
    CGRoutePlace &operator=(const CGRoutePlace &other)
    {
        m_route[0] = other.m_route[0];
        m_route[1] = other.m_route[1];
        m_route[2] = other.m_route[2];
        m_route[3] = other.m_route[3];
        m_kind = other.m_kind;
        return *this;
    }
    int operator==(const CGRoutePlace &other) const
    {
        return m_kind == other.m_kind && m_route[0] == other.m_route[0] && m_route[1] == other.m_route[1] &&
               m_route[2] == other.m_route[2] && m_route[3] == other.m_route[3];
    }

    int m_route[4];
    unsigned char m_kind;
};

struct CGRouteCursor {
    CGRoutePlace m_place;
    int m_index;
    double m_x;
    double m_y;
};

struct CGRouteCar {
    int m_0[9];
    unsigned m_index;
    int m_40;
    CGRoutePoint m_position;
};

struct CGRouteEntry {
    CGRouteEntry();
    int isReady() const { return m_accessor && !m_accessor->isEmpty(); }
    int hasPoints() const { return m_accessor && m_accessor->count(); }
    int isCurrent() const { return m_length == 1 || m_length == 4; }

    int m_id;
    unsigned long long m_segment;
    int m_length;
    CGRoutePlace m_place;
    int m_state;
    int m_area[4];
    CGRouteAccessor *m_accessor;
    CGRouteSettings m_settings;
    int m_isDrawn;
};

struct CGRouteEntryList {
    CGRouteEntryList();
    CGRouteEntryList(int capacity);
    ~CGRouteEntryList();
    CGRouteEntry &at(int index) __asm__("FUN_093426c8");
    void insert(int index, int n, const CGRouteEntry *entries) __asm__("FUN_093453a0");
    void append(const CGRouteEntry &entry) { insert(m_count, 1, &entry); }
    void operator=(const CGRouteEntryList &other) __asm__("FUN_09342f4c");
    void squeeze() __asm__("FUN_09344460");
    void resize(int n, const CGRouteEntry &fill) __asm__("FUN_09344600");
    void clear() { resize(0, CGRouteEntry()); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteEntry *m_data;
    CGRouteEntry m_default;
};

struct CGRoutePlaceList {
    CGRoutePlaceList(int capacity);
    ~CGRoutePlaceList();
    CGRoutePlace &at(int index) __asm__("FUN_09342e08");
    void remove(int first, int last) __asm__("FUN_0933fee4");
    void remove(const CGRoutePlace &place) __asm__("FUN_0933ff60");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRoutePlace *m_data;
    CGRoutePlace m_default;
};

struct CGRouteWidthList {
    CGRouteWidthList(int capacity);
    ~CGRouteWidthList();
    int &at(int index) __asm__("FUN_08073230");
    void reserve(int n) __asm__("FUN_0806de0c");
    void insert(int index, int n, const int *widths) __asm__("FUN_0806dee8");
    void append(int width) { insert(m_count, 1, &width); }
    const int &at(int index) const __asm__("FUN_08073230");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct CGRouteSegmentEntry {
    CGRouteSegmentEntry();
    CGRouteSegmentEntry(int x, int y, int kind);
    int isShown() const { return m_kind == 0 || m_kind == 2; }

    int m_x;
    int m_y;
    int m_kind;
};

struct CGRouteSegmentEntries {
    CGRouteSegmentEntries();
    ~CGRouteSegmentEntries();
    CGRouteSegmentEntries &operator=(const CGRouteSegmentEntries &other) __asm__("FUN_09344328");
    CGRouteSegmentEntry &at(int index) __asm__("FUN_09308118");
    void insert(int index, int n, const CGRouteSegmentEntry *segments) __asm__("FUN_08d38464");
    void append(const CGRouteSegmentEntry &segment) { insert(m_count, 1, &segment); }
    void resize(int n, const CGRouteSegmentEntry &fill) __asm__("FUN_08d383e4");
    void reserve(int n) __asm__("FUN_08d38344");
    void squeeze() __asm__("FUN_09344204");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteSegmentEntry *m_data;
    CGRouteSegmentEntry m_default;
};

struct CGRouteMarkerArea {
    CGRouteMarkerArea() : m_first(0), m_last(0), m_step(1), m_kind(0), m_flags(0) {}
    CGRouteMarkerArea(const CGRouteMarkerArea &other) { *this = other; }
    CGRouteMarkerArea &operator=(const CGRouteMarkerArea &other) __asm__("FUN_08d309fc");

    int m_first;
    int m_last;
    int m_step;
    unsigned short m_kind;
    int m_flags;
};

struct CGRouteMarkerEntry {
    CGRouteMarkerEntry();
    CGRouteMarkerEntry(CGRouteSettings settings, CGRouteMarkerArea area);
    ~CGRouteMarkerEntry() {}

    CGRouteSettings m_settings;
    CGRouteMarkerArea m_area;
};

struct CGRouteMarkerEntries {
    CGRouteMarkerEntries();
    CGRouteMarkerEntry &entryAt(int index) __asm__("FUN_09343868");
    void reserve(int n) __asm__("FUN_09344af8");
    void resize(int n, const CGRouteMarkerEntry &fill) __asm__("FUN_09344bc8");
    void insert(int index, int n, const CGRouteMarkerEntry *entries) __asm__("FUN_09344f94");
    void append(const CGRouteMarkerEntry &entry) { insert(m_count, 1, &entry); }
    ~CGRouteMarkerEntries();
    CGRouteMarkerEntry &at(int index) __asm__("FUN_09342f14");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteMarkerEntry *m_data;
    CGRouteMarkerEntry m_default;
};

struct CGRouteMarkerAreas {
    CGRouteMarkerAreas(int capacity);
    ~CGRouteMarkerAreas();
    void operator=(const CGRouteMarkerAreas &other) __asm__("FUN_08d29980");
    int operator==(const CGRouteMarkerAreas &other) const __asm__("FUN_08d29b98");
    void insert(int index, int n, const CGRouteMarkerArea *areas) __asm__("FUN_081246ac");
    void append(const CGRouteMarkerArea &area) { insert(m_count, 1, &area); }

    int m_count;
    int m_capacity;
    CGRouteMarkerArea *m_data;
    CGRouteMarkerArea m_default;
};

struct CGRouteTrafficRange {
    CGRouteTrafficRange();
    void operator=(const CGRouteTrafficRange &other) __asm__("FUN_08d313ea");
    void set(const CGRoutePoint &point, int kind)
    {
        m_kind = kind;
        m_x = point.m_x;
        m_y = point.m_y;
    }

    int m_x;
    int m_y;
    int m_kind;
};

struct CGRouteTrafficEntry {
    CGRouteTrafficEntry();
    CGRouteTrafficEntry(CGRouteEntry *entry);

    CGRouteEntry *m_entry;
    CGRouteSettings m_settings;
    CGRouteTrafficRange m_range;
};

struct CGRouteTrafficEntries {
    CGRouteTrafficEntries();
    ~CGRouteTrafficEntries();
    CGRouteTrafficEntry &at(int index) __asm__("FUN_09342fa4");
    CGRouteTrafficEntry &entryAt(int index) __asm__("FUN_093438a0");
    void reserve(int n) __asm__("FUN_0934476c");
    void resize(int n, const CGRouteTrafficEntry &fill) __asm__("FUN_0934483c");
    void insert(int index, int n, const CGRouteTrafficEntry *entries) __asm__("FUN_09345668");
    void append(const CGRouteTrafficEntry &entry) { insert(m_count, 1, &entry); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteTrafficEntry *m_data;
    int m_default[5];
};

struct CGRouteTrafficRanges {
    void resize(int n, const CGRouteTrafficRange &fill) __asm__("FUN_093466fc");
    void insert(int index, int n, const CGRouteTrafficRange *ranges) __asm__("FUN_0934677c");
    void append(const CGRouteTrafficRange &range) { insert(m_count, 1, &range); }

    int m_count;
};

struct CGRoutePointers {
    CGRoutePointers()
    {
        init();
        m_default = 0;
    }
    void init() __asm__("FUN_0805f2ec");
    ~CGRoutePointers();
    CGRouteEntry *&at(int index) __asm__("FUN_0805f3e4");
    void reserve(int n) __asm__("FUN_08077440");
    void resize(int n, CGRouteEntry *const &fill) __asm__("FUN_080774b0");
    void insert(int index, int n, CGRouteEntry *const *entries) __asm__("FUN_0805f480");
    void append(CGRouteEntry *const &entry) { insert(m_count, 1, &entry); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteEntry **m_data;
    CGRouteEntry *m_default;
};

struct CGRouteClient {
    int m_id;
    void *m_client;
};

struct CGRouteAreas {
    CGRouteAreas(const CGRouteAreas &other);
    ~CGRouteAreas();
    CGRouteClient &at(int index) __asm__("FUN_0933fb10");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteClient *m_data;
    CGRouteClient m_default;
};

struct CGRouteStyles {
    CGRouteStyles();
    ~CGRouteStyles();

    int m_values[5];
};

class CGRouteProvider {
public:
    void redraw() __asm__("FUN_0933f988");
};

class CGRouteContainer {
public:
    virtual ~CGRouteContainer();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual CGRouteAccessor *accessor();
};

struct CGRouteReceived {
    CGRouteContainer *take()
    {
        CGRouteContainer *container = m_container;
        m_container = 0;
        m_isEmpty = 1;
        return container;
    }

    int m_0[11];
    CGRouteContainer *m_container;
    int m_isEmpty;
};

class CGMapLayer;

struct CGRouteLayers {
    CGMapLayer *&at(int index) __asm__("FUN_0807193c");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGMapLayer **m_data;
    CGMapLayer *m_default;
};

class CGRouteJobs {
public:
    void cancel(CGRouteAccessor *accessor) __asm__("FUN_08c83e8c");
    void cancel(CGRouteContainer *container) __asm__("FUN_08c83e8c");
    void request(unsigned event, int priority) __asm__("FUN_08c861c4");
    void detach(int priority) __asm__("FUN_08c8645c");
    void start(int priority, int id, unsigned long long segment) __asm__("FUN_08c83da0");

    int m_0[1055];
    CGRouteReceived m_received;
    int m_4280[4];
    CGRouteLayers m_layers;
};

class CGRouteListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void routesReady();
    virtual void routeAdded(int length, const CGRoutePlace &place, int state);
};

class CGRouteMap {
public:
    char m_0[732];
    CGRouteProvider *m_provider;
    char m_736[39040];
    CGRouteCar m_car;
};

class CGRouteTileLayer {
public:
    int isEmpty() const { return m_id == ~0ull; }
    int layerId() const { return m_layerId; }
    const int *area() const { return m_area; }
    unsigned minScale() const { return m_minScale; }
    unsigned maxScale() const { return m_maxScale; }
    int length() const { return m_length; }
    unsigned long long id() const { return m_id; }

    int m_0;
    int m_layerId;
    int m_8;
    int m_area[4];
    unsigned m_minScale;
    unsigned m_maxScale;
    int m_36[17];
    int m_length;
    CGRoutePlace m_place;
    int m_state;
    unsigned long long m_id;
};

class CGMapLayer {
public:
    virtual ~CGMapLayer();
    virtual void v2();
    virtual void v3();
    virtual CGRouteTileLayer *routeTileLayer();

    unsigned m_id;
};

struct CGRouteEvent {
    int m_type;
    unsigned m_event;
};

class CGRouteId;

const char *routeName(const CGRouteId &id, char *buffer) __asm__("FUN_08ca8c50");

class CGRouteData {
public:
    CGRouteData(CGRouteListener *listener, CGRouteMap *map, int priority, const CGRouteAreas &areas);
    virtual ~CGRouteData();
    CGRouteCoordinate findPoint(const CGRouteId &route, unsigned index) const __asm__("FUN_09342a08");
    CGRouteSettings findSetting(const CGRouteId &route, int state) const __asm__("FUN_09342b70");
    void assignWidths() __asm__("FUN_09342e40");
    void copySegments(CGRouteSegmentEntries &segments, bool all) __asm__("FUN_09344ec8");
    bool copyMarkers(CGRouteMarkerAreas &areas) __asm__("FUN_09346514");
    void copyTraffic(CGRouteTrafficRanges &ranges) __asm__("FUN_093468b8");
    CGRouteEntry *findEntry(const CGRouteId &route) const __asm__("FUN_0934278c");
    void logStateAndEvent(unsigned event) const __asm__("FUN_09341ea8");
    void redraw() __asm__("FUN_093420d0");
    void requestNext() __asm__("FUN_093461e4");
    CGRouteTileLayer *toRouteTileLayer(CGMapLayer *layer) const __asm__("FUN_09341fb8");
    void routesReady() __asm__("FUN_09341f34");
    void routeRemoved(CGRoutePlace place, int state) __asm__("FUN_0934205c");
    void routeAdded(int length, CGRoutePlace place, int state) __asm__("FUN_09341fa0");
    CGRouteMapPoint destination(CGRouteAccessor *accessor) const __asm__("FUN_09341e64");
    CGRouteSettings settingsOf(const CGRoutePlace &place) __asm__("FUN_09345570");
    int projectPosition(CGRouteCursor &cursor, double distance) __asm__("FUN_09342864");
    void boundingBoxFromCar(CGRouteBox &box, const CGRouteCar &car, unsigned last, CGRouteAccessor *accessor) const
        __asm__("FUN_09342104");
    CGRouteRect overviewBox(bool isFromCar) __asm__("FUN_09343a8c");
    void collectTargetFlags() __asm__("FUN_09345120");
    void resetSettings() __asm__("FUN_0934493c");
    void processEvent(const CGRouteEvent *event) __asm__("FUN_09346400");
    void collectTrailMarkers() __asm__("FUN_09344c60");
    void collectBlockageMarkers() __asm__("FUN_093438d8");
    void logRouteData() __asm__("FUN_09343808");
    void reportRouteData() __asm__("FUN_09342fdc");
    void updateRouteData() __asm__("FUN_093459c0");
    void updateLayers() __asm__("FUN_09345ecc");
    void requestLayers() __asm__("FUN_09345ee0");
    void requestFirst() __asm__("FUN_093463e4");
    void release(CGRouteContainer *container) { m_jobs->cancel(container); }
    void dropReceived() __asm__("FUN_09341f4c");
    void dropRoutes() __asm__("FUN_09342d2c");
    void receiveContainer() __asm__("FUN_09346290");
    void changeState(int event) __asm__("FUN_09345f30");
    void cancelJobs() __asm__("FUN_09342c68");
    void resetDrawn() __asm__("FUN_09342cec");
    void clearSelections() __asm__("FUN_09342d50");
    void removeUnknownPlaces() __asm__("FUN_093448d8");
    CGRouteEntry *findEntry(const CGRoutePlace &place, CGRouteEntryList &entries) const __asm__("FUN_09342700");

private:
    int m_state;
    int m_8;
    CGRouteListener *m_listener;
    CGRouteMap *m_map;
    CGRouteJobs *m_jobs;
    int m_priority;
    CGRouteAreas m_areas;
    CGRouteWidthList m_widths;
    CGRouteStyles m_styles;
    CGRouteEntryList m_entries;
    CGRouteEntryList m_guides;
    int m_next;
    CGRoutePointers m_routes;
    CGRoutePointers m_targets;
    CGRoutePointers m_trails;
    CGRouteEntry *m_active;
    CGRouteEntry *m_current;
    CGRoutePlaceList m_places;
    CGRouteMarkerEntries m_markers;
    CGRouteSegmentEntries m_segments;
    CGRouteTrafficEntries m_traffic;
    CGRoutePlace m_position;
    int m_isPositioned;
    int m_isVisible;
    int m_line;
    int m_linePoint;
};

#endif
