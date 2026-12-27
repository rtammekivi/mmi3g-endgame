#ifndef CGMAPNAMEMANAGER_H
#define CGMAPNAMEMANAGER_H

#pragma interface
#include "CGMapNameArray.h"
#include "CGMapNameIconContainer.h"
#include "CGMapNameManagerLists.h"
#include "CHBList.h"
#include "CHBTrace.h"

struct CGMapObjectSelection;
struct SGMapNameAreaSource;
struct SGMapNameLineSource;
struct SGMapStreetSignSource;
class CGMapDrawContext;
class CGMapNameCollection;
class CGMapNamingTileCollection;
class CGMapNameTopTargetTMC;
class CGMapNameIconWithText;
class CGMapNameValidator;
class CGMapProjection;
class CGMapStyleHandler;
class CGMapViewSurface;
class CHBString;
class CNavLocation;

class CGMapSelectionListener {
public:
    virtual void listener0();
    virtual void listener1();
    virtual void positionSelected(int request, CGMapObjectSelection selection);
    virtual void areaSelected(int request, CGMapObjectSelection selection);
    virtual void notFound(int request, CGMapObjectSelection selection);
    virtual void selected(const CGMapObjectSelection &selection);
    virtual void unpacked(int request, int isOpen, const CGMapNameRect &rect);
    virtual void clear();
};

struct SGMapSelectionPosition {
    unsigned long long containerId() const { return *(const unsigned long long *)this; }

    int m_x;
    int m_y;
};

struct SGMapSelectionId {
    SGMapSelectionId(CGMapSelectionListener *listener, int request);
    SGMapSelectionId(const SGMapSelectionId &other);

    CGMapSelectionListener *m_listener;
    int m_request;
};

struct SGMapSelectionRequest {
    enum Kind { KindClear, KindSelect };

    SGMapSelectionRequest();
    SGMapSelectionRequest(Kind kind, CGMapSelectionListener *listener, int request, const SGMapSelectionPosition &position);
    SGMapSelectionRequest(const SGMapSelectionRequest &other);

    Kind m_kind;
    SGMapSelectionId m_id;
    SGMapSelectionPosition m_position;
};

#ifndef CGMAPSELECTIONREQUEST_LISTS
template <> void CHBList<SGMapSelectionRequest>::insert(int index, int n, const SGMapSelectionRequest *values);
#endif

class CGMapSelectionRequests : public CHBList<SGMapSelectionRequest> {
public:
    void add(const SGMapSelectionRequest &request) { insert(count(), 1, &request); }
};

struct SGMapSelectionCircle {
    enum { KindCircle, KindRect, KindNone };

    int m_kind;
    int m_x;
    int m_y;
    int m_radius;
    int m_16;
};

struct SGMapNameKeyId {
    void set(const SGMapNameKeyId &other)
    {
        m_tile = other.m_tile;
        m_number = other.m_number;
    }

    unsigned long long m_tile;
    int m_number;
};

struct SGMapNameKey {
    SGMapNameKey &operator=(const SGMapNameKey &other)
    {
        ((SGMapNameKeyId *)this)->set((const SGMapNameKeyId &)other);
        m_position = other.m_position;
        m_20 = other.m_20;
        m_type = other.m_type;
        m_28 = other.m_28;
        m_32 = other.m_32;
        m_36 = other.m_36;
        m_40 = other.m_40;
        return *this;
    }

    void set(int category, int number, int type)
    {
        m_category = category;
        m_number = number;
        m_type = type;
    }

    int hasLow(int low) const { return m_28 == low; }
    int isIcon() const { return m_type == 0 || m_type == 7; }

    void clear()
    {
        m_type = 9;
        m_tile = 0;
        m_element = 0;
        m_20 = 0;
    }

    union {
        struct {
            unsigned long long m_tile;
            unsigned short m_element;
        };
        struct {
            int m_category;
            int m_4;
            int m_number;
        };
    };
    SGMapNamePoint m_position;
    int m_20;
    int m_type;
    int m_28;
    int m_32;
    int m_36;
    short m_40;
};

class CGMapSelectionLookup;

typedef unsigned SGMapNameKinds;

static inline bool hasKind(unsigned kinds, int kind) { return (kinds >> kind) & 1; }
static inline int hasInt(unsigned kinds, int kind) { return (kinds >> kind) & 1; }
static inline int hasMask(unsigned kinds, unsigned mask) { return kinds & mask; }

