/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CExploreItemC1Ev=0x083f07f8 _ZN12CExploreItemD1Ev=0x083f0818 _ZN16CExploreItemListC1Ev=0x083f0844 _ZN16CExploreItemListD1Ev=0x083f0864 _ZN15CExploreSessionC1Ev=0x083f08bc */
#include "CGMmeExploreSessions.h"

extern const int noSession __asm__("d_09501f04");
extern const CHBString emptyString __asm__("d_09a6b4c0");
extern const char s_name[] __asm__("s_09501f08");

void CGMmeExploreSessions::sendEntries(CExploreSession &session)
{
    int result = 4;
    if (session.m_request != -1) {
        if (session.m_items.count() == session.requested()
            || (session.requested() < 0 && session.m_items.count() > 0 && session.remaining() == 0))
            result = 0;
        else if (session.m_items.count() > 0)
            result = 1;
        else
            result = 4;
        m_responder.resumeRequest(session.m_request);
        m_responder.responseGetEntries(session.m_id, session.m_items, result);
        session.m_request = -1;
    }
    if (session.m_timer) {
        delete session.m_timer;
        session.m_timer = 0;
    }
}

void CGMmeExploreSessions::enterSubFolder(const int &id, const int index, const int mode)
{
    if (m_api->connected()) {
        int i = find(id);
        if (i != -1) {
            CExploreSession &session = m_sessions[i];
            sendEntries(session);
            if (session.m_hdl) {
                int err = 1;
                if (index)
                    err = m_api->explorePositionSet(session.m_hdl, index - 1, 1, CHBString(s_name));
                if (err == 0) {
                    CExploreInfo *info = 0;
                    err = m_api->exploreInfoGet(session.m_hdl, info);
                    if (err == 0) {
                        CHBString path(info->m_name);
                        CHBString name(mmeMetaGet(info->m_meta, s_name));
                        err = m_api->exploreEnd(session.m_hdl);
                        checkError(err);
                        err = m_api->exploreStart(session.m_msid, path, session.m_hdl);
                        if (err == 0) {
                            session.m_remaining = -1;
                            session.m_requested = -1;
                            int size = 0;
                            err = m_api->exploreSizeGet(session.m_hdl, size);
                            checkError(err);
                            int type = 0;
                            if (mode) {
                                err = m_api->exploreInfoGet(session.m_hdl, info);
                                if (err == 0) {
                                    if (info->m_flags & 1)
                                        type = 2;
                                    else
                                        type = 1;
                                } else {
                                    checkError(err);
                                }
                            }
                            m_responder.responseEnterSubFolder(id, path, name, size, 0, type);
                        } else {
                            checkError(err);
                            m_responder.responseEnterSubFolder(id, path, name, 0, 4, 0);
                        }
                    } else {
                        checkError(err);
                        m_responder.responseEnterSubFolder(id, emptyString, emptyString, 0, 4, 0);
                    }
                } else {
                    checkError(err);
                    m_responder.responseEnterSubFolder(id, emptyString, emptyString, 0, 4, 0);
                }
            } else {
                m_responder.responseEnterSubFolder(id, emptyString, emptyString, 0, 4, 0);
            }
        } else {
            m_responder.responseEnterSubFolder(id, emptyString, emptyString, 0, 3, 0);
        }
    } else {
        m_responder.responseEnterSubFolder(noSession, emptyString, emptyString, 0, 2, 0);
    }
}

void CGMmeExploreSessions::enterFolder(const int &id, const CHBString &path, const int mode)
{
    if (m_api->connected()) {
        int i = find(id);
        if (i != -1) {
            CExploreSession &session = m_sessions[i];
            sendEntries(session);
            int err;
            if (session.m_hdl) {
                err = m_api->exploreEnd(session.m_hdl);
                checkError(err);
            }
            err = m_api->exploreStart(session.m_msid, path, session.m_hdl);
            if (err == 0) {
                session.m_remaining = -1;
                session.m_requested = -1;
                int size = 0;
                err = m_api->exploreSizeGet(session.m_hdl, size);
                checkError(err);
                CExploreInfo *info;
                int type = 0;
                if (mode) {
                    info = 0;
                    err = m_api->exploreInfoGet(session.m_hdl, info);
                    if (err == 0) {
                        if (info->m_flags & 1)
                            type = 2;
                        else
                            type = 1;
                    } else {
                        checkError(err);
                    }
                }
                m_responder.responseEnterFolder(id, size, 0, type);
            } else {
                session.m_hdl = 0;
                m_responder.responseEnterFolder(id, 0, 4, 0);
                checkError(err);
            }
        } else {
            m_responder.responseEnterFolder(id, 0, 3, 0);
        }
    } else {
        m_responder.responseEnterFolder(noSession, 0, 2, 0);
    }
}

