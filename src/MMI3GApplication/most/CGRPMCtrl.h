#ifndef CGRPMCTRL_H
#define CGRPMCTRL_H

#include "CHBTrace.h"

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");

    int m_0[3];
    unsigned m_size;
    int m_16;
};

class CHBInputStream {
public:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
    const unsigned char *data() const __asm__("FUN_0807d964");
};

class CChannelList {
public:
    CChannelList(const CChannelList &other);
    ~CChannelList();
    int count() const { return m_count; }
    const unsigned char &at(int index) const __asm__("FUN_08085ef4");

private:
    int m_count;
    int m_4[3];
};

class CConnection {
public:
    virtual ~CConnection();
    unsigned address() const __asm__("FUN_09045450");
    unsigned source() const __asm__("FUN_09036f34");
    unsigned sink() const __asm__("FUN_09036f44");
    unsigned state() const __asm__("FUN_09036f54");
    CChannelList channels() const __asm__("FUN_09036fd0");
};

class CConnectionList {
public:
    CConnectionList();
    ~CConnectionList();
    int count() const { return m_count; }
    CConnection *&at(int index) __asm__("FUN_0805f3e4");

private:
    int m_count;
    int m_4[3];
};

class CSyncJob {
public:
    int id() const __asm__("FUN_090455c0");
    int state() const __asm__("FUN_090455e0");
    int kind() const __asm__("FUN_09045710");
};

class CGRPMDescriptor {
public:
    virtual ~CGRPMDescriptor();
    virtual int type();
    virtual void v3();
    virtual int parse(const unsigned char *data, unsigned size);
};

CSyncJob *createJob(CGRPMDescriptor *source, CGRPMDescriptor *sink, int application, int priority) __asm__("FUN_090458a4");

class CGResourceManager {
public:
    virtual void release(int job, int application);
    virtual void submit(CSyncJob *job);
    virtual void releaseAll(int application);
    virtual CGRPMDescriptor *createSource(int type);
    virtual CGRPMDescriptor *createSink(int type);
    virtual void v5();
    virtual CSyncJob *findJob(CGRPMDescriptor *source, int application);
    virtual int connections(int kind, CConnectionList &list);
};

class CMostMethod {
public:
    void setOpType(int opType) __asm__("FUN_08099b74");
    void setData(int value) __asm__("FUN_08099b90");
    void setReceiver(int receiver) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
};

class CRequestResourceMethod : public CMostMethod {
public:
    int application() __asm__("FUN_0904d464");
    int priority() __asm__("FUN_0904d480");
    int type() __asm__("FUN_0904d49c");
    CHBMemoryStream *descriptor() __asm__("FUN_0904d4b8");
    int setJob(int job) __asm__("FUN_0904d4d4");
};

class CReleaseResourceMethod : public CMostMethod {
public:
    int job() __asm__("FUN_0904d7a0");
    int application() __asm__("FUN_0904d7bc");
    int setJob(int job) __asm__("FUN_0904d7d8");
};

class CReleaseAllMethod : public CMostMethod {
public:
    int application() __asm__("FUN_0904dd5c");
    int setApplication(int application) __asm__("FUN_0904dd78");
};

class CQueryAllocationMethod : public CMostMethod {
public:
    int kind() __asm__("FUN_0904e044");
    int setKind(int kind) __asm__("FUN_0904e060");
    int setAllocation(const CHBMemoryStream &allocation) __asm__("FUN_0904e0b8");
};

class CJobStateProperty : public CMostMethod {
public:
    int setJob(int job) __asm__("FUN_0904da30");
    int setKind(int kind) __asm__("FUN_0904da88");
    int setState(int state) __asm__("FUN_0904dae0");
};

struct CGRPMMessage {
    int m_type;
    unsigned short m_4;
    unsigned short m_functionId;
    int m_8[2];
    int m_sender;
};

struct CGRPMEvent {
    const CGRPMMessage &message() const { return m_message; }

    int m_0[5];
    CGRPMMessage m_message;
};

class CGRPMCtrl {
public:
    virtual void sendJobStateStatus(int job, int kind, int state, int error);
    virtual ~CGRPMCtrl();
    virtual void processConnected(const CGRPMEvent &event);
    virtual void processDisconnected(const CGRPMEvent &event);
    virtual void processEvent(const CGRPMEvent &event);
    virtual void jobStateSent();

    void processRequestResource(const CGRPMEvent &event) __asm__("FUN_09041984");
    void processReleaseResource(const CGRPMEvent &event) __asm__("FUN_09041c9c");
    void processReleaseAll(const CGRPMEvent &event) __asm__("FUN_09041d88");
    void processQueryAllocation(const CGRPMEvent &event) __asm__("FUN_090422a8");

protected:
    int m_4[6];
    CGResourceManager *m_28;
    CRequestResourceMethod *m_32;
    CReleaseResourceMethod *m_36;
    CReleaseAllMethod *m_40;
    CQueryAllocationMethod *m_44;
    CJobStateProperty *m_48;
};

class CGRPMInfoConsumer {
public:
    virtual ~CGRPMInfoConsumer();
    virtual void processEvent(const CGRPMEvent &event) __asm__("FUN_090418d8");

private:
    int m_4[3];
    CGRPMCtrl *m_16;
};

#endif
