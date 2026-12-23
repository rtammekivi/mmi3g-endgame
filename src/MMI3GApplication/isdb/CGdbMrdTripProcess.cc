/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec */
#include "CGdbMrdTrip.h"
#include "CGdbMrdWay.h"
#include "TGdbMrdInformation.h"
#include "CGdb.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceProcess __asm__("d_09826e1c");
extern const char s_informationIndex256[] __asm__("s_09826c78");
extern const char s_indexOverflowLu[] __asm__("s_09826c90");
extern const char s_wayPointerIsNullAtDestroy[] __asm__("s_09826ca4");
extern const char s_false[] __asm__("s_098268b4");
extern const char s_identifierMask[] __asm__("s_09826cc4");
extern const char s_wayPointerIsNullAtSearch[] __asm__("s_09826cfc");
extern const char s_informationIndexIsNotWayLimit[] __asm__("s_09826d1c");
extern const char s_tooManyWays[] __asm__("s_09826d40");
extern const char s_wayCreateFailed[] __asm__("s_09826d68");
extern const char s_newIndexIsNotWayLimit[] __asm__("s_09826d84");
extern const char s_defaultCaseInSwitch[] __asm__("s_098268bc");

unsigned CGdbMrdTrip::Process(TGdbMrdInformation &information, CGdbRouteAdministration &administration)
{
    CGnTraceScope trace(&traceProcess);
    switch (m_state) {
    case StateIdle:
    case StateBegin:
        if (information.hasIndex()) {
            if (information.m_index >= 256)
                GN_ASSERT(&traceProcess, GnError, 430, s_informationIndex256, (s_indexOverflowLu, information.m_index));
            m_index = information.m_index;
        }
        if (information.hasOffset()) {
            if (!m_wayAmount)
                m_change.m_flags |= 72;
        } else {
            while (m_wayAmount) {
                if (m_ways[m_wayAmount - 1].isValid())
                    m_ways[m_wayAmount - 1]->Destroy();
                else
                    GN_TRACE(&traceProcess, GnError, (s_wayPointerIsNullAtDestroy, m_wayAmount - 1));
                m_ways[--m_wayAmount] = CGdbMrdObjectPointer();
            }
            m_currentWay = -1;
            m_change.m_flags &= ~72;
        }
        m_state = StateProcessed;
        return 0;
    case StateSubtree: {
        if (information.hasNoIdentifier()) {
            GN_ASSERT(&traceProcess, GnError, 478, s_false, (s_identifierMask));
            return 0x80000000;
        }
        information.m_mask |= TGdbMrdInformation::MaskIndex;
        for (unsigned index = 0; index < m_wayAmount; index++) {
            if (!m_ways[index].m_object) {
                GN_TRACE(&traceProcess, GnError, (s_wayPointerIsNullAtSearch, index));
            } else {
                const CRouteIdentifier &identifier = m_ways[index]->m_identifier;
                if (information.m_identifier == identifier) {
                    if (information.m_index != (unsigned char)++m_currentWay) {
                        GN_ASSERT(&traceProcess, GnError, 501, s_false, (s_informationIndexIsNotWayLimit));
                        return 0x80000000;
                    }
                    m_ways[index]->Process(information, administration);
                    return 0;
                }
            }
        }
        if (m_wayAmount >= MaximumWayAmount) {
            GN_ASSERT(&traceProcess, GnError, 514, s_false, (s_tooManyWays));
            return 0x80000000;
        }
        if (m_gdb)
            CGdbMrdWay::Create(information.m_identifier, CGdbMrdObjectPointer(this), *m_gdb, administration, m_ways[m_wayAmount]);
        if (!m_ways[m_wayAmount].isValid()) {
            GN_ASSERT(&traceProcess, GnError, 524, s_false, (s_wayCreateFailed));
            return 0x80000000;
        }
        if (information.m_index != (unsigned char)++m_currentWay) {
            GN_ASSERT(&traceProcess, GnError, 533, s_false, (s_newIndexIsNotWayLimit));
            return 0x80000000;
        }
        m_ways[m_wayAmount]->Process(information, administration);
        m_wayAmount++;
        return 0;
    }
    default:
        GN_ASSERT(&traceProcess, GnWarning, 550, s_false, (s_defaultCaseInSwitch));
        return 0x80000000;
    }
}