void CGMmeExploreSessions::readEntries(CExploreSession &session)
{
    for (int i = 0; session.unfinished() & inBatch(i); i++) {
        CExploreInfo *info = 0;
        int err = m_api->exploreInfoGet(session.m_hdl, info);
        if (err == 0) {
            CExploreItem item;
            item.m_index = info->m_index;
            if (info->m_flags & 1)
                item.m_type = 2;
            else
                item.m_type = 1;
            item.m_name = CHBString(info->m_name);
            fillMetaList(&item.m_metas, info->m_meta, session.m_metadata);
            session.m_items.append(item);
        } else {
            checkError(err);
            session.m_remaining = 0;
            break;
        }
        if (session.m_remaining > 0)
            session.m_remaining--;
    }
}

void CGMmeExploreSessions::onTimer(const CExploreTimerEvent *ev)
{
    int i = findTimer(ev);
    if (i != -1) {
        CExploreSession &session = m_sessions[i];
        readEntries(session);
        if (session.m_remaining == 0)
            sendEntries(session);
        else
            continueLater(session);
    }
}

void CGMmeExploreSessions::end(const int &id)
{
    if (m_api->connected()) {
        int result = 3;
        if (id == 0)
            result = 0;
        for (int i = 0; i < m_sessions.count(); i++) {
            CExploreSession &session = m_sessions[i];
            if (id == 0 || session.m_id == id) {
                sendEntries(session);
                int err = 0;
                if (session.m_hdl)
                    err = m_api->exploreEnd(session.m_hdl);
                if (err == 0) {
                    m_sessions.remove(i, i);
                    if (id != 0) {
                        result = 0;
                        break;
                    }
                } else {
                    result = 4;
                    checkError(err);
                }
            }
        }
        m_responder.responseEnd(result);
    } else {
        m_responder.responseEnd(2);
    }
}

void CGMmeExploreSessions::start(const unsigned long long &msid, const CHBString &path, const int mode)
{
    if (m_api->connected()) {
        void *hdl;
        int err = m_api->exploreStart(msid, path, hdl);
        if (err == 0) {
            CExploreSession session;
            session.m_id = ++m_lastId;
            session.m_request = -1;
            session.m_msid = msid;
            session.m_hdl = hdl;
            session.m_remaining = -1;
            session.m_requested = -1;
            session.m_timer = 0;
            m_sessions.append(session);
            int size = 0;
            err = m_api->exploreSizeGet(hdl, size);
            CExploreInfo *info;
            int type = 0;
            if (mode) {
                info = 0;
                err = m_api->exploreInfoGet(hdl, info);
                if (err == 0) {
                    if (info->m_flags & 1)
                        type = 2;
                    else
                        type = 1;
                }
            }
            m_responder.responseStart(m_lastId, size, 0, type);
        } else {
            m_responder.responseStart(noSession, 0, 4, 0);
            checkError(err);
        }
    } else {
        m_responder.responseStart(noSession, 0, 2, 0);
    }
}

void CGMmeExploreSessions::onConnection(int connected)
{
    if (!connected) {
        for (int i = 0; i < m_sessions.count(); i++)
            sendEntries(m_sessions[i]);
        m_sessions.clear();
        m_lastId = 0;
    }
}

void CGMmeExploreSessions::getEntries(const int &id, const int &start, const int &length, const int &metadata)
{
    CExploreItemList none;
    if (m_api->connected()) {
        int i = find(id);
        if (i != -1) {
            CExploreSession &session = m_sessions[i];
            if (session.m_hdl) {
                sendEntries(session);
                session.m_request = m_responder.newRequest();
                session.m_remaining = length;
                session.m_requested = length;
                session.m_metadata = metadata;
                session.m_items.clear();
                CHBString columns = metaColList(metadata);
                int err = 1;
                if (start)
                    err = m_api->explorePositionSet(session.m_hdl, start - 1, length, columns);
                if (err == 0) {
                    readEntries(session);
                    if (session.m_remaining == 0)
                        sendEntries(session);
                    else
                        continueLater(session);
                } else {
                    checkError(err);
                }
            } else {
                m_responder.responseGetEntries(id, none, 4);
            }
        } else {
            m_responder.responseGetEntries(id, none, 3);
        }
    } else {
        m_responder.responseGetEntries(noSession, none, 2);
    }
}