struct SGMapNameKindFlags {
    unsigned m_0 : 2;
    unsigned m_hasSigns : 1;
    unsigned m_3 : 2;
    unsigned m_hasAreas : 1;
    unsigned m_hasPois : 1;
    unsigned m_7 : 1;
    unsigned m_hasPresorted : 1;
    unsigned m_hasTargets : 1;
};

struct SGMapCollisionState {
    void setSignsPlaced(int areSignsPlaced) { m_areSignsPlaced = areSignsPlaced; }

    int m_0[6];
    int m_areSignsPlaced;
};

struct SGMapNameEvent {
    enum { ElementTexts = 0x80000007 };

    int m_0;
    unsigned m_type;
};

class CGMapTextServer;

struct SGMapNameMutex {
    int m_0[2];
};

class CGMapNameManager {
public:
    enum { TypeCount = 13, CategoryPoi = 6 };
    enum State { StateNone, StatePoi, StateTarget, StateRoute = 4 };
    enum { KindTarget = 4, KindNone = 9 };
    enum { VisiblePoi = 5, VisibleAny = 8 };

    void releaseNames(CGMapNameDrawContext *context) __asm__("FUN_09286728");
    void printPlacedNames(int mask) __asm__("FUN_092867b0");
    void clearNames() __asm__("FUN_09286b60");
    void releaseNames(CGMapNameDrawContext *context, int category) __asm__("FUN_09286ea0");
    void resetImages() __asm__("FUN_09287054");
    CGMapNameIconContainer *findOpenContainer() __asm__("FUN_09288a00");
    int clearRoutes() __asm__("FUN_0928d9e8");
    int clearTraffic() __asm__("FUN_0928da50");
    int clearAll() __asm__("FUN_0928dadc");
    int setPriority(int isSelected, const SGMapSelectionCircle &circle) __asm__("FUN_092868d0");
    int setStyle(int &isSelected, const SGMapSelectionCircle &circle) __asm__("FUN_09286988");
    int setVisible(const int &type, int number) __asm__("FUN_09286a5c");
    void removeSelection(CGMapSelectionListener *listener) __asm__("FUN_0928fb50");
    void insertSelection(CGMapSelectionListener *listener, int request, const SGMapSelectionPosition &position) __asm__("FUN_0928fba0");
    void setSelectedItem(int index) __asm__("FUN_09289330");
    void selectNamed(CGMapSelectionListener *listener, int request) __asm__("FUN_0928ea04");
    void findSelected(const SGMapNameKey &key, CGMapNameIcon *&icon, CGMapNameIconContainer *&container, CGMapNameTopTargetTMC *&target,
                      CGMapNameTopTargetTMC *&sign, CGMapName *&city, CGMapName *&street, int &item) __asm__("FUN_09288be8");
    void notifySelection(CGMapSelectionListener *listener) __asm__("FUN_0928d87c");
    void unpackContainer(int *isChanged, const SGMapSelectionRequest &request) __asm__("FUN_0928884c");
    void packContainer(int *isChanged, const SGMapSelectionRequest &request, unsigned short rotation) __asm__("FUN_092888ec");
    void processRequests(CGMapNameContext *view) __asm__("FUN_0928c0b0");
    void updateContainer(CGMapNameContext *view) __asm__("FUN_09288a48");
    void redraw(int category) __asm__("FUN_092871a4");
    void projectTiles(CGMapNameContext *view) __asm__("FUN_09287134");
    void releaseImages(CGMapNameContext *view, CGMapNameDrawContext *context, const SGMapNamePoint &offset) __asm__("FUN_092870a0");
    CGMapName *find(const CHBString &text, int category) __asm__("FUN_09288b50");
    void setModes(const int *modes) __asm__("FUN_09286b90");
    void setMode(int mode) __asm__("FUN_09286cb8");
    int selectTiles(int category, CGMapNameContext &view) __asm__("FUN_09286ed8");
    void placeManeuvers(CGMapNameContext *view) __asm__("FUN_09287428");
    void placeTargets(CGMapNameContext *view) __asm__("FUN_092875a4");
    void placeTmcSigns(int type, CGMapNameContext *view) __asm__("FUN_09287700");
    void selectArea(CGMapObjectSelection &selection, CGMapSelectionListener *listener, int request) __asm__("FUN_0928cdc8");
    void respond(CGMapObjectSelection &selection, CGMapSelectionListener *listener, int request) __asm__("FUN_09288ff8");
    void processEvent(const SGMapNameEvent &event) __asm__("FUN_0928cb50");
    int isBelowLimit(const CGMapNameRect &area, int category, unsigned limit) __asm__("FUN_092887cc");
    int isLandmarkAllowed(int x, int y) __asm__("FUN_09288680");
    void placeArea(CGMapNameContext *view, SGMapNameAreaSource *source) __asm__("FUN_09287d40");
    void placeStreetSign(CGMapNameContext *view, SGMapStreetSignSource *source) __asm__("FUN_09287888");
    CGMapNameIconWithText *placeCity(CGMapNameContext *view, SGMapNameSource *source, int isSelected, int isChecked) __asm__("FUN_09287a90");
    void placeLine(CGMapNameContext *view, SGMapNameLineSource *source, int type) __asm__("FUN_09287f20");
    void placeLandmark(CGMapNameContext *view, const SGMapNameSource &source, int type) __asm__("FUN_092881d8");
    int placePresorted(CGMapNameContext *view) __asm__("FUN_09288344");
    int beginPositions(CGMapNameContext *context, unsigned reasons, const SGMapNamePoint &offset, unsigned scale, int areTilesAdded,
                       int areTilesRemoved, SGMapNameKinds kinds, int isLast) __asm__("FUN_0928ff1c");
    int step(CGMapNameContext *view) __asm__("FUN_0928e954");
    int findPositions(CGMapNameContext *view) __asm__("FUN_0928ab14");
    void finishPositions(CGMapNameContext *view) __asm__("FUN_0928db8c");
    void startLookup(CGMapSelectionLookup *lookup) __asm__("FUN_0928c688");
    void insertArea(CGMapProjection *projection, CGMapSelectionListener *listener, CGMapNameContext *view, int request, const SGMapNamePoint &position,
                    const SGMapNameSize &size, CGMapViewSurface *surface, int color, int style) __asm__("FUN_0928f8dc");
    void insertCircle(CGMapProjection *projection, CGMapSelectionListener *listener, CGMapNameContext *view, int request, const SGMapNamePoint &position,
                      const SGMapNamePoint &geoPosition, int diameter, CGMapViewSurface *surface, unsigned kinds, int areNamesNeeded)
        __asm__("FUN_0928ec50");
    void collectArea(CGMapProjection *projection, CGMapNameContext *view, CGMapObjectSelection &selection, const SGMapNamePoint &position,
                     const SGMapNameSize &size, CGMapViewSurface &surface, unsigned kinds, int style) __asm__("FUN_0928b664");

