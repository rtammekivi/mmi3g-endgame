#ifndef CSSDEVIMPL_H
#define CSSDEVIMPL_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo syncSourceTrace __asm__("d_09a76098");

class CHBInputStream {
public:
    virtual ~CHBInputStream();
};

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual void o2();
    virtual void o3();
    virtual void o4();
    virtual int write(const void *data, unsigned size);
    void append(const void *data, unsigned size) { write(data, size); }
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    virtual ~CHBMemoryStream();
    const unsigned char *data() const __asm__("FUN_0807d964");
    unsigned size() const { return m_size; }

private:
    int m_8[2];
    unsigned m_size;
    unsigned m_position;
};

class CSyncMostProperty {
public:
    void setErrorCode(unsigned char code) __asm__("FUN_08099b74");
    void setErrorData(const CHBMemoryStream &data) __asm__("FUN_08099bc4");
    void setTarget(int target) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
};

class CSyncSourceInfo : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e3fac8");
    int setSource(unsigned char source) __asm__("FUN_08e3fae4");
    int setType(int type) __asm__("FUN_08e3fb3c");
    int setInfo(const CHBMemoryStream &info) __asm__("FUN_08e3fb98");

private:
    char m_0[448];
};

class CSyncAllocate : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e3fea4");
    int setSource(unsigned char source) __asm__("FUN_08e3fec0");
    int setDelay(unsigned char delay) __asm__("FUN_08e3ff18");
    int setChannels(const CHBMemoryStream &channels) __asm__("FUN_08e3ff70");

private:
    char m_0[472];
};

class CSyncDeAllocate : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e401e8");
    int setSource(unsigned char source) __asm__("FUN_08e40204");

private:
    char m_0[380];
};

class CSyncSourceName : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e40448");
    int setSource(unsigned char source) __asm__("FUN_08e40464");
    int setName(const CHBString &name) __asm__("FUN_08e404bc");

private:
    char m_0[404];
};

class CSyncSourceConnect : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e407c8");
    const CHBMemoryStream &channels() const __asm__("FUN_08e407e4");
    int setSource(unsigned char source) __asm__("FUN_08e40800");
    int setDelay(unsigned char delay) __asm__("FUN_08e40858");

private:
    char m_0[472];
};

class CSyncSourceDisConnect : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e40ad0");
    int setSource(unsigned char source) __asm__("FUN_08e40aec");

private:
    char m_0[380];
};

class CSyncExtAllocate : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e40e70");
    unsigned char net() const __asm__("FUN_08e40e8c");
    unsigned char subNet() const __asm__("FUN_08e40ea8");
    int setSource(unsigned char source) __asm__("FUN_08e40ec4");
    int setNet(unsigned char net) __asm__("FUN_08e40f1c");
    int setSubNet(unsigned char subNet) __asm__("FUN_08e40f78");
    int setDelay(unsigned char delay) __asm__("FUN_08e40fd0");
    int setChannels(const CHBMemoryStream &channels) __asm__("FUN_08e41028");

private:
    char m_0[520];
};

class CSyncExtDeAllocate : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e41330");
    unsigned char net() const __asm__("FUN_08e4134c");
    unsigned char subNet() const __asm__("FUN_08e41368");
    int setSource(unsigned char source) __asm__("FUN_08e41384");
    int setNet(unsigned char net) __asm__("FUN_08e413dc");
    int setSubNet(unsigned char subNet) __asm__("FUN_08e41438");

private:
    char m_0[428];
};

class CSyncExtSourceConnect : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e417bc");
    unsigned char net() const __asm__("FUN_08e417d8");
    unsigned char subNet() const __asm__("FUN_08e417f4");
    const CHBMemoryStream &channels() const __asm__("FUN_08e41810");
    int setSource(unsigned char source) __asm__("FUN_08e4182c");
    int setNet(unsigned char net) __asm__("FUN_08e41884");
    int setSubNet(unsigned char subNet) __asm__("FUN_08e418e0");
    int setDelay(unsigned char delay) __asm__("FUN_08e41938");

private:
    char m_0[520];
};

class CSyncExtSourceDisConnect : public CSyncMostProperty {
public:
    unsigned char source() const __asm__("FUN_08e41c40");
    unsigned char net() const __asm__("FUN_08e41c5c");
    unsigned char subNet() const __asm__("FUN_08e41c78");
    int setSource(unsigned char source) __asm__("FUN_08e41c94");
    int setNet(unsigned char net) __asm__("FUN_08e41cec");
    int setSubNet(unsigned char subNet) __asm__("FUN_08e41d48");

private:
    char m_0[428];
};

struct CSyncSourceFblock {
    unsigned char block() const { return m_block; }
    unsigned char instance() const { return m_instance; }

    int m_0;
    unsigned char m_block;
    unsigned char m_instance;
    char m_6[178];
    CSyncSourceInfo m_sourceInfo;
    CSyncAllocate m_allocate;
    CSyncDeAllocate m_deAllocate;
    CSyncSourceName m_sourceName;
    CSyncSourceConnect m_connect;
    CSyncSourceDisConnect m_disConnect;
    CSyncExtAllocate m_extAllocate;
    CSyncExtDeAllocate m_extDeAllocate;
    CSyncExtSourceConnect m_extConnect;
    CSyncExtSourceDisConnect m_extDisConnect;
};

