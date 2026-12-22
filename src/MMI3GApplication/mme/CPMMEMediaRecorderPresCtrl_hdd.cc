/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CRecorderJobC1Ev=0x0918ecf4 _ZN12CRecorderJobD1Ev=0x0918ed40 */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceHddNotification __asm__("d_09cf7ef4");
extern const char msgNotification[] __asm__("s_095e98dc");
extern const char msgPartitionInfo[] __asm__("s_095e98f4");
extern const char msgSpaceInfo[] __asm__("s_095e992c");
extern const char msgUnexpectedPartitions[] __asm__("s_095e9970");
extern const char msgPartitionInfoFailed[] __asm__("s_095e99a8");
extern const char msgRemountPartition[] __asm__("s_095e99cc");
extern const char msgMountMode[] __asm__("s_095e9a08");
extern const char msgRemountFailed[] __asm__("s_095e9a20");
extern const char msgUnknownEvent[] __asm__("s_095e9a48");

enum { UPD_ID_responsePartitionInfo = 0x80000003, UPD_ID_responseRemountPartition = 0x80000010 };
enum { MODEL_VALID = 2 };
enum { HDD_RESULT_OK = 0 };
enum { MOUNT_READ_WRITE = 1 };

void CPMMEMediaRecorderPresCtrl::onHddNotification(const SMediaStoreEvent &event)
{
    CHBTrace trace(&traceHddNotification);
    trace.info(msgNotification);
    switch (event.id) {
    case UPD_ID_responsePartitionInfo: {
        trace.info(msgPartitionInfo);
        const int &resultState = m_hdd->resultState;
        const int &result = m_hdd->result;
        if (resultState == MODEL_VALID && result == HDD_RESULT_OK) {
            const int &partitionsState = m_hdd->partitionsState;
            const CPartitionList &partitions = m_hdd->partitions;
            if (partitionsState == MODEL_VALID && partitions.size() == 1) {
                const SPartitionInfo &partition = partitions[0];
                m_freeSpace = partition.freeBlocks * partition.blockSize;
                m_estimatedSpace = m_freeSpace;
                if (m_requests.isSpaceRequested()) {
                    CRecorderJob job;
                    job.totalSpace = partition.usedBlocks * partition.blockSize + m_freeSpace;
                    job.freeSpace = m_freeSpace;
                    job.m_16 = m_job.m_16;
                    job.m_20 = m_job.m_20;
                    updateSpace(job);
                } else {
                    m_job.totalSpace = partition.usedBlocks * partition.blockSize + m_freeSpace;
                    m_job.freeSpace = m_freeSpace;
                    m_requests.requestSpace();
                }
                if (m_requests.isCapacityRequested()) {
                    responseFreeSpace(0, (long long)m_freeSpace, 0);
                    m_requests.clearCapacityRequest();
                }
                trace.info(msgSpaceInfo, partition.blockSize * partition.usedBlocks, m_freeSpace, partition.blockSize);
            } else {
                trace.error(msgUnexpectedPartitions, partitions.size());
            }
        } else {
            trace.error(msgPartitionInfoFailed);
        }
        break;
    }
    case UPD_ID_responseRemountPartition: {
        trace.info(msgRemountPartition);
        int resultState = m_hdd->resultState;
        const int &result = m_hdd->result;
        if (resultState == MODEL_VALID && result == HDD_RESULT_OK) {
            const int &mountMode = m_hdd->mountMode;
            int mountModeState = m_hdd->mountModeState;
            trace.info(msgMountMode, mountMode);
            if (mountModeState == MODEL_VALID && mountMode == MOUNT_READ_WRITE) {
                if (m_progress.importPending == 1) {
                    m_progress.importPending = 0;
                    importNext();
                }
                if (m_progress.deletePending == 1) {
                    m_progress.deletePending = 0;
                    continueDeleting();
                }
            }
        } else {
            trace.error(msgRemountFailed);
        }
        break;
    }
    default: {
        const unsigned &id = event.id;
        trace.warning(msgUnknownEvent, id);
        break;
    }
    }
}