    int selectPoi(CGMapNameDrawContext *context, int globalHigh, int globalLow, unsigned long long tile, unsigned short element, int x, int y,
                  int kind, unsigned short subKind, int isAreaSelected) __asm__("FUN_0928d3dc");
    void collectShapes(CGMapProjection *projection, CGMapNameContext *view, CGMapObjectSelection &selection, int width, const SGMapNamePoint &position,
                       const SGMapNamePoint &geoPosition) __asm__("FUN_0928bbd0");
    int findPoiPositions(CGMapNameContext *view) __asm__("FUN_0928a564");
    int updateNames(unsigned type, CGMapNameContext *view) __asm__("FUN_09289408");
    void collectItems(CGMapNameContext *view, SGMapNameKinds kinds) __asm__("FUN_0928c1e4");
    int selectNearest(CGMapProjection *projection, CGMapViewSurface &surface, const SGMapNamePoint &position, int size, unsigned kinds)
        __asm__("FUN_0928ce90");
    int selectElement(const CNavLocation &location, int kind, CGMapNameElements *elements) __asm__("FUN_0928fd08");

private:
    CGMapNameValidator *validator() { return (CGMapNameValidator *)&m_vtables[2]; }
    int *const &drawnTypes() const { return m_drawnTypes; }
    CGMapCollision *collisions() { return (CGMapCollision *)m_384; }
    void setKindVisible(int kind, int isVisible)
    {
        m_visibleKinds[kind] = isVisible;
        m_visibleKinds[VisibleAny] = m_visibleKinds[2] || m_visibleKinds[3] || m_visibleKinds[4] || m_visibleKinds[5] || m_visibleKinds[7];
    }
    const int &modeOf(int type) const { return m_modes[type]; }
    void showName(CGMapName *name)
    {
        name->addCollisions(collisions());
        markShown(name);
    }
    int appendName(CGMapName *name, int type)
    {
        if (!m_names[type].append(name))
            return 0;
        return 1;
    }
    int addName(CGMapName *name, int type)
    {
        if (!m_names[type].append(name))
            return 0;
        showName(name);
        return 1;
    }
    int addName(CGMapName *name, int type, int isNew)
    {
        if (isNew && !m_names[type].append(name))
            return 0;
        showName(name);
        return 1;
    }
    int isPoiState() const { return m_state == StatePoi || m_state == StateRoute; }
    inline void markSource(const SGMapNameSource &source, int isPlaced);
    SGMapCollisionState &collisionState() { return *(SGMapCollisionState *)m_384; }
    CGMapNameCollection *const &collection() const { return m_collection; }
    CGMapNameDrawContext *device() const { return m_device; }
    void markShown(CGMapName *name)
    {
        if (!name->isShown())
            m_names[name->m_type].m_shownCount++;
        name->m_flag1 = 1;
    }

