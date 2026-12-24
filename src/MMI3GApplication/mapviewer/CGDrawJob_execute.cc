/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI19SGMapManeuverCircleEC1Ev=0x09336f24 _ZN7CHBListI19SGMapManeuverCircleED1Ev=0x08d33c14 _ZN7CHBListI19SGMapManeuverCircleEixEi=0x09281efc _ZN7CHBListI19SGMapManeuverCircleE6insertEiiPKS0_=0x0933ab18 _ZN17CGDrawRequestListC1Ev=0x092d2da8 _ZN17CGDrawRequestListD1Ev=0x08d33c3c _ZN11CGNameColorC1Effff=0x08cf9324 _ZN21CGDrawJobFinishedInfoC1Eiiii=0x09336ab0 _ZdaPv=0x0807e79c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGDrawJob.h"
#include "CHBTrace.h"
#include "CHBList.h"

enum { Trace_Info = 8 };

struct SGMapManeuverCircle {
    CGDrawPoint m_position;
    unsigned short m_8;
    unsigned short m_radius;
    int m_12[2];
};

class CGNameColor {
public:
    CGNameColor(float red, float green, float blue, float alpha);

private:
    unsigned m_value;
};

class CGDrawNames {
public:
    int setManeuverPoints(const CHBList<SGMapManeuverCircle> &maneuvers) __asm__("FUN_09284760");
    int setTargets(const int *targets) __asm__("FUN_09285ba0");
};

struct CGDrawNameOwner {
    char m_0[18608];
    CGDrawNames m_names;
};

class CGDrawProjection {
public:
    void update(CGDrawJobOwner *owner) __asm__("FUN_093337c4");
};

struct CGDrawJobFinishedInfo {
    CGDrawJobFinishedInfo(int id, int updateFrequency, int m_8, int frame);

    const int m_id;
    const int m_updateFrequency;
    const int m_8;
    const int m_frame;
};

struct CGDrawScreenPoint {
    CGDrawScreenPoint(const CGDrawPoint &point) : m_x(point.m_x), m_y(point.m_y) {}
    ~CGDrawScreenPoint() {}

    int m_x;
    int m_y;
};

extern "C" int TraceEvent(int code, ...) __asm__("FUN_0804b9c4");
void sendUpdateComplete(const CGDrawJobFinishedInfo &info) __asm__("FUN_0933d0bc");
int isAreaIntersecting(const CGDrawScreenPoint *corners, const CGDrawArea &area) __asm__("FUN_0925b310");

extern const CHBTraceInfo traceExecute __asm__("d_09d8a958");
extern const char s_cleaned[] __asm__("s_09a10934");
extern const char s_collected[] __asm__("s_09a10958");
extern const char s_render[] __asm__("s_09a1097c");
extern const char s_renderTile[] __asm__("s_09a10998");
extern const char s_missingTile[] __asm__("s_09a109c8");
extern const char s_notReady[] __asm__("s_09a109fc");
extern const char s_ready[] __asm__("s_09a10a18");
extern const char s_send[] __asm__("s_09a10a38");

