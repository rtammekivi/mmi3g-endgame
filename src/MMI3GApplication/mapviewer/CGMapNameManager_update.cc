/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 _Znwj=0x0807e738 _ZN21SGMapSelectionRequestC1ERKS_=0x092866b0 _ZN7CHBListI21SGMapSelectionRequestE6removeEii=0x0928c038 _ZN7CHBListI21SGMapSelectionRequestEixEi=0x092893d0 _ZN7CHBListIP9CGMapNameEixEi=0x0805f3e4 _ZN21CGMapNameTopTargetTMCC1Ev=0x09299018 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN20CGMapObjectSelectionC1Ev=0x08d32a78 _ZN16CGMapNameHitListD1Ev=0x081117ac */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameManager.h"
#include "CGMapNameCollection.h"
#include "CGMapNameTopTargetTMC.h"
#include "CHBString.h"

class CGMapStyleHandler {
public:
    int isHidden(int naming) const { return !((m_namingAttributes[naming] >> 8) & 1); }

    int m_0[370];
    CGMapTmcStyle m_maneuver;
    int m_1508[193];
    int m_namingAttributes[13];
};

extern const CHBTraceInfo traceDoUnpackPOIContainer __asm__("d_09d85aa8");
extern const CHBTraceInfo traceFindManeuverPointPositions __asm__("d_09d85a30");
extern const CHBTraceInfo traceSetNewSelectedItem __asm__("d_09d85ac0");
extern const char s_099fe8c8[] __asm__("s_099fe8c8");
extern const char s_099fe81c[] __asm__("s_099fe81c");
extern const char s_099fe834[] __asm__("s_099fe834");
extern const char s_099fe840[] __asm__("s_099fe840");

void clearCollisions(CGMapCollision *collision) __asm__("FUN_092a0c40");
int compareText(const unsigned *text, const unsigned *other, int isCaseIgnored) __asm__("FUN_0935c5c4");

void CGMapNameManager::projectTiles(CGMapNameContext *view)
{
    for (int i = m_tiles->m_count - 1; i >= 0; i--) {
        SGMapNamePoint point(m_tiles->bounds(i).m_origin);
        SGMapNamePoint displayed(point);
        view->toDisplay(displayed);
        view->toBuffer(point);
    }
}

void CGMapNameManager::releaseImages(CGMapNameContext *view, CGMapNameDrawContext *context, const SGMapNamePoint &offset)
{
    clearCollisions(collisions());
    int i = 0;
    m_isCollisionKept = i;
    for (; i != TypeCount; i++) {
        m_names[i].releaseImages(view, context, offset, m_tiles, (CGMapCollision *)m_collection, m_modes[i]);
        m_names[i].addCollisions(collisions());
    }
}

CGMapName *CGMapNameManager::find(const CHBString &text, int category)
{
    unsigned start[100];
    unsigned i = 0;
    if (text.length()) {
        do {
            start[i] = text.charAt(i);
            i++;
        } while (i < text.length() && i < 98);
    }
    start[i] = 0;
    CGMapName *name = m_names[category].m_first;
    while (name) {
        if (!compareText((const unsigned *)name->name5(), start, 1))
            break;
        name = name->m_next;
    }
    return name;
}

void CGMapNameManager::unpackContainer(int *isChanged, const SGMapSelectionRequest &request)
{
    *m_pending = 0;
    *m_finished = 0;
    if (m_isContainerOpen) {
        for (CGMapName *name = m_names[CategoryPoi].m_first; name; name = name->m_next) {
            CGMapNameIconContainer *container = (CGMapNameIconContainer *)((CGMapNameIcon *)name)->container();
            if (container)
                container->close();
        }
        m_isContainerOpen = 0;
        m_containerItem = -1;
        m_isSelectionChanged = 1;
        releaseNames(m_device, CategoryPoi);
        *isChanged = 1;
        request.m_id.m_listener->clear();
        m_redrawSteps = 2;
    }
}

