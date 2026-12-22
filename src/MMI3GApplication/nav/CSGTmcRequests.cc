/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

#pragma interface

enum { REQUEST_FLAG = 0x80000000 };

struct CSGRequestHeader {
    int m_0[13];
    int m_id;
};

class CTmcMessageList {
public:
    CTmcMessageList &operator=(const CTmcMessageList &other) __asm__("FUN_080e93e4");

private:
    int m_0[35];
};

class CTmcMessageDirectory {
public:
    CTmcMessageDirectory &operator=(const CTmcMessageDirectory &other) __asm__("FUN_080d6bd4");

private:
    int m_0[12];
};

class CSGTmcStorageRequest : public CSGRequestHeader {
public:
    struct Data {
        int m_country;
        CHBString m_directory;
        int m_8[9];
        CHBString m_path;
        int m_result;
    } m_data;
};

class CSGTmcStorageProxy {
public:
    void responsePath(const CHBString &path, int result) __asm__("FUN_080f2c8c");

private:
    CSGTmcStorageRequest *createRequest(int type) __asm__("FUN_080f2bc4");
    void post(CSGTmcStorageRequest *request) __asm__("FUN_08093164");
};

void CSGTmcStorageProxy::responsePath(const CHBString &path, int result)
{
    CSGTmcStorageRequest *request = createRequest(3);
    CSGTmcStorageRequest::Data &data = request->m_data;
    data.m_path = path;
    data.m_result = result;
    post(request);
}

class CSGTmcCmdRequest : public CSGRequestHeader {
public:
    struct Data {
        int m_command;
        int m_first;
        int m_second;
        CHBString m_name;
        int m_flags;
        int m_handle;
        CTmcMessageList m_messages;
        CTmcMessageDirectory m_directory;
    } m_data;
};

class CSGTmcCmdProxy {
public:
    void requestGetMessages(int command, int first, int second, const CHBString &name, int flags) __asm__("FUN_080effc8");
    void responseGetMessages(int handle, const CTmcMessageList &messages, const CTmcMessageDirectory &directory) __asm__("FUN_080f06b8");

private:
    CSGTmcCmdRequest *createRequest(int type) __asm__("FUN_080eff74");
    void post(CSGTmcCmdRequest *request) __asm__("FUN_08093164");
};

void CSGTmcCmdProxy::requestGetMessages(int command, int first, int second, const CHBString &name, int flags)
{
    CSGTmcCmdRequest *request = createRequest(0);
    CSGTmcCmdRequest::Data &data = request->m_data;
    data.m_command = command;
    data.m_first = first;
    data.m_second = second;
    data.m_name = name;
    data.m_flags = flags;
    post(request);
}

void CSGTmcCmdProxy::responseGetMessages(int handle, const CTmcMessageList &messages, const CTmcMessageDirectory &directory)
{
    CSGTmcCmdRequest *request = createRequest(2);
    CSGTmcCmdRequest::Data &data = request->m_data;
    data.m_handle = handle;
    data.m_messages = messages;
    data.m_directory = directory;
    post(request);
}

struct CRGSRange {
    CRGSRange &operator=(const CRGSRange &other)
    {
        m_first = other.m_first;
        m_last = other.m_last;
        return *this;
    }

    int m_first;
    int m_last;
};

class CSGRGSRequest : public CSGRequestHeader {
public:
    struct Data {
        int m_command;
        int m_mode;
        CRGSRange m_range;
    } m_data;
};

class CSGRGSProxy {
public:
    int requestRange(int listener, int command, int mode, const CRGSRange &range) __asm__("FUN_080d1a40");

private:
    void track(unsigned request, int id, int listener) __asm__("FUN_08094130");
    CSGRGSRequest *createRequest(int type) __asm__("FUN_080d19f0");
    void post(CSGRGSRequest *request) __asm__("FUN_08093164");

    int m_0[4];
    int m_lastId;
};

int CSGRGSProxy::requestRange(int listener, int command, int mode, const CRGSRange &range)
{
    track(REQUEST_FLAG, ++m_lastId, listener);
    CSGRGSRequest *request = createRequest(0);
    request->m_data.m_command = command;
    request->m_data.m_mode = mode;
    request->m_data.m_range = range;
    request->m_id = m_lastId;
    post(request);
    return m_lastId;
}
