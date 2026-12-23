#ifndef CGMAPNAMECOLLECTION_H
#define CGMAPNAMECOLLECTION_H

#pragma interface
#include "CGMapNameIcon.h"
#include "CGMapNameManagerLists.h"
#include "CGMapNamingTileCollection.h"
#include "CHBList.h"
#include "CHBString.h"
#include "CHBTrace.h"

class CGMapNameElementStyle;
class CGMapStyleHandler;
class CGMapStyles;
class CGMapStyleTopTarget;
class CNavLocation;

struct SGMapTargetReference {
    SGMapTargetReference() : m_x(0), m_y(0), m_type(1), m_number(0), m_id(0) {}
    SGMapTargetReference(const SGMapTargetReference &other) { *this = other; }
    SGMapTargetReference &operator=(const SGMapTargetReference &other) __asm__("FUN_08d309fc");
    int operator==(const SGMapTargetReference &other) const __asm__("FUN_08d31294");
    const int &x() const { return m_x; }
    const int &y() const { return m_y; }
    const int &type() const { return m_type; }
    unsigned short number() const { return m_number; }
    const int &id() const { return m_id; }

    int m_x;
    int m_y;
    int m_type;
    unsigned short m_number;
    int m_id;
};

struct SGMapNameSpot {
    int x() const { return m_x; }
    int y() const { return m_y; }
    const int &id() const { return m_id; }
    int operator==(const SGMapNameSpot &other) const { return m_x == other.m_x && m_y == other.m_y && m_id == other.m_id; }
    SGMapNameSpot() : m_x(0), m_y(0), m_id(0), m_priority(0) {}
    SGMapNameSpot &operator=(const SGMapNameSpot &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_id = other.m_id;
        m_priority = other.m_priority;
        return *this;
    }

    int m_x;
    int m_y;
    int m_id;
    int m_priority;
};

struct SGMapNameMarker {
    SGMapNameMarker() : m_isPlaced(0) {}
    ~SGMapNameMarker() {}
    SGMapNameMarker &operator=(const SGMapNameMarker &other)
    {
        m_spot = other.m_spot;
        m_isPlaced = other.m_isPlaced;
        return *this;
    }

    SGMapNameSpot m_spot;
    int m_isPlaced;
};

struct SGMapNamePlace {
    const int &x() const { return m_x; }
    int y() const { return m_y; }
    int operator==(const SGMapNamePlace &other) const
    {
        return m_x == other.m_x && m_y == other.m_y && m_id == other.m_id && m_isHidden == other.m_isHidden && m_iconId == other.m_iconId;
    }
    SGMapNamePlace() : m_x(0), m_y(0), m_id(0), m_iconId(0), m_isPlaced(0), m_isHidden(0) {}

    int m_x;
    int m_y;
    unsigned short m_id;
    unsigned short m_iconId;
    int m_isPlaced;
    int m_isHidden;
};

int operator==(const CHBList<int> &left, const CHBList<int> &right) __asm__("FUN_08474554");

struct SGMapTmcSign {
    int x() const { return m_position.x(); }
    int y() const { return m_position.y(); }
    unsigned short eventCode() const { return m_eventCode; }
    const int &isOnRoute() const { return m_isOnRoute; }
    const int &messageId() const { return m_messageId; }
    int operator==(const SGMapTmcSign &other) const
    {
        return m_position == other.m_position && m_text == other.m_text && m_isOnRoute == other.m_isOnRoute && m_messageId == other.m_messageId;
    }

    SGMapNamePoint m_position;
    unsigned short m_eventCode;
    CHBList<int> m_text;
    int m_isOnRoute;
    int m_messageId;
};

struct SGMapTargetPoi {
    enum Kind { ByObjectId, ByElement };

    SGMapTargetPoi() : m_type(0), m_number(0), m_kind(ByElement), m_isPlaced(0)
    {
        m_high = 0;
        m_low = 0;
    }
    ~SGMapTargetPoi() {}
    int operator==(const SGMapTargetPoi &other) const __asm__("FUN_08d310bc");

