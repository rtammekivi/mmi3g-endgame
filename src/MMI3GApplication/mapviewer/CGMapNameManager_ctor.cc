/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CGMapNameManagerC1EPiP19CGMapNameCollectionP25CGMapNamingTileCollectionP17CGMapStyleHandlerP20CGMapNameDrawContextS0_S0_=0x0928b3e4 _ZTV16CGMapNameManager=0x099fe728 _ZN14CGMapNameArrayC1Ev=0x092a1b68 _ZN19CGMapNameCollisionsC1EPi=0x092a0b90 _ZN8CHBMutexC1Eii=0x080847d8 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN16CGMapNameLookupsC1Ev=0x09286898 _ZN7CHBListIP9CGMapNameEC2Ei=0x08072908 _ZN7CHBListIP9CGMapNameEC1Ei=0x08072908 _ZN22CGMapSelectionRequestsC1Ev=0x092868b0 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapName.h"
#include "CGMapNameArray.h"
#include "CHBList.h"

class CGMapNameCollection;
class CGMapNamingTileCollection;
class CGMapStyleHandler;
class CGMapSelectionListener;
class CGMapTextServer;

template <> CHBList<CGMapName *>::CHBList(int capacity);

class CGMapNameValidator {
public:
    virtual int isBelowLimit(const CGMapNameRect &area, int category, unsigned limit);
    virtual void validator1();
    virtual void validator2();
};

class CGMapLandmarkFilter {
public:
    virtual void filter0();
    virtual void filter1();
    virtual void filter2();
    virtual int isLandmarkAllowed(int x, int y);
};

class CGMapNameMarks {
public:
    virtual void mark();
};

class CGMapTextConsumer {
public:
    virtual void processEvent(const void *event);
};

class CGMapNameCollisions {
public:
    CGMapNameCollisions(int *drawnTypes);

private:
    int m_0[177];
};

class CHBMutex {
public:
    CHBMutex(int isRecursive, int isShared);

private:
    int m_0[2];
};

class CNavLocation {
public:
    CNavLocation();

private:
    int m_0[8];
};

class CGMapNameLookups {
public:
    CGMapNameLookups();

private:
    int m_0[4];
};

class CGMapSelectionRequests {
public:
    CGMapSelectionRequests();

private:
    int m_0[8];
};

class CGMapNamePointers : public CHBList<CGMapName *> {
public:
    CGMapNamePointers(int capacity) : CHBList<CGMapName *>(capacity) { m_default = 0; }
};

struct SGMapSelectionCircle {
    SGMapSelectionCircle() : m_state(2), m_x(0), m_y(0) {}

    int m_state;
    int m_x;
    int m_y;
    int m_radius;
    int m_16;
};

struct SGMapNameKey {
    SGMapNameKey() : m_tile(0), m_element(0), m_position(0, 0), m_id(0), m_type(9), m_low(0), m_high(0), m_class(0), m_subClass(0) {}

    unsigned long long m_tile;
    unsigned short m_element;
    SGMapNamePoint m_position;
    int m_id;
    int m_type;
    int m_low;
    int m_high;
    int m_class;
    unsigned short m_subClass;
};

class CGMapNameManager : public CGMapNameValidator, public CGMapLandmarkFilter, public CGMapNameMarks, public CGMapTextConsumer {
public:
    enum { TypeCity = 4, TypeCount = 13 };