void CGMapNameManager::packContainer(int *isChanged, const SGMapSelectionRequest &request, unsigned short rotation)
{
    CHBTrace trace(&traceDoUnpackPOIContainer);
    *m_pending = 0;
    *m_finished = 0;
    CGMapNameRect rect;
    if (m_isContainerOpen)
        unpackContainer(isChanged, request);
    for (CGMapName *name = m_names[CategoryPoi].m_first; name; name = name->m_next) {
        CGMapNameIconContainer *container = (CGMapNameIconContainer *)((CGMapNameIcon *)name)->container();
        if (container && container->serial() == request.m_position.containerId()) {
            trace.info(s_099fe8c8, container->serial(), request.m_position.m_x);
            container->open();
            container->rotatedBounds(&rect, rotation);
            m_isContainerOpen = 1;
            *isChanged = 1;
            m_containerItem = 0;
            m_isSelectionChanged = 1;
            break;
        }
    }
    request.m_id.m_listener->unpacked(request.m_id.m_request, m_isContainerOpen, rect);
}

void CGMapNameManager::updateContainer(CGMapNameContext *view)
{
    if (m_isContainerOpen) {
        CGMapNameIconContainer *container = findOpenContainer();
        if (!m_modes[CategoryPoi])
            m_device->draw50(CategoryPoi);
        if (container) {
            container->m_view = view;
            container->drawEntries(m_device, m_modes[CategoryPoi], container->indexOf(*m_pending, *m_finished), (void *)m_styles->isHidden(CategoryPoi));
            container->m_view = 0;
        } else {
            hbAssertFailed(4963, mapNameFile);
        }
    } else {
        redraw(CategoryPoi);
    }
}

void CGMapNameManager::processRequests(CGMapNameContext *view)
{
    int isChanged = 0;
    while (m_requests.count()) {
        SGMapSelectionRequest request(m_requests[0]);
        m_requests.remove(0, 0);
        if (request.m_kind)
            packContainer(&isChanged, request, view->rotation());
        else
            unpackContainer(&isChanged, request);
    }
    if (isChanged)
        updateContainer(view);
}

void CGMapNameManager::setSelectedItem(int index)
{
    CHBTrace trace(&traceSetNewSelectedItem);
    pthread_mutex_lock(m_mutex.m_0);
    m_selection.clear();
    if (index < m_items.count() && index >= 0) {
        CGMapName *name = m_items[index];
        if (name)
            name->location((SGMapNameLocation &)m_selection);
    }
    pthread_mutex_unlock(m_mutex.m_0);
}

void CGMapNameManager::setMode(int mode)
{
    int isChanged = 0;
    for (int i = TypeCount - 1; i >= 0; i--) {
        if (m_modes[i] != mode)
            isChanged = 1;
    }
    m_hasShownMode = mode == 1;
    m_hasHiddenMode = mode == 0;
    if (isChanged) {
        m_areModesChanged = 1;
        releaseNames(m_device);
        m_collection->clearMarks(TypeCount);
        clearNames();
        clearCollisions(collisions());
        for (int i = TypeCount - 1; i >= 0; i--) {
            if (m_modes[i] != mode)
                m_modes[i] = mode;
        }
        if (mode == 1) {
            setKindVisible(5, 0);
            *m_drawnTypes = 152;
        } else {
            setKindVisible(0, 1);
            setKindVisible(1, 1);
            setKindVisible(3, 1);
            setKindVisible(5, 1);
            setKindVisible(7, 1);
            *m_drawnTypes = 1023;
        }
    }
}

void CGMapNameManager::placeManeuvers(CGMapNameContext *view)
{
    CHBTrace trace(&traceFindManeuverPointPositions);
    CGMapTmcStyle *style = &m_styles->m_maneuver;
    if (style) {
        m_collection->beginManeuvers();
        SGMapNamePlace *place;
        while ((place = m_collection->nextManeuver(1, view->bufferRect()))) {
            trace.info(s_099fe81c, place->m_x, place->m_y, place->m_id);
            CGMapNameTopTargetTMC *name = new CGMapNameTopTargetTMC;
            if (name) {
                name->m_type = 9;
                name->set(view, *(const SGMapTopTargetSource *)place, style);
                if (name->show(view, m_modes[10], m_device, validator(), 0) && m_names[10].append(name)) {
                    name->addCollisions(collisions());
                    markShown(name);
                    place->m_isPlaced = 1;
                    trace.info(s_099fe834);
                } else {
                    delete name;
                    place->m_isPlaced = 0;
                    trace.info(s_099fe840);
                }
            }
        }
    }
}