    int m_high;
    int m_low;
    int m_type;
    unsigned short m_number;
    SGMapNamePoint m_position;
    int m_kind;
    int m_isPlaced;
};

class CGMapPlacedItem {
public:
    CGMapPlacedItem();
    virtual ~CGMapPlacedItem();

    int m_type;
    int m_isPlaced;
};

class CGMapPlacedTarget : public CGMapPlacedItem {
public:
    CGMapPlacedTarget();
    CGMapPlacedTarget(const SGMapTargetReference &target);
    CGMapPlacedTarget(const CGMapPlacedTarget &other) : CGMapPlacedItem(other), m_style(other.m_style), m_target(other.m_target) {}
    virtual ~CGMapPlacedTarget();

    CGMapStyleTopTarget *m_style;
    SGMapTargetReference m_target;
};

class CGMapPlacedTmcSign : public CGMapPlacedItem {
public:
    CGMapPlacedTmcSign();
    virtual ~CGMapPlacedTmcSign();
    unsigned short code() const { return m_sign.m_eventCode; }
    const int &messageId() const { return m_sign.m_messageId; }
    int x() const { return m_sign.m_position.x(); }
    int y() const { return m_sign.m_position.y(); }

    CGMapStylePOI *m_style;
    SGMapTmcSign m_sign;
};

struct SGMapNameCandidate {
    SGMapNameCandidate() : m_index(0), m_tile(0), m_left(0), m_top(0), m_right(0), m_bottom(0), m_next(0), m_size(0) {}

    unsigned m_index;
    unsigned long long m_tile;
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
    SGMapNameCandidate *m_next;
    int m_size;
};

class CGMapNameCollection;

class CGMapNameCollectionListener {
public:
    virtual ~CGMapNameCollectionListener();
    virtual void marksCleared(int type, CGMapNameCollection *collection);
};

#ifndef CGMAPNAMECOLLECTION_LISTS
template <> void CHBList<CGMapPlacedTarget>::remove(int first, int last);
template <> void CHBList<CGMapPlacedTarget>::insert(int index, int n, const CGMapPlacedTarget *values);
template <> void CHBList<CGMapPlacedTmcSign>::remove(int first, int last);
template <> void CHBList<CGMapPlacedTmcSign>::insert(int index, int n, const CGMapPlacedTmcSign *values);
template <> void CHBList<SGMapNameMarker>::remove(int first, int last);
template <> void CHBList<SGMapNameMarker>::insert(int index, int n, const SGMapNameMarker *values);
template <> CHBList<SGMapTargetReference>::CHBList(int capacity);
template <> void CHBList<SGMapTargetReference>::insert(int index, int n, const SGMapTargetReference *values);
template <> CHBList<SGMapTargetReference>::~CHBList();
template <> const SGMapTargetReference &CHBList<SGMapTargetReference>::operator[](int index) const;
template <> CGMapPlacedTarget &CHBList<CGMapPlacedTarget>::operator[](int index);
template <> CHBList<CGMapPlacedTarget> &CHBList<CGMapPlacedTarget>::operator=(const CHBList<CGMapPlacedTarget> &other);
template <> CGMapPlacedTmcSign &CHBList<CGMapPlacedTmcSign>::operator[](int index);
template <> const SGMapTmcSign &CHBList<SGMapTmcSign>::operator[](int index) const;
template <> SGMapNameMarker &CHBList<SGMapNameMarker>::operator[](int index);
template <> const SGMapNameSpot &CHBList<SGMapNameSpot>::operator[](int index) const;
template <> SGMapNamePlace &CHBList<SGMapNamePlace>::operator[](int index);
template <> const SGMapNamePlace &CHBList<SGMapNamePlace>::operator[](int index) const;
template <> CHBList<SGMapNamePlace> &CHBList<SGMapNamePlace>::operator=(const CHBList<SGMapNamePlace> &other);
template <> SGMapTargetPoi &CHBList<SGMapTargetPoi>::operator[](int index);
template <> CGMapNameCollectionListener *&CHBList<CGMapNameCollectionListener *>::operator[](int index);
template <> CHBList<CGMapPlacedTmcSign>::CHBList(int capacity);
template <> CHBList<CGMapPlacedTmcSign>::~CHBList();
template <> CHBList<SGMapNameMarker>::CHBList(int capacity);
template <> CHBList<SGMapNameMarker>::~CHBList();
template <> CHBList<CGMapPlacedTarget>::CHBList(int capacity);
template <> CHBList<CGMapPlacedTarget>::~CHBList();
template <> CHBList<SGMapTargetPoi>::CHBList(int capacity);
template <> CHBList<SGMapTargetPoi>::~CHBList();
template <> CHBList<CGMapNameCollectionListener *>::CHBList(int capacity);
template <> CHBList<CGMapNameCollectionListener *>::~CHBList();
template <> CHBList<SGMapNamePlace>::CHBList(int capacity);
template <> CHBList<SGMapNamePlace>::~CHBList();
int operator==(const CHBList<SGMapNamePlace> &left, const CHBList<SGMapNamePlace> &right) __asm__("FUN_09283a3c");

