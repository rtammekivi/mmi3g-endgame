/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN13CGArrayReaderC1EPKvj=0x08d2f8f0 _ZN20CG3dJVSegmentFactoryC1Ev=0x080c58a0 _Znwj=0x0807e738 _ZN20CGMapJVIntersectionsC2Ev=0x08d55f58 _ZN9CHBClientC2Ev=0x08108aec _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN22CGMapSymbolicJVStyleDBC1EP18CGMapStyleProviderPKci=0x080bfea8 _ZN20CGManeuverAppearanceC1Ev=0x08340e70 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN11CG3dJVSceneC1Ev=0x080bee64 _ZN7CHBListI11CGMapJVSignEC1Ev=0x08d2fbcc _ZN14CGManeuverTileC1Ev=0x08d57c94 _ZN10CGManeuverC1Ev=0x08d572c4 _ZN14CGManeuverPathC1Ev=0x08d5641c _ZN12CGeoPositionC1ERKiS1_=0x080c0750 _ZN18CG3dJVSymbolicTurnC1Ev=0x080c33bc _ZN11CGMapJVViewC1EP19CGMapJVConfiguratorP21CGMapJVStatusListener=0x080c13ec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZTV11CGMapJVView=0x093e13ec _ZN11CGMapJVViewD1Ev=0x080c1290 _ZN11CGMapJVViewD0Ev=0x080c1118 _ZN20CGManeuverAppearanceD1Ev=0x08052a70 _ZN7CHBListI11CGMapJVSignED1Ev=0x080c0930 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN22CGMapSymbolicJVStyleDBD1Ev=0x080bef94 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN9CHBClientD2Ev=0x08108b10 _ZN12CGeoPositionD1Ev=0x0834043a _ZN14CGManeuverTileD1Ev=0x08d57d54 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGArrayReader.h"
#include "CGMapJVView.h"
#include "CHBTrace.h"
#include "CG3dJVSegmentFactory.h"
#include "CG3dJVSymbolicTurn.h"

void *getProxy(const char *name) __asm__("FUN_08105b50");
bool findNextIntersection(CGIZManeuverArray *requests, const CGManeuverTile *tiles, int amount, const int *left,
                          const int *top, const int *right, const int *bottom, unsigned short *maneuver,
                          unsigned char *combination, CGManeuverPath *path, int distance) __asm__("FUN_08d56b3c");

extern const CHBTraceInfo traceRequestNextIntersection __asm__("d_09a6c670");
extern const CHBTraceInfo traceSelectDisplayManeuver __asm__("d_09a6c694");
extern CGMapJVView *mapJVView __asm__("d_09a31900");
extern const char s_navigation[] __asm__("s_093e1500");
extern const char s_requestNext[] __asm__("s_093e14b0");
extern const char s_requestPoints[] __asm__("s_093e14d8");
extern const char s_maneuver[] __asm__("s_093e14f4");
extern const char d_followTile[] __asm__("d_093e1418");
extern const CHBTraceInfo traceProcessEventForTimer __asm__("d_09a6c6a0");

int CGManeuverTile::hasHighway() const
{
    return isHighwayAt(0) || isHighwayAt(1);
}

CGMapJVView::CGMapJVView(CGMapJVConfigurator *configurator, CGMapJVStatusListener *listener)
    : m_navigation((CSGNavClientBaseBroker *)getProxy(s_navigation)), m_renderer(configurator->createRenderer(listener)),
      m_panel(configurator->createPanel()), m_styles(configurator->getStyleProvider(), configurator->getStyleName(), 0),
      m_listener(listener), m_2188(0), m_timer(view()), m_demoIndex(-1), m_maneuver(0)
{
    mapJVView = this;
    if (m_navigation) {
        m_navigation->request(0xc0000024, this);
        m_navigation->request(34, this);
        m_navigation->request(0xc0000003, this);
        m_navigation->request(0xc0000001, this);
        m_navigation->request(0xc0000002, this);
        m_navigation->request(0xc0000014, this);
        m_navigation->request(0xc0000045, this);
    }
    CGManeuverTile tile;
    CGArrayReader reader(d_followTile, 128);
    CGManeuver maneuver;
    maneuver.m_id = FollowManeuver;
    maneuver.m_flags = maneuver.m_flags & ~7 | CGManeuver::Roundabout;
    tile.load(reader, &maneuver, 1, 0);
    CG3dJVSegmentFactory factory;
    m_tileScene.m_isValid = factory.create(&tile, FollowManeuver, &m_tileScene, &m_styles);
}

