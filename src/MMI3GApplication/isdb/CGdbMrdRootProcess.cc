/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec */
#include "CGdbMrdRoot.h"
#include "CGdbMrdTrip.h"
#include "TGdbMrdInformation.h"
#include "CGdb.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceProcess __asm__("d_098241e0");
extern const char s_informationIndex256[] __asm__("s_098240ec");
extern const char s_indexOverflowLu[] __asm__("s_09824104");
extern const char s_false[] __asm__("s_09823e40");
extern const char s_identifierMaskFailed[] __asm__("s_09824118");
extern const char s_tooManyTrips[] __asm__("s_09824154");
extern const char s_tripCreateFailed[] __asm__("s_0982417c");
extern const char s_defaultCaseInSwitch[] __asm__("s_09823eb8");

unsigned CGdbMrdRoot::Process(TGdbMrdInformation &information, CGdbRouteAdministration &administration)
{
    CGnTraceScope trace(&traceProcess);
    switch (m_state) {
    case StateIdle:
    case StateBegin:
        if (information.hasIndex()) {
            if (information.m_index >= 256)
                GN_ASSERT(&traceProcess, GnError, 392, s_informationIndex256, (s_indexOverflowLu, information.m_index));
            m_index = information.m_index;
        }
        if (information.hasOffset()) {
            if (!m_tripAmount)
                m_change.m_flags |= 72;
        } else {
            while (m_tripAmount) {
                m_trips[m_tripAmount - 1]->Destroy();
                m_trips[--m_tripAmount] = CGdbMrdObjectPointer();
            }
            m_change.m_flags &= ~72;
        }
        m_state = StateProcessed;
        return 0;
    case StateSubtree: {
        if (information.hasNoIdentifier()) {
            GN_ASSERT(&traceProcess, GnError, 430, s_false, (s_identifierMaskFailed));
            return 0x80000000;
        }
        information.m_mask |= TGdbMrdInformation::MaskIndex;
        for (unsigned index = 0; index < m_tripAmount; index++) {
            if (information.m_identifier == m_trips[index]->m_identifier) {
                return m_trips[index]->Process(information, administration);
            }
        }
        if (m_tripAmount >= MaximumTripAmount) {
            GN_ASSERT(&traceProcess, GnError, 447, s_false, (s_tooManyTrips));
            return 0x80000000;
        }
        if (m_gdb)
            CGdbMrdTrip::Create(information.m_identifier, CGdbMrdObjectPointer(this), *m_gdb, m_trips[m_tripAmount]);
        if (!m_trips[m_tripAmount].isValid()) {
            GN_ASSERT(&traceProcess, GnError, 457, s_false, (s_tripCreateFailed));
            return 0x80000000;
        }
        m_trips[m_tripAmount]->Process(information, administration);
        m_tripAmount++;
        return 0;
    }
    default:
        GN_ASSERT(&traceProcess, GnWarning, 474, s_false, (s_defaultCaseInSwitch));
        return 0x80000000;
    }
}