    CGMapNameManager(int *drawnTypes, CGMapNameCollection *collection, CGMapNamingTileCollection *tiles, CGMapStyleHandler *styles,
                     CGMapNameDrawContext *device, int *pending, int *finished);
    virtual int isBelowLimit(const CGMapNameRect &area, int category, unsigned limit);
    virtual void validator1();
    virtual void validator2();
    virtual void mark();
    virtual void processEvent(const void *event);
    virtual void filter0();
    virtual void filter1();
    virtual void filter2();
    virtual int isLandmarkAllowed(int x, int y);
    void setStyleOffset(int offset) __asm__("FUN_09286784");

private:
    CGMapNameArray m_names[TypeCount];
    SGMapNamePoint m_offset;
    SGMapNamePoint m_tileOffset;
    SGMapNamePoint m_nameOffset;
    SGMapSelectionCircle m_circle;
    int *m_drawnTypes;
    CGMapNameCollection *m_collection;
    CGMapNamingTileCollection *m_tiles;
    CGMapNameCollisions m_collision;
    int m_1092;
    int m_selectedItem;
    int m_containerItem;
    SGMapNameKey m_selection;
    SGMapNameKey m_target;
    CHBMutex m_mutex;
    SGMapNamePoint m_1200;
    SGMapNamePoint m_1208;
    int m_isSelectionChanged;
    int m_1220;
    CGMapSelectionListener *m_listener;
    float m_distance;
    int *m_pending;
    int *m_finished;
    CNavLocation m_location;
    int m_isStateChanged;
    int m_state;
    int m_requestedState;
    int m_isDensityChanged;
    int m_density;
    int m_1292;
    int m_1296;
    CGMapNameRect m_area;
    int m_1316;
    int m_1320;
    int m_language;
    CGMapStyleHandler *m_styles;
    CGMapNameDrawContext *m_device;
    unsigned m_changes;
    int m_1340;
    unsigned m_progress;
    int m_1348;
    int m_1352;
    int m_priority;
    int m_isFinished;
    unsigned m_subStep;
    int m_modes[TypeCount];
    int m_areModesChanged;
    int m_hasShownMode;
    int m_hasHiddenMode;
    unsigned m_updatedKinds;
    unsigned m_newKinds;
    CGMapNameLookups m_lookups;
    int m_isLookupActive;
    int m_visibleKinds[TypeCount];
    CGMapNamePointers m_items;
    CGMapTextServer *m_textServer;
    int m_isContainerOpen;
    int m_1536;
    signed char m_redrawSteps;
    int m_1544;
    int m_landmarkWidth;
    int m_landmarkHeight;
    CGMapSelectionRequests m_requests;
    int m_1588;
};

CGMapNameManager::CGMapNameManager(int *drawnTypes, CGMapNameCollection *collection, CGMapNamingTileCollection *tiles, CGMapStyleHandler *const styles,
                                   CGMapNameDrawContext *const device, int *const pending, int *const finished)
    : m_offset(0, 0), m_tileOffset(0, 0), m_nameOffset(0, 0), m_drawnTypes(drawnTypes), m_collection(collection), m_tiles(tiles),
      m_collision(drawnTypes), m_1092(0), m_selectedItem(-1), m_containerItem(-1), m_mutex(1, 0), m_1200(0, 0), m_1208(0, 0),
      m_isSelectionChanged(0), m_listener(0), m_distance(10000.0f), m_pending(pending), m_finished(finished), m_isStateChanged(0), m_state(0),
      m_requestedState(0), m_isDensityChanged(0), m_density(0), m_1292(0), m_1296(0), m_area(SGMapNamePoint(0, 0), SGMapNameSize(0, 0)),
      m_1316(0), m_1320(0), m_language(0), m_styles(styles), m_device(device), m_changes(0), m_1340(0), m_progress(0), m_1348(0), m_1352(0),
      m_priority(-1), m_isFinished(1), m_subStep(0), m_areModesChanged(0), m_hasShownMode(0), m_hasHiddenMode(0), m_updatedKinds(0),
      m_newKinds(0xffffffff), m_isLookupActive(0), m_items(32), m_textServer(0), m_isContainerOpen(0), m_1536(0), m_redrawSteps(0), m_1544(0),
      m_landmarkWidth(0), m_landmarkHeight(0), m_1588(0)
{
    m_circle.m_state = 2;
    m_names[TypeCity].setSorted(1);
    setStyleOffset(0);
    int i;
    for (i = TypeCount - 1; i >= 0; i--) {
        m_names[i].m_type = i;
        m_visibleKinds[i] = 1;
    }
    for (i = TypeCount - 1; i >= 0; i--)
        m_modes[i] = 0;
}
