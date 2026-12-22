#ifndef CGMMEEXPLORESESSIONS_H
#define CGMMEEXPLORESESSIONS_H

#pragma interface

#include "CHBString.h"

struct CExploreMetaList {
    int m_count;
    int m_capacity;
    void *m_data;
    int m_default[5];
};

struct CExploreInfo {
    int m_flags;
    int m_index;
    const char *m_name;
    int m_meta[1];
};

void fillMetaList(CExploreMetaList *list, void *src, unsigned mask) __asm__("FUN_08f944b0");
const char *mmeMetaGet(void *src, const char *name) __asm__("FUN_08f95d68");
CHBString metaColList(unsigned mask) __asm__("FUN_08f94188");

struct CExploreItem {
    CExploreItem();
    ~CExploreItem();

    int m_index;
    int m_type;
    CHBString m_name;
    CExploreMetaList m_metas;
};

struct CExploreItemList {
    CExploreItemList();
    ~CExploreItemList();
    const int &count() const { return m_count; }
    void append(const CExploreItem &item) __asm__("FUN_083f13a0");
    void clear() __asm__("FUN_083f1ef0");

    int m_count;
    int m_capacity;
    void *m_data;
    int m_default[11];
};

class CHBTimer {
public:
    ~CHBTimer();
};

struct CExploreSession {
    CExploreSession();
    const int &remaining() const { return m_remaining; }
    const int &requested() const { return m_requested; }
    int hasTimer(CHBTimer *timer) const { return m_timer == timer; }
    int unfinished() const { return m_remaining != 0; }

    int m_id;
    int m_request;
    unsigned long long m_msid;
    void *m_hdl;
    int m_remaining;
    int m_requested;
    int m_metadata;
    CExploreItemList m_items;
    CHBTimer *m_timer;
};

struct CExploreSessionList {
    int count() const { return m_count; }
    CExploreSession &operator[](int i) __asm__("FUN_083f0a84");
    void append(const CExploreSession &session) __asm__("FUN_083f1acc");
    void remove(int first, int last) __asm__("FUN_083f177c");
    void clear() __asm__("FUN_083f1dc8");

    int m_count;
    int m_capacity;
    void *m_data;
    int m_default[23];
};

struct CExploreApi {
    int exploreStart(unsigned long long msid, const CHBString &path, void *&hdl) __asm__("FUN_08f997dc");
    int exploreEnd(void *&hdl) __asm__("FUN_08f996ec");
    int exploreSizeGet(void *&hdl, int &size) __asm__("FUN_08f995e8");
    int explorePositionSet(void *&hdl, int offset, int count, const CHBString &columns) __asm__("FUN_08f994c8");
    int exploreInfoGet(void *&hdl, CExploreInfo *&info) __asm__("FUN_08f993c0");
    int connected() const { return m_connection; }

    char m_pad0[16];
    int m_connection;
};

struct CExploreResponder {
    int newRequest() __asm__("FUN_0806fb00");
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
    void responseStart(const int &session, const int &entries, const int &result, const int &type) __asm__("FUN_083f23fc");
    void responseEnd(const int &result) __asm__("FUN_083f2490");
    void responseEnterFolder(const int &session, const int &entries, const int &result, const int &type)
        __asm__("FUN_083f24fc");
    void responseEnterSubFolder(const int &session, const CHBString &path, const CHBString &name, const int &entries,
                                const int &result, const int &type) __asm__("FUN_083f2588");
    void responseGetEntries(const int &session, const CExploreItemList &items, const int &result) __asm__("FUN_083f2908");

    char m_data[116];
};

struct CExploreTimerEvent {
    char m_pad0[20];
    CHBTimer *m_timer;
};

class CGMmeExploreSessions {
public:
    void start(const unsigned long long &msid, const CHBString &path, int mode) __asm__("FUN_083f1ae8");
    void end(const int &id) __asm__("FUN_083f17f4");
    void enterFolder(const int &id, const CHBString &path, int mode) __asm__("FUN_083f0de0");
    void enterSubFolder(const int &id, int index, int mode) __asm__("FUN_083f0abc");
    void getEntries(const int &id, const int &start, const int &length, const int &metadata) __asm__("FUN_083f1f2c");
    void onTimer(const CExploreTimerEvent *ev) __asm__("FUN_083f14bc");
    void onConnection(int connected) __asm__("FUN_083f1e04");
    void sendEntries(CExploreSession &session) __asm__("FUN_083f0674");
    void readEntries(CExploreSession &session) __asm__("FUN_083f13bc");
    void continueLater(CExploreSession &session) __asm__("FUN_083f070c");
    void checkError(int err) __asm__("FUN_083ff8e8");

private:
    enum { MAX_ITEMS = 20 };
    static int inBatch(int i) { return i < MAX_ITEMS; }
    int find(const int &id)
    {
        for (int i = 0; i < m_sessions.count(); i++)
            if (m_sessions[i].m_id == id)
                return i;
        return -1;
    }
    int findTimer(const CExploreTimerEvent *ev)
    {
        for (int i = 0; i < m_sessions.count(); i++)
            if (m_sessions[i].hasTimer(ev->m_timer))
                return i;
        return -1;
    }

    char m_pad0[8];
    CExploreApi *m_api;
    char m_pad12[16];
    CExploreResponder m_responder;
    CExploreSessionList m_sessions;
    int m_lastId;
};

#endif
