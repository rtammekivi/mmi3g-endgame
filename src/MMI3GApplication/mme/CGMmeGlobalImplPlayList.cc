/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGMmeDevCtrl.h"
#include "CGMmeGlobalImpl.h"

enum { ERROR_MME = 5, ERROR_SYNC = 6 };
enum { REASON_NOT_CONNECTED = 1, REASON_BUSY = 5, REASON_UNKNOWN_SYNC = 6 };
enum { API_BUSY = 10, API_TIMEOUT = 11 };

extern const CHBString tablePlaylists __asm__("d_09d76aac");
extern const unsigned long long noPlayListId __asm__("d_094fe018");

void CGMmeGlobalImpl::deleteUserPlayList(const unsigned long long &playListId)
{
    if (m_api->isConnected()) {
        int error = m_api->deletePlayList(playListId);
        if (!error) {
            m_devCtrl->notifier().tableChanged(tablePlaylists);
        } else {
            if (error == API_BUSY || error == API_TIMEOUT)
                m_if.notifyError(ERROR_MME, REASON_BUSY, 0);
            else
                handleError(error, ERROR_MME, 0, 0);
        }
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
    }
}

void CGMmeGlobalImpl::setUserPlayListStatement(const unsigned long long &playListId, const CHBString &statement)
{
    if (m_api->isConnected()) {
        int error = m_api->setPlayListStatement(playListId, statement);
        if (!error) {
            m_devCtrl->notifier().tableChanged(tablePlaylists);
        } else {
            if (error == API_BUSY || error == API_TIMEOUT)
                m_if.notifyError(ERROR_MME, REASON_BUSY, 0);
            else
                handleError(error, ERROR_MME, 0, 0);
        }
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
    }
}

void CGMmeGlobalImpl::createUserPlayList(const CHBString &name, const unsigned long long &mediaId)
{
    unsigned long long playListId = 0;
    if (m_api->isConnected()) {
        int error = m_api->createPlayList(mediaId, name, playListId);
        if (!error) {
            m_devCtrl->notifier().tableChanged(tablePlaylists);
            m_if.responseCreateUserPlayList(playListId);
        } else {
            if (error == API_BUSY || error == API_TIMEOUT)
                m_if.notifyError(ERROR_MME, REASON_BUSY, 0);
            else
                handleError(error, ERROR_MME, 0, 0);
            m_if.responseCreateUserPlayList(noPlayListId);
        }
    } else {
        m_if.notifyError(ERROR_MME, REASON_NOT_CONNECTED, 0);
        m_if.responseCreateUserPlayList(noPlayListId);
    }
}
