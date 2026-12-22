#ifndef CSSDEVIMPL_H
#define CSSDEVIMPL_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo syncSourceTrace __asm__("d_09a76098");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    int m_0[5];
};

class CHBInputStream {
private:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
};

class CSyncMostProperty {
public:
    void setErrorCode(unsigned char code) __asm__("FUN_08099b74");
    void setErrorData(const CHBMemoryStream &data) __asm__("FUN_08099bc4");
    void setTarget(int target) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
};

class CSyncAllocate : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e3fea4");
};

class CSyncDeAllocate : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e401e8");
};

class CSyncSourceConnect : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e407c8");
    const CHBMemoryStream &channels() const __asm__("FUN_08e407e4");
};

class CSyncSourceDisConnect : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e40ad0");
};

class CSyncExtAllocate : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e40e70");
    unsigned char net() const __asm__("FUN_08e40e8c");
    unsigned char subNet() const __asm__("FUN_08e40ea8");
};

class CSyncExtDeAllocate : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e41330");
    unsigned char net() const __asm__("FUN_08e4134c");
    unsigned char subNet() const __asm__("FUN_08e41368");
};

class CSyncExtSourceConnect : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e417bc");
    unsigned char net() const __asm__("FUN_08e417d8");
    unsigned char subNet() const __asm__("FUN_08e417f4");
    const CHBMemoryStream &channels() const __asm__("FUN_08e41810");
};

class CSyncExtSourceDisConnect : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e41c40");
    unsigned char net() const __asm__("FUN_08e41c5c");
    unsigned char subNet() const __asm__("FUN_08e41c78");
};

class CSyncSourceName : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e40448");
    int setSource(unsigned char source) __asm__("FUN_08e40464");
    int setName(const CHBString &name) __asm__("FUN_08e404bc");
};

struct CSyncSourceFblock {
    int m_0;
    unsigned char m_block;
    unsigned char m_instance;
    char m_6[626];
    char m_allocate[472];
    char m_deAllocate[784];
    char m_connect[472];
    char m_disConnect[380];
    char m_extAllocate[520];
    char m_extDeAllocate[428];
    char m_extConnect[520];
    char m_extDisConnect[428];
};

struct CSyncSourceMessage {
    int m_0[4];
    int m_sender;
};

struct CSyncSourceEvent {
    int m_0[5];
    CSyncSourceMessage m_message;
};

struct CSyncSourceNodeInfo {
    char m_0[37];
    unsigned char m_delay;
    int m_28;
    int m_state;
};

class CSyncSourceNode {
public:
    const CSyncSourceNodeInfo &info() const { return m_info; }

    int m_0[16];
    CSyncSourceNodeInfo m_info;
};

class CSyncSourceRequest {
public:
    CSyncSourceRequest();
    CSyncSourceRequest(int function, unsigned char net, unsigned char subNet, int sender, unsigned char source, CHBString handle);
    CSyncSourceRequest &operator=(const CSyncSourceRequest &other) __asm__("FUN_081c862c");

    int m_function;
    unsigned char m_net;
    unsigned char m_subNet;
    int m_sender;
    unsigned char m_source;
    CHBString m_handle;
};

enum ESyncFunction {
    SYNC_ALLOCATE = 1,
    SYNC_DEALLOCATE,
    SYNC_CONNECT,
    SYNC_DISCONNECT,
    SYNC_EXT_ALLOCATE,
    SYNC_EXT_DEALLOCATE,
    SYNC_EXT_CONNECT,
    SYNC_EXT_DISCONNECT
};

enum { NET_MOST = 2 };

enum ESyncError {
    ERROR_INVALID_PARAMETER = 7,
    ERROR_PENDING = 64,
    ERROR_WRONG_MODE,
    ERROR_NOT_PREPARED
};

enum ESyncMode {
    MODE_ALLOCATE = 1,
    MODE_CONNECT
};

struct CSyncSource {
    CHBString m_name;
    int m_kind;
    CHBString m_sink;
    int m_type;
    unsigned char m_format;
    unsigned char m_content;
};

struct CSyncSourceEntry {
    unsigned char m_number;
    CSyncSource m_source;
};

