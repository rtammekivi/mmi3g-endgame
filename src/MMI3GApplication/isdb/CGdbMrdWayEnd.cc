/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerD2Ev=0x08cc48ec __movstrSI12_i4=0x0804d180 _ZN19CGdbRawRoutePointerC1Ev=0x08c90248 */
#include "CGdb.h"
#include "CGdbMrdTrip.h"
#include "CGdbMrdWay.h"
#include "CGdbRouteAdministration.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceEndProcess __asm__("d_09823b50");
extern const char s_false[] __asm__("s_098235e4");
extern const char s_defaultCaseInSwitch[] __asm__("s_098235ec");
extern const char s_rawRoutePointerNull[] __asm__("s_09823750");

static inline int isActive(unsigned short flags) { return flags >> 7 & 1; }

unsigned CGdbMrdWay::EndProcess(int &processed)
{
    CGnTraceScope trace(&traceEndProcess);
    switch (m_state) {
    case StateIdle:
    case StateBegin:
        m_state = StateReady;
        processed = false;
        return 0;
    case StateProcessed:
        m_routeType = ((CGdbMrdTrip *)m_trip.m_object)->m_currentWay + 1;
        if (m_rawRoute.isValid()) {
            m_rawRoute->m_data.m_state = m_80;
            if (!(m_change.m_flags & 72))
                m_rawRoute->m_data.m_0 = m_72;
            m_rawRoute->m_data.m_12 = m_index;
            m_rawRoute->m_data.m_13 = m_routeType;
            m_rawRoute->m_data.setDestination(m_new.m_destinationIndex, m_new.m_destinationId, (const TGdbRoutePoint &)m_new.m_destinationX);
            m_rawRoute->m_data.set24(isActive(m_86) || isActive(m_84));
            m_administration->ProcessRoute(m_identifier, 0);
        }
        m_change.m_flags &= ~48;
        m_state = StateReady;
        processed = true;
        return 0;
    case StateSubtree:
        if (m_new.m_rawRoute.isValid()) {
            CGdbRawRoute *route = 0;
            int keptAmount;
            if (m_rawRoute.isValid()) {
                keptAmount = m_rawRoute->m_data.getVectorAmount();
                int length = m_new.m_length ? m_new.m_length + 1 : 0;
                if (keptAmount > length)
                    keptAmount = length;
                if (m_gdb)
                    route = CGdbRawRoute::create(keptAmount + m_new.m_rawRoute->m_data.getVectorAmount(), m_gdb);
            } else {
                keptAmount = 0;
                if (m_gdb)
                    route = CGdbRawRoute::create(m_new.m_rawRoute->m_data.getVectorAmount(), m_gdb);
            }
            if (route) {
                int index = m_new.m_rawRoute->m_data.getVectorAmount() - 1;
                const TGdbRawRouteVector *vector = &m_new.m_rawRoute->m_data.getVector(index);
                for (; index >= 0; index--, vector--)
                    route->m_data.addVector(*vector);
                if (m_rawRoute.isValid()) {
                    vector = &m_rawRoute->m_data.getVector(m_rawRoute->m_data.getVectorAmount() - keptAmount);
                    for (index = 0; index < keptAmount; index++, vector++)
                        route->m_data.addVector(*vector);
                }
                route->m_data.setState(m_80);
                route->m_data.setId(m_72);
                route->m_data.setWayIndex(m_index);
                route->m_data.setRouteType(m_routeType);
                route->m_data.set24(isActive(m_86) || isActive(m_84));
                route->m_data.setStart(m_new.m_startIndex, (const TGdbRoutePoint &)m_new.m_startX);
                route->m_data.setEntry((const TGdbRoutePoint &)m_new.m_entryX);
                route->m_data.setDestination(m_new.m_destinationIndex, m_new.m_destinationId, (const TGdbRoutePoint &)m_new.m_destinationX);
                route->m_data.setExit((const TGdbRoutePoint &)m_new.m_exitX);
                m_rawRoute.set(route);
                m_administration->ProcessRoute(m_identifier, 0);
            } else {
                GN_ASSERT(&traceEndProcess, GnError, 984, s_false, (s_rawRoutePointerNull));
            }
        } else {
            GN_ASSERT(&traceEndProcess, GnError, 989, s_false, (s_rawRoutePointerNull));
        }
        m_new.m_rawRoute = CGdbRawRoutePointer();
        m_change.m_flags &= ~72;
        m_state = StateReady;
        processed = true;
        return 0;
    default:
        GN_ASSERT(&traceEndProcess, GnWarning, 1007, s_false, (s_defaultCaseInSwitch));
        return 0x80000000;
    }
}
