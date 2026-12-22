/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGMmeDevCtrl.h"
#include "CGMmeGlobalImpl.h"

enum { ERROR_MME = 5, ERROR_SYNC = 6 };
enum { REASON_NOT_CONNECTED = 1, REASON_BUSY = 5, REASON_UNKNOWN_SYNC = 6 };
enum { API_BUSY = 10, API_TIMEOUT = 11 };

extern const int noSyncId __asm__("d_094fe014");

void CGMmeGlobalImpl::startDeviceDetection()
{
    if (m_devCtrl->state() == 8) {
        m_devCtrl->restartDeviceDetection();
    } else if (m_api->isConnected()) {
        int error = m_api->startDeviceDetection();
        if (error)
            handleError(error, ERROR_SYNC, 0, 0);
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
    }
}

void CGMmeGlobalImpl::syncFile(const unsigned long long &oldFileId, const unsigned long long &mediaId,
                               const CHBString &filename)
{
    if (m_api->isConnected()) {
        int syncId;
        int error = m_api->syncFile(oldFileId, filename, mediaId, syncId);
        if (!error) {
            m_if.responseSyncFile(syncId);
            if (syncId)
                m_syncIds.append(syncId);
        } else {
            if (error == API_BUSY || error == API_TIMEOUT)
                m_if.notifyError(ERROR_SYNC, REASON_BUSY, 0);
            else
                handleError(error, ERROR_SYNC, 0, 0);
            m_if.responseSyncFile(noSyncId);
        }
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
        m_if.responseSyncFile(noSyncId);
    }
}

void CGMmeGlobalImpl::cancelDirectedSync(const int &syncId)
{
    if (m_api->isConnected()) {
        if (syncId && m_syncIds.indexOf(syncId) != -1) {
            int error = m_api->cancelDirectedSync(syncId);
            if (error) {
                if (error == API_BUSY || error == API_TIMEOUT)
                    m_if.notifyError(ERROR_SYNC, REASON_BUSY, 0);
                else
                    handleError(error, ERROR_SYNC, 0, 0);
            }
        } else {
            m_if.notifyError(ERROR_SYNC, REASON_UNKNOWN_SYNC, 0);
        }
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
    }
}

void CGMmeGlobalImpl::syncDirected(const unsigned long long &mediaId, const CHBString &path, const int &options)
{
    if (m_api->isConnected()) {
        int syncId;
        int error = m_api->syncDirected(mediaId, path, options, syncId);
        if (!error) {
            m_if.responseSyncDirected(syncId);
            m_syncIds.append(syncId);
        } else {
            if (error == API_BUSY || error == API_TIMEOUT)
                m_if.notifyError(ERROR_SYNC, REASON_BUSY, 0);
            else
                handleError(error, ERROR_SYNC, 0, 0);
            m_if.responseSyncDirected(noSyncId);
        }
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
        m_if.responseSyncDirected(noSyncId);
    }
}

void CGMmeGlobalImpl::cancelSync(const unsigned long long &mediaId)
{
    if (m_api->isConnected()) {
        int error = m_api->cancelSync(mediaId);
        if (error) {
            if (error == API_BUSY || error == API_TIMEOUT)
                m_if.notifyError(ERROR_SYNC, REASON_BUSY, mediaId);
            else
                handleError(error, ERROR_SYNC, 0, mediaId);
        }
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
    }
}

void CGMmeGlobalImpl::resyncMediaStore(const unsigned long long &mediaId, const int &options,
                                       const unsigned long long &folderId)
{
    if (m_api->isConnected()) {
        int error = m_api->resyncMediaStore(mediaId, folderId, options);
        if (error) {
            if (error == API_BUSY || error == API_TIMEOUT)
                m_if.notifyError(ERROR_SYNC, REASON_BUSY, mediaId);
            else
                handleError(error, ERROR_SYNC, 0, mediaId);
        }
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
    }
}

void CGMmeGlobalImpl::prioritizeFolder(const unsigned long long &folderId)
{
    if (m_api->isConnected()) {
        int error = m_api->setPriorityFolder(folderId);
        if (error) {
            if (error == API_BUSY || error == API_TIMEOUT)
                m_if.notifyError(ERROR_SYNC, REASON_BUSY, 0);
            else
                handleError(error, ERROR_SYNC, 0, 0);
        }
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
    }
}