#endif

class CGMapTargetListener {
public:
    virtual void listener0();
    virtual void listener1();
    virtual void listener2();
    virtual void listener3();
    virtual void listener4();
    virtual void listener5();
    virtual void listener6();
    virtual void listener7();
    virtual void targetsChanged(const CHBList<SGMapTargetReference> &targets);
};

class CGMapNameCollectionListeners : public CHBList<CGMapNameCollectionListener *> {
public:
    CGMapNameCollectionListeners(int capacity) : CHBList<CGMapNameCollectionListener *>(capacity) { m_default = 0; }
};

class CGMapVisibleArea : public CGMapNameRect {
public:
    CGMapVisibleArea();
    ~CGMapVisibleArea();
};

class CGMapNameTextSource : public SGMapFoundName {
public:
    CGMapNameTextSource();
    ~CGMapNameTextSource();

    CGMapNameElementStyle *m_style;
    CGMapNameText *m_text;
    SGMapNameCandidate *m_candidates;
};

class CGMapStyleFilling : public SGMapFoundName {
public:
    virtual ~CGMapStyleFilling();

    CGMapNameText *m_text;
    SGMapNameCandidate *m_candidates;
};

class CGMapNameIconSource : public CGMapStyleFilling {
public:
    CGMapNameIconSource();
    virtual ~CGMapNameIconSource() {}

    CGMapNameElementStyle *m_style;
    unsigned short m_signType;
};

class CGMapNameAreaSource : public CGMapStyleFilling {
public:
    CGMapNameAreaSource();
    virtual ~CGMapNameAreaSource() {}

    CGMapNameElementStyle *m_style;
    int m_length;
    int m_28;
    int m_height;
};

class CGMapNameMutex {
public:
    CGMapNameMutex(int isRecursive, int isShared);
    ~CGMapNameMutex();
    void lock() { pthread_mutex_lock(m_0); }
    void unlock() { pthread_mutex_unlock(m_0); }

private:
    int m_0[2];
};

struct SGMapTmcSignPosition {
    SGMapTmcSignPosition() : m_signIndex(0) {}

    int m_signIndex;
};

class CGMapNameCollection : public CGMapNameTileSource, protected SGMapTmcSignPosition {
public:
    enum { TypeAll = 13, MaxTiles = 150 };

    CGMapNameCollection(CGMapStyles *styles, CGMapNamingTileCollection &tiles, CGMapStyleHandler *handler, int *selectedHigh, int *selectedLow);
    virtual ~CGMapNameCollection();

