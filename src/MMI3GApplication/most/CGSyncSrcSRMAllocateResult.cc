/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSyncSrcSRM.h"

extern const char moreChannelsText[] __asm__("d_0997de80");
extern const char allocatedText[] __asm__("d_0997defc");
extern const char deallocateText[] __asm__("d_0997df3c");
extern const char allocErrorText[] __asm__("d_0997dfac");
extern const char notifyText[] __asm__("d_0997dff0");
extern const char readyText[] __asm__("d_0997e034");
extern const char unexpectedText[] __asm__("d_0997e09c");
extern const char notFoundText[] __asm__("d_0997e0e0");
extern const char sizeText[] __asm__("d_0997e158");
extern const char entryText[] __asm__("d_0997e1a0");

unsigned long long sourceKey(unsigned char block, int instance, int address, unsigned char source) __asm__("FUN_0903396c");

void CGSyncSrcSRM::allocateResult(int address, unsigned block, int instance, unsigned char source, const CChannelList &channels, unsigned char delay, int success)
{
    CHBTrace trace(&syncSourceInfo);
    unsigned char netType = block;
    int index = m_80.indexOf(sourceKey(netType, instance, address, source));
    if (index != -1) {
        CSyncSource *entry = m_80.at(index).m_source;
        if ((entry->m_28 || (hbAssertFailed(959, syncSourceFile), 0)) && (!entry->m_32 || (hbAssertFailed(959, syncSourceFile), 0))) {
            if (success) {
                int valid = areChannelsFree((unsigned char)(entry->m_36->device() >> 12), channels);
                if (entry->m_36) {
                    if (!valid) {
                        m_124->allocationFailed(entry->m_36->device(), (unsigned)address >> 8, address, source);
                    } else {
                        valid = areChannelsUnique(channels);
                        if (valid)
                            valid = isAllocValid(channels);
                    }
                }
                if (channels.count() > entry->m_24) {
                    trace.warning(moreChannelsText, entry->m_0, entry->m_2, channels.count(), entry->m_24);
                    entry->m_24 = channels.count();
                }
                entry->m_40.resize(channels.count(), 0);
                for (int i = 0; i < channels.count(); i++) {
                    entry->m_40.at(i) = channels[i];
                    trace.info(allocatedText, channels[i]);
                }
                for (int i = 0; i != entry->m_4.count(); i++) {
                    CSyncJob *job = entry->m_4.at(i);
                    if (job->sink()->state() != 0x8000)
                        hbAssertFailed(1023, syncSourceFile);
                    CSyncSink *sink = job->sink();
                    sink->setChannels(entry->m_40);
                    sink->setDelay(delay);
                    if (job->state() == 8 || job->state() == 9) {
                        trace.info(deallocateText);
                        allocated(job, 5);
                    } else if (valid) {
                        allocated(job, 0);
                    } else {
                        allocated(job, 1);
                    }
                }
                if (entry->m_36)
                    m_124->allocationDone(entry->m_36->device(), entry->m_0 >> 8, entry->m_0, entry->m_2, channels);
            } else {
                trace.warning(allocErrorText, entry->m_0, entry->m_2);
                for (int i = 0; i < entry->m_4.count(); i++) {
                    CSyncJob *job = entry->m_4.at(i);
                    if (job) {
                        trace.info(notifyText, job->id());
                        if (job->state() == 8) {
                            trace.info(readyText);
                            allocated(job, 5);
                        } else {
                            allocated(job, 2);
                        }
                    }
                }
                entry->m_4.resize(0, 0);
            }
        } else {
            trace.warning(unexpectedText, address, source);
        }
        entry->m_28 = 0;
    } else {
        trace.warning(notFoundText, netType, instance, address, source);
        trace.warning(sizeText, m_80.count());
        for (int i = 0; i < m_80.count(); i++) {
            unsigned long long key = m_80[i].m_key;
            unsigned char entrySource = key;
            unsigned short entryAddress = key >> 16;
            unsigned char entryInstance = key >> 32;
            unsigned char entryBlock = key >> 40;
            trace.warning(entryText, i, entryBlock, entryInstance, entryAddress, entrySource);
        }
    }
}
