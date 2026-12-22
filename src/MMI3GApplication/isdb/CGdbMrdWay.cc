/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerD2Ev=0x08cc48ec strcpy=0x08048cd0 _ZN13CGdbMrdObjectC2EhP22CHeapObjectBasePointer=0x08cbef74 _ZN10CGdbMrdWayC1EP23CGdbRouteAdministration=0x08cbdee8 _ZTV10CGdbMrdWay=0x098234a4 _ZN19CGdbRawRoutePointerC1Ev=0x08c90248 */
#include "CGdbMrdWay.h"
#include "CGdb.h"
#include "CGdbMrdTrip.h"
#include "CGdbRouteAdministration.h"
#include "CGnTrace.h"

extern "C" char *strcpy(char *target, const char *source);

extern const CGnTraceContext traceAbortProcess __asm__("d_09823b44");
extern const CGnTraceContext traceCreate __asm__("d_09823b68");
extern const char s_mrdWay[] __asm__("s_098239d4");
extern const char s_false[] __asm__("s_098235e4");
extern const char s_defaultCaseInSwitch[] __asm__("s_098235ec");
extern const char s_tripPointerIsNotNull[] __asm__("s_09823aa4");
extern const char s_tripNodeNotExistent[] __asm__("s_09823abc");
extern const char s_equalNavIds[] __asm__("s_09823ad4");
extern const char s_creatingNodeSNavIdDoesNot[] __asm__("s_09823ae0");

CGdbMrdWay::CGdbMrdWay(CGdbRouteAdministration *administration)
    : CGdbMrdObject(31, 0), m_administration(administration), m_72(0), m_76(0), m_80(0), m_84(0), m_86(0), m_routeType(0)
{
}

void CGdbMrdWay::getDescription(char *description)
{
    CGnTraceNull trace;
    if (description)
        strcpy(description, s_mrdWay);
}

unsigned CGdbMrdWay::AbortProcess()
{
    CGnTraceScope trace(&traceAbortProcess);
    switch (m_state) {
    case StateIdle:
    case StateBegin: {
        TIsGdbMrdChange change;
        change.m_flags = 8;
        change.m_offset = 0;
        m_trip->AddChange(change);
        m_change.m_flags |= 32;
        m_state = StateReady;
        return 0;
    }
    case StateSubtree:
        m_new.m_rawRoute = CGdbRawRoutePointer();
        m_change.m_offset = 0;
        m_change.m_flags |= 40;
        m_state = StateReady;
        return 0;
    case StateReady:
        return 0;
    default:
        GN_ASSERT(&traceAbortProcess, GnWarning, 842, s_false, (s_defaultCaseInSwitch));
        return 0x80000000;
    }
}

unsigned CGdbMrdWay::GetRawRoute(CGdbRawRoutePointer &rawRoute)
{
    CGnTraceNull trace;
    rawRoute = m_rawRoute;
    return 0;
}

void CGdbMrdWay::Create(const CRouteIdentifier &identifier, const CGdbMrdObjectPointer &trip, CGdb &gdb,
                        CGdbRouteAdministration &administration, CGdbMrdObjectPointer &wayPointer)
{
    CGnTraceScope trace(&traceCreate);
    wayPointer.clear();
    if (!trip.m_object) {
        GN_ASSERT(&traceCreate, GnError, 275, s_tripPointerIsNotNull, (s_tripNodeNotExistent));
        return;
    }
    if (!identifier.equalNavIds(trip->m_identifier)) {
        GN_ASSERT(&traceCreate, GnError, 285, s_equalNavIds,
                  (s_creatingNodeSNavIdDoesNot, identifier.getNavId(), trip->m_identifier.getNavId()));
        return;
    }
    CGdbMrdWay *way = new (gdb.getManagement(), 0) CGdbMrdWay(&administration);
    if (!way)
        return;
    CGdbRawRoute *rawRoute = CGdbRawRoute::create(1, &gdb);
    if (!rawRoute) {
        way->release();
        return;
    }
    way->m_gdb = &gdb;
    way->m_identifier = identifier;
    way->m_trip = trip;
    way->m_rawRoute.set(rawRoute);
    wayPointer.set(way);
}
