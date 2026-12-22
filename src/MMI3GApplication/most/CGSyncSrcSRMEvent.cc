/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CGSyncSrcSRM.h"

extern const char eventText[] __asm__("d_0997db88");
extern const char deallocateName[] __asm__("d_0997dbc0");
extern const char jobText[] __asm__("d_0997dbc8");
extern const char labelSizeText[] __asm__("d_0997dbec");
extern const char labelMismatchText[] __asm__("d_0997dc30");
extern const char statusText[] __asm__("d_0997dc64");
extern const char noStateText[] __asm__("d_0997dc94");
extern const char jobNotFoundText[] __asm__("d_0997dcc4");
extern const char labelText[] __asm__("d_0997dd04");

void CGSyncSrcSRM::processEv(const CSyncRoutingEvent &event)
{
    CHBTrace trace(&syncSourceInfo);
    trace.info(eventText, event.m_28, event.m_24);
    if (m_116 && event.m_28 == 0x80000000 && event.m_24 == 512) {
        int nameState = m_116->m_nameState;
        const CHBString &name = m_116->m_name;
        if (nameState == 2 && name == CHBString(deallocateName)) {
            if (m_136.count() > 0) {
                CSyncJob *job = m_136.at(0);
                m_136.remove(0, 0);
                if (job) {
                    trace.info(jobText, job->id());
                    if (job->source()->state() != 0x8000)
                        hbAssertFailed(1483, syncSourceFile);
                    unsigned long long key = job->source()->key();
                    int index = m_80.indexOf(key);
                    if (index != -1) {
                        CSyncSource *entry = m_80.at(index).m_source;
                        int labelState = m_116->m_labelState;
                        const CSyncLabel &label = m_116->m_label;
                        if (labelState != 2 || label.size() != 1)
                            trace.warning(labelSizeText, label.size(), labelState);
                        else if (entry->m_40.at(0) != label.data()[0])
                            trace.error(labelMismatchText, entry->m_40.at(0), label.data()[0]);
                        int statusState = m_116->m_statusState;
                        const int &value = m_116->m_status;
                        int status = value;
                        if (statusState == 2) {
                            if (status) {
                                trace.error(statusText, status);
                            } else {
                                if (entry->m_40.count() <= 8) {
                                    entry->m_4.append((CSyncJob *)job);
                                    if (!entry->m_26)
                                        entry->m_40.resize(0, 0);
                                    deallocated(job, 0);
                                    entry->m_32 = 0;
                                    entry->m_56 = 0;
                                } else {
                                    m_136.insert(0, 1, (CSyncJob *)job);
                                    entry->m_40.remove(0, 7);
                                }
                            }
                        } else {
                            trace.error(noStateText);
                        }
                    } else {
                        trace.error(jobNotFoundText, job->id());
                    }
                }
            }
            if (m_136.count() > 0) {
                CSyncJob *job = m_136.at(0);
                if (job) {
                    trace.info(jobText, job->id());
                    if (job->source()->state() != 0x8000)
                        hbAssertFailed(1588, syncSourceFile);
                    unsigned long long key = job->source()->key();
                    int index = m_80.indexOf(key);
                    if (index != -1) {
                        CSyncSource *entry = m_80.at(index).m_source;
                        if (entry->m_40.count() > 0) {
                            CMostPayload label;
                            label.add(entry->m_40.at(0));
                            trace.info(labelText, entry->m_40.at(0));
                            if (m_116)
                                m_116->connect(this, deallocateName, label, CMostPayload());
                        }
                    }
                }
            }
        }
    }
}
