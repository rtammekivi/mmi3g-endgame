#ifndef CGSYNCSINKSRM_H
#define CGSYNCSINKSRM_H

#include "CGSyncSrcSRM.h"

#pragma interface

extern const CHBTraceInfo syncSinkInfo __asm__("d_09d7d914");
extern const char syncSinkFile[] __asm__("d_0997f274");

unsigned makeSinkKey(unsigned address, unsigned sink) __asm__("FUN_0904a78e");
void splitSinkKey(unsigned key, unsigned short &address, unsigned char &sink) __asm__("FUN_0904a7a2");
unsigned long long makeDeviceKey(unsigned block, unsigned instance, unsigned address) __asm__("FUN_09033998");

class CSyncSinkResourceDescriptor {
public:
    virtual ~CSyncSinkResourceDescriptor();
    virtual int state();
    unsigned sourceKey() const __asm__("FUN_0903711e");
    unsigned key() const __asm__("FUN_0903712e");
};

class CSyncSinkChannels {
public:
    virtual ~CSyncSinkChannels();
    virtual int state();
    void setChannels(CChannelList channels) __asm__("FUN_0904a5bc");
    void setDelay(int delay) __asm__("FUN_0904a4ea");
    const CChannelList &channels() const __asm__("FUN_0904a4d8");
    int delay() const __asm__("FUN_0904a4fc");
};

class CSyncSourceRequest {
public:
    CSyncSourceRequest();
    virtual ~CSyncSourceRequest();
    virtual int type();
    void setKey(unsigned long long key) __asm__("FUN_090339f6");
    void setInternal(int internal) __asm__("FUN_09033a30");

private:
    int m_4[4];
};

class CSyncSourceRequestList {
public:
    void push(CSyncSourceRequest *const &request) __asm__("FUN_0805f580");
};

class CSyncSinkJobTable {
public:
    CSyncJobList jobs() __asm__("FUN_09043f80");
};

class CSyncSinkJob {
public:
    int id() const __asm__("FUN_090455c0");
    int state() const __asm__("FUN_090455e0");
    int kind() const __asm__("FUN_09045710");
    CSyncSinkChannels *sink() __asm__("FUN_090455d0");
    CSyncSinkResourceDescriptor *source() __asm__("FUN_0904572c");
    CSyncJobList &jobs() __asm__("FUN_0904580c");
};

struct CSyncSinkState {
    unsigned short m_0;
    unsigned char m_2;
    CSyncSinkJob *m_4;
    CSyncJobTable *m_8;
    CSyncSinkJob *m_12;
    CSyncSinkJob *m_16;
    CSyncDevice *m_20;
};

struct CSyncSinkEntry {
    unsigned m_key;
    CSyncSinkState *m_sink;
};

class CSyncSinkMap {
public:
    CSyncSinkMap();
    ~CSyncSinkMap();
    int count() const { return m_count; }
    int indexOf(const unsigned &key) const __asm__("FUN_09037bb8");
    CSyncSinkEntry &at(int index) __asm__("FUN_09037328");
    int insert(const unsigned &key, CSyncSinkState *const &sink) __asm__("FUN_090386ac");
    void remove(int index) __asm__("FUN_090379a0");

private:
    int m_count;
    int m_4[6];
};

class CSyncConnectorClient {
public:
    CSyncConnectorClient();
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
};

class CGSyncSinkSRM : public CSyncChannelBase, public CSyncConnectorClient {
public:
    CGSyncSinkSRM(int device, CSyncDeviceTable *devices, int source, int sink, int width);
    virtual ~CGSyncSinkSRM();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    void handleReset(unsigned address) __asm__("FUN_09037348");
    void handleQD(unsigned address) __asm__("FUN_09037400");
    void handleConnRes(unsigned address, unsigned sink, int success) __asm__("FUN_09037c08");
    void handleDisconnRes(unsigned address, unsigned sink, int success) __asm__("FUN_09037cfc");
    int determineSubRequests(CSyncSinkJob *job, CSyncSourceRequestList &requests) __asm__("FUN_09037720");
    CSyncJobTable *jobTable(CSyncSinkResourceDescriptor *source) __asm__("FUN_090386e8");
    void allocate(CSyncSinkJob *job) __asm__("FUN_09037fdc");
    void deallocate(CSyncSinkJob *job) __asm__("FUN_09037dcc");
    CSyncSinkJob *findJob(CSyncSinkResourceDescriptor *source, int kind) __asm__("FUN_09038378");

private:
    int blockOf(CSyncDevice *device) __asm__("FUN_09037158");
    int instanceOf(CSyncDevice *device) __asm__("FUN_09037184");

    CSyncSinkMap m_64;
    CSyncDeviceTable *m_92;
};

#endif