int CGDrawJob::execute()
{
    TraceEvent(0x4000001e, 201, 0, 0);
    CHBTrace trace(&traceExecute);
    m_size = m_owner->m_screen.size();
    if (m_owner->m_pool->tileCache())
        m_owner->m_pool->tileCache()->setMode(m_owner->m_pool->renderMode() == 3);
    trace.info(s_cleaned, m_owner->m_queue->m_count);
    collectDrawTiles();
    trace.info(s_collected, m_owner->m_queue->m_count);
    CHBList<SGMapManeuverCircle> maneuvers;
    for (int i = 0; i < m_owner->m_maneuvers.count(); i++) {
        const SGMapManeuverCircle &maneuver = m_owner->m_maneuvers[i];
        const CGDrawObjectQueue &queue = *m_owner->m_queue;
        for (int k = queue.m_count - 1; k != -1; k--) {
            const CGDrawTile &tile = queue.tile(k);
            if (tile.m_content->isPending() == 2 && tile.m_content->m_area.contains(maneuver.m_position)) {
                maneuvers.insert(maneuvers.m_count, 1, &m_owner->m_maneuvers[i]);
                break;
            }
        }
    }
    if (maneuvers.count())
        generateManeuverTile(maneuvers);
    else
        clearManeuverTile();
    if (m_owner->m_nameOwner->m_names.setManeuverPoints(maneuvers)) {
        m_owner->m_changes |= 0x100;
        m_owner->setPois(-1);
    }
    if (m_owner->m_hasTargets) {
        m_owner->m_changes |= 0x50;
        m_owner->setPois(-1);
    }
    if (!m_owner->m_isProjected)
        m_owner->m_projection->update(m_owner);
    m_owner->m_pool->setStyles(&m_owner->m_styles->m_surfaces);
    trace.info(s_render, m_owner->m_queue->m_count);
    if (trace.isEnabled(Trace_Info)) {
        CGDrawObject **objects = &m_owner->m_queue->m_objects.at(m_owner->m_queue->m_used.m_count);
        for (int i = 0; i < m_owner->m_queue->m_count; i++) {
            if (objects[i]) {
                const CGDrawTile *tiles = m_owner->m_queue->m_tiles;
                const CGDrawTile &tile = *reinterpret_cast<const CGDrawTile *>(i * sizeof(CGDrawTile) + reinterpret_cast<unsigned>(tiles));
                trace.info(s_renderTile, i, tile.m_context, tile.m_isValid, tile.m_key, tile.m_content->isOutdated());
            } else {
                trace.info(s_missingTile, i);
            }
        }
    }
    int count;
    CGDrawRequest **stored = requests(count);
    CGDrawRequest **drawn = m_owner->m_pool->prepare(stored, count);
    if (m_owner->m_hasStreets)
        drawStreets(reinterpret_cast<CGDrawTileRequest *const *>(drawn), count);
    if (m_owner->m_hasTargets)
        m_owner->m_nameOwner->m_names.setTargets(m_owner->m_targets);
    if (m_owner->m_pool->canPreload()) {
        CGDrawRequestList ready;
        CGDrawRequestList pending;
        CGDrawRequestList visible;
        int isReady = 0;
        if (!checkTilesReadyToRender(ready, pending, drawn, count) || m_owner->m_isForced)
            isReady = 1;
        {
            CGDrawScreenPoint corners[4] = {
                m_owner->m_corners.at(0).m_position, m_owner->m_corners.at(1).m_position,
                m_owner->m_corners.at(2).m_position, m_owner->m_corners.at(3).m_position
            };
            for (int i = 0; i < pending.count(); i++) {
                if (pending.at(i)->isFixed() || isAreaIntersecting(corners, pending.at(i)->m_content->m_area))
                    visible.append(pending.at(i));
            }
        }
        if (isReady) {
            m_owner->m_pool->filterVisible(visible, m_owner, 1);
            for (int i = 0; i < visible.count(); i++)
                ready.append(visible.at(i));
            if (trace.isEnabled(Trace_Info)) {
                for (int i = 0; i < ready.count(); i++) {
                    if (!ready.at(i)->isReady(m_owner->m_loadScale))
                        trace.error(s_notReady, ready.at(i)->m_content->id(), ready.at(i)->m_content->m_segment);
                }
            }
        } else {
            m_owner->m_pool->filterVisible(visible, m_owner, 0);
        }
        trace.info(s_ready, ready.count(), count, isReady);
        if (!ready.count())
            m_owner->m_pool->render(drawn, count, m_owner, 0, m_owner->m_frame, m_owner);
        else {
            CGDrawRequest **first = &ready.at(0);
            m_owner->m_pool->render(first, ready.m_count, m_owner, 0, m_owner->m_frame, m_owner);
        }
    } else {
        m_owner->m_pool->render(drawn, count, m_owner, 0, m_owner->m_frame, m_owner);
    }
    m_owner->m_pool->clear(CGNameColor(1.0f, 0.0f, 0.0f, 1.0f));
    int frame;
    int updateFrequency = m_owner->m_pool->updateFrequency(frame);
    trace.info(s_send, updateFrequency);
    sendUpdateComplete(CGDrawJobFinishedInfo(m_owner->m_524, updateFrequency, 0, frame));
    if (stored != drawn)
        delete[] drawn;
    return 1;
}
