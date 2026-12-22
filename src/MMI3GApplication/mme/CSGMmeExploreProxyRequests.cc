/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBRequestProxy.h"
#include "CHBString.h"

class CMmeExploreParams {
public:
    void setMedium(const long long &medium) { m_medium = medium; }
    void setPath(const CHBString &path) { m_path = path; }
    void setMode(const int &mode) { m_mode = mode; }
    void setSession(const unsigned &session) { m_session = session; }
    void setIndex(const int &index) { m_index = index; }
    void setStart(const int &start) { m_start = start; }
    void setLength(const int &length) { m_length = length; }
    void setMeta(const unsigned &meta) { m_meta = meta; }

private:
    long long m_medium;
    CHBString m_path;
    int m_mode;
    unsigned m_session;
    int m_index;
    int m_start;
    int m_length;
    unsigned m_meta;
};

struct CMmeExploreRequest : public CHBRequestMessage {
    CMmeExploreParams m_params;
};

class CSGMmeExploreProxy : public CHBRequestProxy {
public:
    int start(const void *owner, const long long &medium, const CHBString &path, int mode) __asm__("FUN_0845422c");
    int enterFolder(const void *owner, const unsigned &session, const CHBString &path, int mode) __asm__("FUN_08454304");
    int enterSubFolder(const void *owner, const unsigned &session, int index, int mode) __asm__("FUN_08454380");
    int getEntries(const void *owner, const unsigned &session, int start, int length, const unsigned &meta) __asm__("FUN_084543e4");

private:
    CMmeExploreRequest *newRequest(int code) __asm__("FUN_084541dc");
};

int CSGMmeExploreProxy::start(const void *owner, const long long &medium, const CHBString &path, int mode)
{
    attach(0x80000000, ++m_sequence, owner);
    CMmeExploreRequest *request = newRequest(0);
    CMmeExploreParams &params = request->m_params;
    params.setMedium(medium);
    params.setPath(path);
    params.setMode(mode);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

int CSGMmeExploreProxy::enterFolder(const void *owner, const unsigned &session, const CHBString &path, int mode)
{
    attach(0x80000001, ++m_sequence, owner);
    CMmeExploreRequest *request = newRequest(2);
    CMmeExploreParams &params = request->m_params;
    params.setSession(session);
    params.setPath(path);
    params.setMode(mode);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

int CSGMmeExploreProxy::enterSubFolder(const void *owner, const unsigned &session, int index, int mode)
{
    attach(0x80000004, ++m_sequence, owner);
    CMmeExploreRequest *request = newRequest(4);
    CMmeExploreParams &params = request->m_params;
    params.setSession(session);
    params.setMode(mode);
    params.setIndex(index);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

int CSGMmeExploreProxy::getEntries(const void *owner, const unsigned &session, int start, int length, const unsigned &meta)
{
    attach(0x80000002, ++m_sequence, owner);
    CMmeExploreRequest *request = newRequest(3);
    CMmeExploreParams &params = request->m_params;
    params.setSession(session);
    params.setLength(length);
    params.setStart(start);
    params.setMeta(meta);
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
