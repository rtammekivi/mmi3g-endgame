#ifndef CGROUTEDATA_H
#define CGROUTEDATA_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGRouteData_cpp[] __asm__("d_09a11834");

struct CGRouteSettings {
    CGRouteSettings();
    CGRouteSettings(const CGRouteSettings &other);
    ~CGRouteSettings();
    void clearSelection() __asm__("FUN_09341ab0");
    void setWidth(int width) __asm__("FUN_0934112c");
    int isVisible() const
    {
        if (!m_setting)
            hbAssertFailed(324, s_CGRouteData_cpp);
        return *m_setting;
    }

    int *m_setting;
};

extern const CGRouteSettings defaultRouteSettings __asm__("d_09d8aa30");

struct CGRouteCoordinate {
    CGRouteCoordinate() : m_x(0), m_y(0) {}

    int m_x;
    int m_y;
};

class CGRouteAccessor {
public:
    virtual ~CGRouteAccessor();
    virtual void v2();
    virtual int isEmpty() const;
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
    virtual unsigned count() const;
    virtual void point(unsigned index, CGRouteCoordinate &point) const;
};

struct CGRoutePlace {
    CGRoutePlace() : m_kind(-18)
    {
        m_route[0] = 0;
        m_route[1] = 0;
        m_route[2] = 0;
        m_route[3] = 0;
    }
    int operator==(const CGRoutePlace &other) const
    {
        return m_kind == other.m_kind && m_route[0] == other.m_route[0] && m_route[1] == other.m_route[1] &&
               m_route[2] == other.m_route[2] && m_route[3] == other.m_route[3];
    }

    int m_route[4];
    unsigned char m_kind;
};

struct CGRouteEntry {
    CGRouteEntry();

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
    ~CGRouteEntryList();
    CGRouteEntry &at(int index) __asm__("FUN_093426c8");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteEntry *m_data;
    CGRouteEntry m_default;
};

struct CGRoutePlaceList {
    ~CGRoutePlaceList();
    CGRoutePlace &at(int index) __asm__("FUN_09342e08");
    void remove(int first, int last) __asm__("FUN_0933fee4");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRoutePlace *m_data;
    CGRoutePlace m_default;
};

struct CGRouteWidthList {
    ~CGRouteWidthList();
    const int &at(int index) const __asm__("FUN_08073230");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct CGRouteSegmentEntry {
    CGRouteSegmentEntry();
    int isShown() const { return m_kind == 0 || m_kind == 2; }

    int m_first;
    int m_last;
    int m_kind;
};

struct CGRouteSegmentEntries {
    ~CGRouteSegmentEntries();
    CGRouteSegmentEntries &operator=(const CGRouteSegmentEntries &other) __asm__("FUN_09344328");
    CGRouteSegmentEntry &at(int index) __asm__("FUN_09308118");
    void insert(int index, int n, const CGRouteSegmentEntry *segments) __asm__("FUN_08d38464");
    void append(const CGRouteSegmentEntry &segment) { insert(m_count, 1, &segment); }
    void resize(int n, const CGRouteSegmentEntry &fill) __asm__("FUN_08d383e4");
    void squeeze() __asm__("FUN_09344204");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteSegmentEntry *m_data;
    CGRouteSegmentEntry m_default;
};

struct CGRouteMarkerArea {
    CGRouteMarkerArea() : m_first(0), m_last(0), m_step(1), m_kind(0), m_flags(0) {}

    int m_first;
    int m_last;
    int m_step;
    short m_kind;
    int m_flags;
};

struct CGRouteMarkerEntry {
    CGRouteMarkerEntry();

    CGRouteSettings m_settings;
    CGRouteMarkerArea m_area;
};

struct CGRouteMarkerEntries {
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

    int m_values[3];
};

struct CGRouteTrafficEntry {
    int m_id;
    CGRouteSettings m_settings;
    CGRouteTrafficRange m_range;
};

struct CGRouteTrafficEntries {
    ~CGRouteTrafficEntries();
    CGRouteTrafficEntry &at(int index) __asm__("FUN_09342fa4");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteTrafficEntry *m_data;
    int m_default[8];
};

struct CGRouteTrafficRanges {
    void resize(int n, const CGRouteTrafficRange &fill) __asm__("FUN_093466fc");
    void insert(int index, int n, const CGRouteTrafficRange *ranges) __asm__("FUN_0934677c");
    void append(const CGRouteTrafficRange &range) { insert(m_count, 1, &range); }

    int m_count;
};

struct CGRoutePointers {
    ~CGRoutePointers();

    int m_values[4];
};

struct CGRouteAreas {
    ~CGRouteAreas();

    int m_values[5];
};

struct CGRouteStyles {
    ~CGRouteStyles();

    int m_values[5];
};

class CGRouteProvider {
public:
    void redraw() __asm__("FUN_0933f988");
};

class CGRouteJobs {
public:
    void cancel(CGRouteAccessor *accessor) __asm__("FUN_08c83e8c");
    void detach(int priority) __asm__("FUN_08c8645c");
    void start(int priority, int id, unsigned long long segment) __asm__("FUN_08c83da0");
};

class CGRouteMap {
public:
    char m_0[732];
    CGRouteProvider *m_provider;
};

class CGRouteTileLayer {
public:
    int isEmpty() const { return m_id == ~0ull; }

private:
    int m_0[33];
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
    void processEvent(const CGRouteEvent *event) __asm__("FUN_09346400");
    void updateRoutes() __asm__("FUN_09345120");
    void updateMarkers() __asm__("FUN_09344c60");
    void updateLayers() __asm__("FUN_093438d8");
    void updatePlaces() __asm__("FUN_09343808");
    void changeState(int event) __asm__("FUN_09345f30");
    void cancelJobs() __asm__("FUN_09342c68");
    void resetDrawn() __asm__("FUN_09342cec");
    void clearSelections() __asm__("FUN_09342d50");
    void removeUnknownPlaces() __asm__("FUN_093448d8");
    CGRouteEntry *findEntry(const CGRoutePlace &place, CGRouteEntryList &entries) const __asm__("FUN_09342700");

private:
    unsigned m_state;
    int m_8[2];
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
    CGRoutePointers m_containers;
    CGRoutePointers m_layers;
    int m_first;
    int m_last;
    CGRoutePlaceList m_places;
    CGRouteMarkerEntries m_markers;
    CGRouteSegmentEntries m_segments;
    CGRouteTrafficEntries m_traffic;
    int m_440[2];
    int m_position;
    int m_isVisible;
};

#endif