class CSyncSourceMap {
public:
    int count() const { return m_count; }
    int indexOf(const unsigned char &number) const __asm__("FUN_081c9450");
    const CSyncSource &valueAt(int index) const __asm__("FUN_081c8e74");
    const CSyncSourceEntry &at(int index) const __asm__("FUN_081c8e8c");

private:
    int m_count;
    int m_4[10];
};

class CSyncChannelMap {
public:
    void insert(const unsigned char &number, const CHBMemoryStream &channels) __asm__("FUN_081ca4e4");

private:
    int m_0[12];
};

class CSubNetList {
public:
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_08113974");
    const int &operator[](int index) const __asm__("FUN_081c8ddc");

private:
    int m_count;
    int m_4[3];
};

class CNetList {
public:
    int count() const { return m_count; }
    CSubNetList &operator[](int index) __asm__("FUN_081c8da4");
    const CSubNetList &operator[](int index) const __asm__("FUN_081c8e10");

private:
    int m_count;
    int m_4[6];
};

class CSyncAllocationMap {
public:
    int indexOf(const unsigned char &number) const __asm__("FUN_081c9cb4");
    CNetList &valueAt(int index) __asm__("FUN_081c8f10");

private:
    int m_0[12];
};

class CSyncClientProxy {
public:
    int connect(void *client, const CHBString &source, const CHBMemoryStream &channels, const CHBMemoryStream &device) __asm__("FUN_08de7cac");
    int disconnect(void *client, const CHBString &source) __asm__("FUN_08de7d2c");
};

class CSSDevImpl {
public:
    virtual ~CSSDevImpl();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual int prepareAllocate(unsigned char source);
    virtual void v18();
    virtual void v19();
    virtual int prepareConnect(unsigned char source);
    virtual void v21();
    virtual void v22();
    virtual void allocate(int function, int sender, unsigned char source, int net, unsigned char subNet) __asm__("FUN_081c9e88");
    virtual void deAllocate(int function, int sender, unsigned char source, int net, unsigned char subNet) __asm__("FUN_081c966c");
    virtual void connect(int function, int sender, unsigned char source, int net, unsigned char subNet, const CHBMemoryStream &channels) __asm__("FUN_081ca548");
    virtual void disConnect(int function, int sender, unsigned char source, int net, unsigned char subNet) __asm__("FUN_081c94b4");

    void onAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncAllocate &property) __asm__("FUN_081c8724");
    void onDeAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncDeAllocate &property) __asm__("FUN_081c87a8");
    void onSrcConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncSourceConnect &property) __asm__("FUN_081c882c");
    void onSrcDisConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncSourceDisConnect &property) __asm__("FUN_081c88c0");
    void onExtAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtAllocate &property) __asm__("FUN_081c8944");
    void onExtDeAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtDeAllocate &property) __asm__("FUN_081c89dc");
    void onExtSrcConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtSourceConnect &property) __asm__("FUN_081c8a74");
    void onExtSrcDisConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtSourceDisConnect &property) __asm__("FUN_081c8b18");
    void sendErrWithInfo(int function, int sender, unsigned char code, const CHBMemoryStream &info) __asm__("FUN_081c84a4");
    void onSrcNameGET(const CSyncSourceEvent &event, CSyncSourceName &property) __asm__("FUN_081c982c");
    void sendErr(int function, int sender, unsigned char code) __asm__("FUN_081c8580");
    void sendErrMsg(CSyncMostProperty &property, unsigned char code, unsigned char info, int sender) __asm__("FUN_081c8674");
    void setAllocated(unsigned char source, int net, int subNet, int allocated) __asm__("FUN_081c9d18");
    int isAllocated(unsigned char source) __asm__("FUN_081c9df8");
    unsigned char getCurrentNodeDelay() __asm__("FUN_081c85d4");

private:
    CHBString sourceHandle(const CHBString &name, unsigned char net) __asm__("FUN_081c8bb0");

    int m_4[4];
    CSyncSourceFblock *m_fblock;
    int m_client[5];
    CSyncSourceNode *m_node;
    int m_48;
    CSyncClientProxy *m_proxy;
    int m_mode;
    CSyncSourceRequest m_request;
    CSyncSourceMap m_sources;
    CSyncChannelMap m_channels;
    CSyncAllocationMap m_allocations;
};

#endif