    virtual unsigned short indexOf(unsigned long long tile, unsigned short first, unsigned short index);
    virtual void mark(unsigned long long tile, unsigned short element, int type, int isMarked);
    virtual void markPoi(const SGMapNameSource &poi, int isMarked);
    virtual int isMarked(unsigned long long tile, unsigned short element, int type);
    virtual CGNamingTileDataPtr tile(unsigned long long tile);
    virtual int isAvailable(unsigned long long tile);
    virtual void globalId(unsigned long long tile, unsigned short element, int &low, int &high);

    void markSource(const SGMapNameSource &source, int isPlaced)
    {
        if (source.m_state == 1)
            markPoi(source, isPlaced);
        else
            mark(source.m_tile, source.m_element, source.m_type, isPlaced);
    }
    void setMinimumRank(unsigned rank) { m_minimumRank = rank; }
    void initTile(CGMapNameContext *view, unsigned short index) __asm__("FUN_092807b0");
    int nextStepSetTiles(CGMapNameContext *view, short *loadedCount, short *removedCount) __asm__("FUN_092809e8");
    void writeStreet(const CHBString &name, const CHBString &fileName) __asm__("FUN_0928135c");
    SGMapNameSource *findPoi(unsigned long long tile, unsigned short element, int low, int high, int isForced, int isAll) __asm__("FUN_092834f4");
    void startPresorted(int areCitiesSorted, unsigned kinds) __asm__("FUN_09280310");
    SGMapFoundName *nextPresorted(CGMapNameContext *view, void *isPlaced, int isForced, const CGMapNameRect &area, int hasShownMode, unsigned kinds)
        __asm__("FUN_09282374");
    void startPois(int isAll, const CGMapNameRect &area) __asm__("FUN_0927ed54");
    SGMapNameSource *nextPoi(CGMapNameContext *view, int isAll, const CGMapNameRect &area) __asm__("FUN_09283aa0");
    void clearMarks(int type) __asm__("FUN_092837f4");
    void beginTargets(int type) __asm__("FUN_09285514");
    void beginManeuvers() __asm__("FUN_09284700");
    void beginTmcSigns(int type) __asm__("FUN_0928079c");
    CGMapPlacedTmcSign *nextTmcSign(CGMapNameContext *view, int type, int isUnplaced, const CGMapNameRect &area) __asm__("FUN_092822a8");
    CGMapPlacedTarget *findTarget(const SGMapNamePoint &position, int type, int number) __asm__("FUN_09285578");
    int setTargets(const CHBList<SGMapTargetReference> &targets) __asm__("FUN_09285ba0");
    int setTargets(const CHBList<SGMapTargetReference> &targets, int types) __asm__("FUN_09285854");
    int setManeuverPoints(const CHBList<SGMapNamePlace> &places) __asm__("FUN_09284760");
    SGMapNamePlace *nextManeuver(int isUnplaced, const CGMapNameRect &area) __asm__("FUN_09281f34");
    CGMapPlacedTarget *nextTarget(CGMapNameContext *view, int isUnplaced, const CGMapNameRect &area) __asm__("FUN_09282028");
    int setTmcSigns(CGMapNameContext *view, const CHBList<SGMapTmcSign> &signs) __asm__("FUN_09284f78");
    int setMarkers(const CHBList<SGMapNameSpot> &markers) __asm__("FUN_09284aac");
    int findPoi(int high, int low, unsigned short &element, unsigned long long &tile, SGMapNamePoint &position) __asm__("FUN_0927f014");
    void removeGlobal(int low, int high, int type, int isMarked) __asm__("FUN_09283408");
    int setPois(const CHBList<SGMapTargetPoi> &pois) __asm__("FUN_09285c8c");
    SGMapNameSource *source(CGMapNameIcon *icon, int type) __asm__("FUN_0927fcac");
    SGMapNameSource *findCity(unsigned long long &tile, unsigned short &element, unsigned id, const SGMapNamePoint &position,
                              SGMapNameShapeInfo &info) __asm__("FUN_0927f1f0");
    SGMapNameSource *findCity(unsigned long long tile, unsigned element) __asm__("FUN_0927fda8");
    SGMapNameSource *findCity(const CHBString &text) __asm__("FUN_09280008");
    void findStreet(const CNavLocation &location, CGMapNameElements *elements) __asm__("FUN_0928603c");
    void traceTmcSigns() __asm__("FUN_0928216c");
    int nextName(unsigned short tile) __asm__("FUN_0927f8a4");
    SGMapNameCandidate *takeCandidates(int isSorted) __asm__("FUN_0927f9cc");
    SGMapNameCandidate *collectCandidates(SGMapNameSize &size, int isSorted, int tile) __asm__("FUN_0927faf4");
    void selectTiles(const unsigned long long *tiles, short count, CGMapNameContext &view) __asm__("FUN_09281628");

private:
    int isTypeVisible(unsigned type) const { return type < m_visibleTypeCount && m_visibleTypes && m_visibleTypes[type]; }
    void applyTargets()
    {
        m_mutex.lock();
        if (m_areTargetsChanged) {
            m_targets = m_newTargets;
            m_areTargetsChanged = 0;
        }
        m_mutex.unlock();
    }
    void findNextPoi(unsigned tile, const CGMapNameRect &area);
    int collectNames(unsigned short tile, int isSorted);
    const unsigned short &elementClass(unsigned short tile) const { return m_poiInfos[tile].m_class; }
    int isPointUnused(unsigned short tile, unsigned kinds) const;
    void startTile(unsigned short tile, unsigned kinds);
    CGMapPlacedTarget *findNextTarget(const CGMapNameRect &area);
    CGMapPlacedTmcSign *findNextTmcSign(CHBList<CGMapPlacedTmcSign> &signs, const CGMapNameRect &area);