struct CSyncSourceMessage {
    int m_opType;
    unsigned short m_address;
    unsigned short m_functionId;
    int m_8[2];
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
    ERROR_NO_CHANNELS = 32,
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
    unsigned char m_kind;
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

struct CSyncChannels {
    unsigned char m_number;
    CHBMemoryStream m_channels;
};

class CSyncChannelMap {
public:
    void insert(const unsigned char &number, const CHBMemoryStream &channels) __asm__("FUN_081ca4e4");
    int remove(const unsigned char &number) __asm__("FUN_081cac34");
    int indexOf(const unsigned char &number) const __asm__("FUN_081c9394");
    const CSyncChannels &at(int index) const __asm__("FUN_081c8f7c");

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

class CSSDevImplBase {
public:
    virtual ~CSSDevImplBase();
    virtual void processEvent(const CSyncSourceEvent &event) __asm__("FUN_081cb868");
    virtual void onSrcInfoGET(const CSyncSourceEvent &event, CSyncSourceInfo &property);
    virtual void onAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncAllocate &property);
    virtual void onDeAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncDeAllocate &property);
    virtual void onSrcNameGET(const CSyncSourceEvent &event, CSyncSourceName &property);
    virtual void onSrcConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncSourceConnect &property);
    virtual void onSrcDisConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncSourceDisConnect &property);
    virtual void onExtAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtAllocate &property);
    virtual void onExtDeAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtDeAllocate &property);
    virtual void onExtSrcConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtSourceConnect &property);
    virtual void onExtSrcDisConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtSourceDisConnect &property);

private:
    void processSourceInfo(const CSyncSourceEvent &event) __asm__("FUN_081cb700");
    void processAllocate(const CSyncSourceEvent &event) __asm__("FUN_081cb724");
    void processDeAllocate(const CSyncSourceEvent &event) __asm__("FUN_081cb748");
    void processSourceName(const CSyncSourceEvent &event) __asm__("FUN_081cb76c");
    void processSourceConnect(const CSyncSourceEvent &event) __asm__("FUN_081cb790");
    void processSourceDisConnect(const CSyncSourceEvent &event) __asm__("FUN_081cb7b4");
    void processExtAllocate(const CSyncSourceEvent &event) __asm__("FUN_081cb7d8");
    void processExtDeAllocate(const CSyncSourceEvent &event) __asm__("FUN_081cb7fc");
    void processExtSourceConnect(const CSyncSourceEvent &event) __asm__("FUN_081cb820");
    void processExtSourceDisConnect(const CSyncSourceEvent &event) __asm__("FUN_081cb844");

    int m_4[4];

protected:
    CSyncSourceFblock *m_fblock;
};

class CSSDevImpl : public CSSDevImplBase {
public:
    virtual ~CSSDevImpl();
    virtual void onSrcInfoGET(const CSyncSourceEvent &event, CSyncSourceInfo &property) __asm__("FUN_081c9914");
    virtual void onAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncAllocate &property) __asm__("FUN_081c8724");
    virtual void onDeAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncDeAllocate &property) __asm__("FUN_081c87a8");
    virtual void onSrcNameGET(const CSyncSourceEvent &event, CSyncSourceName &property) __asm__("FUN_081c982c");
    virtual void onSrcConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncSourceConnect &property) __asm__("FUN_081c882c");
    virtual void onSrcDisConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncSourceDisConnect &property) __asm__("FUN_081c88c0");
    virtual void onExtAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtAllocate &property) __asm__("FUN_081c8944");
    virtual void onExtDeAllocSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtDeAllocate &property) __asm__("FUN_081c89dc");
    virtual void onExtSrcConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtSourceConnect &property) __asm__("FUN_081c8a74");
    virtual void onExtSrcDisConnSTARTRESULT(const CSyncSourceEvent &event, const CSyncExtSourceDisConnect &property) __asm__("FUN_081c8b18");
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual int prepareAllocate(unsigned char source);
    virtual void allocated(unsigned char source, int result);
    virtual int prepareDeAllocate(unsigned char source);
    virtual int prepareConnect(unsigned char source);
    virtual void connected(unsigned char source, int result);
    virtual int prepareDisConnect(unsigned char source);
    virtual void allocate(int function, int sender, unsigned char source, int net, unsigned char subNet) __asm__("FUN_081c9e88");
    virtual void deAllocate(int function, int sender, unsigned char source, int net, unsigned char subNet) __asm__("FUN_081c966c");
    virtual void connect(int function, int sender, unsigned char source, int net, unsigned char subNet, const CHBMemoryStream &channels) __asm__("FUN_081ca548");
    virtual void disConnect(int function, int sender, unsigned char source, int net, unsigned char subNet) __asm__("FUN_081c94b4");

    void sendErrWithInfo(int function, int sender, unsigned char code, const CHBMemoryStream &info) __asm__("FUN_081c84a4");
    void sendErr(int function, int sender, unsigned char code) __asm__("FUN_081c8580");
    void sendErrMsg(CSyncMostProperty &property, unsigned char code, unsigned char info, int sender) __asm__("FUN_081c8674");
    void setAllocated(unsigned char source, int net, int subNet, int allocated) __asm__("FUN_081c9d18");
    int isAllocated(unsigned char source) __asm__("FUN_081c9df8");
    unsigned char getCurrentNodeDelay() __asm__("FUN_081c85d4");

    void respSyncInitResp(const CHBString &handle, int request, const int &result, const CHBMemoryStream &channels, const CHBMemoryStream &status) __asm__("FUN_081ca7bc");
    void respSyncDeinitRes(const CHBString &handle, const int &result) __asm__("FUN_081cac7c");

private:
    CHBString sourceHandle(const CHBString &name, unsigned char net) __asm__("FUN_081c8bb0");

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
