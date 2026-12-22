/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CHddMgrRequesterC1ERKii=0x08533930 _ZN10CHddMgrJobC1ERK16CHddMgrRequesteriPK9CHBStringii=0x08533ad4 _ZN12CHddSmartLogC1Ev=0x08539984 _ZN12CHddSmartLogD1Ev=0x085399a8 _ZN16CHddPathStrategyC1Ei=0x08532888 _ZN16CHddPathStrategyD1Ev=0x0852c198 _ZN17CHddPartitionInfoC1Ei=0x085329b0 _ZN17CHddPartitionInfoD1Ev=0x0852c1f0 */
#include "CHddMgrInt.h"

void CHddMgrInt::requestCheckDisk(const int &mode)
{
    if (m_connected == 0) {
        responseCheckDisk(HDDMGR_FAILED, HDDMGR_NOT_READY);
        updateDiskCheck(0, HDDMGR_NOT_READY);
    } else {
        int id = getJob();
        CHddMgrRequester requester(HDDMGR_CLIENT_PROXY, id);
        CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_CHECK_DISK, 0, mode, 0);
        m_access->addJob(job);
    }
}

void CHddMgrInt::requestSmartThresholds()
{
    if (m_connected == 0) {
        responseSmartThresholds(CHddSmartLog(), HDDMGR_NOT_READY);
    } else {
        int id = getJob();
        CHddMgrRequester requester(HDDMGR_CLIENT_PROXY, id);
        CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_READ_SMART_THRESHOLDS, 0, 0, 0);
        m_access->addJob(job);
    }
}

void CHddMgrInt::requestSmartData()
{
    if (m_connected == 0) {
        responseSmartData(CHddSmartLog(), HDDMGR_NOT_READY);
    } else {
        int id = getJob();
        CHddMgrRequester requester(HDDMGR_CLIENT_PROXY, id);
        CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_READ_SMART_DATA, 0, 0, 0);
        m_access->addJob(job);
    }
}

void CHddMgrInt::requestSmartLog(const int &sector)
{
    if (m_connected == 0) {
        responseSmartLog(CHddSmartLog(), HDDMGR_NOT_READY);
    } else {
        int id = getJob();
        CHddMgrRequester requester(HDDMGR_CLIENT_PROXY, id);
        CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_READ_SMART_LOG, 0, sector, 0);
        m_access->addJob(job);
    }
}

void CHddMgrInt::requestRemountPartition(const int &mode, const CHBString &path, const CHBString &partition)
{
    if (m_connected == 0) {
        responseRemountPartition(mode, partition, HDDMGR_NOT_READY);
    } else {
        int id = getJob();
        CHddMgrRequester requester(HDDMGR_CLIENT_PROXY, id);
        CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_REMOUNT_PARTITION, &path, mode, 0);
        m_access->addJob(job);
    }
}

void CHddMgrInt::requestGetMountMode(const CHBString &path)
{
    if (m_connected == 0) {
        responseGetMountMode(0, 0, HDDMGR_NOT_READY);
    } else {
        int id = getJob();
        CHddMgrRequester requester(HDDMGR_CLIENT_PROXY, id);
        CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_GET_MOUNT_MODE, &path, 0, 0);
        m_access->addJob(job);
    }
}

void CHddMgrInt::requestGetStrategy(const CHBString &path)
{
    if (m_connected == 0) {
        CHddPathStrategy strategy(0);
        responseGetStrategy(strategy, HDDMGR_NOT_READY);
    } else {
        int id = getJob();
        CHddMgrRequester requester(HDDMGR_CLIENT_PROXY, id);
        CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_GET_STRATEGY, &path, 0, 0);
        m_access->addJob(job);
    }
}

void CHddMgrInt::requestGetPartitionInfo(const CHBString &path)
{
    if (m_connected == 0) {
        CHddPartitionInfo info(0);
        responseGetPartitionInfo(info, HDDMGR_NOT_READY);
    } else {
        int id = getJob();
        CHddMgrRequester requester(HDDMGR_CLIENT_PROXY, id);
        CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_GET_PARTITION_INFO, &path, 0, 0);
        m_access->addJob(job);
    }
}