    int m_placeIndex;
    CHBList<CGMapPlacedTmcSign> m_tmcSigns;
    CHBList<CGMapPlacedTmcSign> m_routeTmcSigns;
    CHBList<SGMapNameMarker> m_markers;
    int m_markerIndex;
    int m_targetIndex;
    CHBList<CGMapPlacedTarget> m_targets;
    CHBList<CGMapPlacedTarget> m_newTargets;
    int m_areTargetsChanged;
    CHBList<SGMapTargetPoi> m_pois;
    int m_poiIndex;
    CGMapStyles *m_328;
    int *m_visibleTypes;
    unsigned m_visibleTypeCount;
    CGMapNameCollectionListeners m_listeners;
    int m_356;
    CHBList<SGMapNamePlace> m_places;
    CHBList<SGMapNamePlace> m_newPlaces;
    int m_arePlacesChanged;
    unsigned short m_selectedTileCount;
    CGMapNamingTileCollection *m_tiles;
    unsigned short m_candidateTiles[150];
    short m_candidateTileCount;
    SGMapNamingItem m_items[150];
    SGMapNameShapeInfo m_poiInfos[150];
    CGMapStylePOI *m_poiStyles[150];
    SGMapNameShapeLimits m_poiLimits[150];
    CGMapNameElementStyle *m_signStyles[150];
    CGMapNameElementStyle *m_lineStyles[150];
    CGMapNameElementStyle *m_areaStyles[150];
    SGMapNameCandidate *m_candidates[150];
    short m_selectedTiles[150];
    int m_elementKinds[150];
    CGMapVisibleArea m_area;
    SGMapNameSource m_source;
    SGMapNameSource m_containerSource;
    CGMapNameTextSource m_textSource;
    CGMapNameIconSource m_iconSource;
    CGMapNameAreaSource m_areaSource;
    CGMapStyleHandler *m_styles;
    unsigned m_minimumRank;
    int m_15700[13];
    int *m_selectedHigh;
    int *m_selectedLow;
    CGMapNameMutex m_mutex;
    int m_language;
    CGMapTargetListener *m_listener;
};

#endif