CGMapJVView::~CGMapJVView()
{
    if (m_navigation) {
        m_navigation->cancel(0xc0000024, this);
        m_navigation->cancel(34, this);
        m_navigation->cancel(0xc0000003, this);
        m_navigation->cancel(0xc0000001, this);
        m_navigation->cancel(0xc0000002, this);
        m_navigation->cancel(0xc0000014, this);
        m_navigation->cancel(0xc0000045, this);
    }
    delete m_renderer;
    m_renderer = 0;
}

void CGMapJVView::processEvent(CHBTimerEvent *event)
{
    CHBTrace trace(&traceProcessEventForTimer);
    if (m_timer == *event->m_timer)
        requestNextIntersection(&m_timer);
}

void CGMapJVView::requestNextIntersection(CHBTimer *timer)
{
    CHBTrace trace(&traceRequestNextIntersection);
    int tile;
    for (tile = TileAmount;;) {
        if (--tile < 0)
            break;
        if (!m_tiles[tile].m_isLoaded)
            break;
    }
    if ((m_navigation != 0 && tile >= 0) != 0) {
        unsigned char combination;
        CGIntersectionId intersection;
        CGManeuverPath path;
        int top;
        int right;
        int bottom;
        int left;
        if (findNextIntersection(&m_requests, m_tiles, TileAmount, &left, &top, &right, &bottom, &intersection.m_maneuver,
                                 &combination, &path, 500)) {
            trace.info(s_requestNext, intersection.m_maneuver, combination);
            m_positions[0] = CGeoPosition(left, right);
            m_positions[1] = CGeoPosition(top, right);
            m_positions[2] = CGeoPosition(top, bottom);
            m_positions[3] = CGeoPosition(left, bottom);
            m_combination = combination;
            for (signed char i = 3; i >= 0; i--)
                trace.info(s_requestPoints, i, m_positions[i].latitude(), m_positions[i].longitude());
            m_navigation->requestIntersection(this, intersection.m_maneuver, combination, 0, 0, &m_positions[0], &m_positions[1],
                                              &m_positions[2], &m_positions[3]);
            timer->start(2000, 1);
        }
    }
}

void CGMapJVView::selectManeuver(unsigned short maneuver)
{
    CHBTrace trace(&traceSelectDisplayManeuver);
    trace.info(s_maneuver, maneuver);
    selectSign(maneuver);
    if (m_maneuver != maneuver) {
        m_maneuver = maneuver;
        const unsigned char id = maneuver;
        int scene;
        for (scene = SceneAmount - 1; scene >= 0; scene--) {
            if (m_scenes[scene].hasManeuver(id))
                break;
        }
        int tile;
        for (tile = TileAmount;;) {
        if (--tile < 0)
            break;
            if (m_tiles[tile].hasManeuver(m_maneuver))
                break;
        }
        if (m_renderer) {
            if (m_maneuver == FollowManeuver) {
                m_renderer->setTile(&m_tileScene, 0, m_maneuver);
            } else if ((unsigned short)(m_maneuver + 3) <= 1) {
                m_demoScene.clear();
                CG3dJVSymbolicTurn *turn = new CG3dJVSymbolicTurn;
                if (turn) {
                    turn->calculate(m_maneuver == RightTurn, &m_styles);
                    m_demoScene.add(turn);
                    m_demoScene.m_type = CGManeuverSymbol::Turn;
                    turn->addTo(&m_demoScene.m_drawList);
                }
                m_renderer->setTile(&m_demoScene, 0, m_maneuver);
            } else if ((scene >= 0 && tile >= 0) != 0) {
                m_renderer->setTile(&m_scenes[scene], &m_tiles[tile], m_maneuver);
            } else {
                m_renderer->setTile(0, 0, m_maneuver);
            }
        }
    }
    m_listener->setActualManeuverID(m_maneuver);
}
