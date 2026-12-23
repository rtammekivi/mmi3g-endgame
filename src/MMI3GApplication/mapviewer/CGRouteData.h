#ifndef CGROUTEDATA_H
#define CGROUTEDATA_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGRouteData_cpp[] __asm__("d_09a11834");

struct CGRouteSettings {
    CGRouteSettings();
    ~CGRouteSettings();
    void clearSelection() __asm__("FUN_09341ab0");

    int *m_setting;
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
    int m_job;
    CGRouteSettings m_settings;
    int m_isDrawn;
};

struct CGRouteEntryList {
    CGRouteEntry &at(int index) __asm__("FUN_093426c8");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRouteEntry *m_data;
    CGRouteEntry m_default;
};

struct CGRoutePlaceList {
    CGRoutePlace &at(int index) __asm__("FUN_09342e08");
    void remove(int first, int last) __asm__("FUN_0933fee4");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGRoutePlace *m_data;
    CGRoutePlace m_default;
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

class CGRouteProvider {
public:
    void redraw() __asm__("FUN_0933f988");
};

class CGRouteJobs {
public:
    void cancel(int job) __asm__("FUN_08c83e8c");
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

class CGRouteData {
public:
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
    int m_0;
    unsigned m_state;
    int m_8[2];
    CGRouteMap *m_map;
    CGRouteJobs *m_jobs;
    int m_priority;
    int m_28[14];
    CGRouteEntryList m_entries;
    CGRouteEntryList m_guides;
    int m_next;
    int m_248[14];
    CGRoutePlaceList m_places;
    int m_336[29];
    int m_isVisible;
};

#endif
