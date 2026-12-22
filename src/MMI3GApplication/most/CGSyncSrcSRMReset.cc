/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSyncSrcSRM.h"

extern const char resetText[] __asm__("d_0997d9c8");
extern const char resetTableText[] __asm__("d_0997d9f4");
extern const char quantityText[] __asm__("d_0997da28");
extern const char newQuantityText[] __asm__("d_0997da50");
extern const char notVerifiedText[] __asm__("d_0997daac");

unsigned jobCount(CSyncJobTable *jobs) __asm__("FUN_09043b86");
void clearJobs(CSyncJobTable *jobs) __asm__("FUN_09043b78");

int CGSyncSrcSRM::descriptorState(CSyncSourceResourceDescriptor *descriptor)
{
    int state = 0x8004;
    CSyncDevice *device = m_112->find((unsigned short)(descriptor->key() >> 16));
    if (device && !descriptor->invalid()) {
        unsigned short address = m_120;
        if (address == (unsigned short)(descriptor->key() >> 16)) {
            if (((unsigned)(descriptor->key() >> 4) & 15) == 10)
                state = 0x8002;
            else if (((unsigned)(descriptor->key() >> 4) & 15) == 11)
                state = 0x8003;
            else
                state = 0x8001;
        } else {
            if ((unsigned char)(device->device() >> 12) == 10)
                state = 0x8002;
            else if ((unsigned char)(device->device() >> 12) == 11)
                state = 0x8003;
            else
                state = 0x8001;
        }
    }
    return state;
}

void CGSyncSrcSRM::handleReset(unsigned address)
{
    CHBTrace trace(&syncSourceInfo);
    trace.info(resetText, address);
    for (int i = 0; i < m_80.count(); i++) {
        CSyncSource *source = m_80.at(i).m_source;
        if (source->m_0 == address) {
            source->m_56 = 1;
            if (jobCount(source->m_20)) {
                resetJobs(source->m_20, 0);
                trace.info(resetTableText, source->m_20);
                clearJobs(source->m_20);
            }
        }
    }
}

void CGSyncSrcSRM::handleQD(unsigned address)
{
    CHBTrace trace(&syncSourceInfo);
    trace.info(quantityText, address);
    for (int i = 0; i < m_80.count(); i++) {
        CSyncSource *source = m_80.at(i).m_source;
        if (source->m_0 == address) {
            if (!source->m_36) {
                source->m_36 = m_112->find(address);
                if (!source->m_36)
                    hbAssertFailed(447, syncSourceFile);
            }
            if (source->m_36->isVerified(source->m_2)) {
                trace.info(newQuantityText, address, source->m_2, jobCount(source->m_20), 0xffff, source->m_36->quantity(source->m_2));
                source->m_24 = source->m_36->quantity(source->m_2);
                resetJobs(source->m_20, 0xffff);
            } else {
                trace.warning(notVerifiedText, source->m_2, address);
                if (source->m_4.count()) {
                    for (int j = 0; j < source->m_4.count(); i++) {
                        CSyncJob *job = source->m_4.at(0);
                        failJob(job, 2);
                    }
                }
            }
        }
    }
}

void CGSyncSrcSRM::handleAllocRes(int address, unsigned char source, const CChannelList &channels, unsigned char delay, int success)
{
    handleExtAllocRes(address, 2, 0, source, channels, delay, success);
}