    static inline int isCombinable(const CGMapNameIcon *icon, const CGMapNameIcon *other, const CGMapNameIconContainer *container);
    void releaseHidden(CGMapNameArray &names, CGMapNameDrawContext *context) { names.releaseHidden(context, m_isCollisionKept == 1 ? 0 : collisions()); }
    void releaseHidden(CGMapNameArray &names) { releaseHidden(names, m_device); }
    void releaseHidden(int type) { releaseHidden(m_names[type]); }
    void markHidden(CGMapName *name)
    {
        if (name->isShown())
            m_names[name->m_type].m_shownCount--;
        name->m_flag1 = 0;
    }
    void setShown(CGMapName *name, int isShown)
    {
        if (isShown) {
            if (!name->isShown())
                m_names[name->m_type].m_shownCount++;
        } else {
            if (name->isShown())
                m_names[name->m_type].m_shownCount--;
        }
        name->m_flag1 = (unsigned char)isShown;
    }

    int m_vtables[4];
    CGMapNameArray m_names[TypeCount];
    SGMapNamePoint m_size;
    SGMapNamePoint m_offset;
    SGMapNamePoint m_center;
    SGMapSelectionCircle m_circle;
    int *m_drawnTypes;
    CGMapNameCollection *m_collection;
    CGMapNamingTileCollection *m_tiles;
    int m_384[6];
    int m_areTmcSignsPlaced;
    int m_412[170];
    int m_isCollisionKept;
    int m_selectedItem;
    int m_containerItem;
    SGMapNameKey m_selection;
    SGMapNameKey m_target;
    SGMapNameMutex m_mutex;
    SGMapNamePoint m_1200;
    SGMapNamePoint m_1208;
    int m_isSelectionChanged;
    int m_1220;
    CGMapSelectionListener *m_listener;
    float m_distance;
    int *m_pending;
    int *m_finished;
    int m_1240[8];
    int m_isStateChanged;
    State m_state;
    State m_requestedState;
    int m_isDensityChanged;
    int m_density;
    int m_margin;
    int m_isPoiSearchLimited;
    CGMapNameRect m_area;
    int m_isPerspective;
    int m_isZoomingOut;
    int m_language;
    CGMapStyleHandler *m_styles;
    CGMapNameDrawContext *m_device;
    SGMapNameKinds m_changes;
    int m_1340;
    SGMapNameKinds m_progress;
    int m_isJustRotated;
    int m_areTilesChanged;
    int m_priority;
    int m_isFinished;
    unsigned m_subStep;
    int m_modes[TypeCount];
    int m_areModesChanged;
    int m_hasShownMode;
    int m_hasHiddenMode;
    SGMapNameKinds m_updatedKinds;
    union {
        SGMapNameKinds m_newKinds;
        SGMapNameKindFlags m_newFlags;
    };
    CHBList<CGMapSelectionLookup *> m_lookups;
    int m_isLookupActive;
    int m_visibleKinds[TypeCount];
    CHBList<CGMapName *> m_items;
    CGMapTextServer *m_textServer;
    int m_isContainerOpen;
    int m_1536;
    unsigned char m_redrawSteps;
    int m_1544;
    SGMapNamePoint m_landmarkSpacing;
    CGMapSelectionRequests m_requests;
    int m_1588;
};

#endif
