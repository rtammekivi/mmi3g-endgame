/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHBRemoteEventC2Ev=0x08076060 _ZN24CHBTerminateRequestEventC1ER14CHBInputStream=0x080922e8 _ZTV24CHBTerminateRequestEvent=0x093d77ac _ZN25CHBErrorNotificationEventC1ER14CHBInputStream=0x080926d4 _ZTV25CHBErrorNotificationEvent=0x093d7808 _ZN33CHBComponentLoadNotificationEventC1ER14CHBInputStream=0x08092ba0 _ZTV33CHBComponentLoadNotificationEvent=0x093d7864 _ZN14CHBRemoteEventC2ER14CHBInputStream=0x08076084 _ZN22CHBComponentLoadStatusC1Ev=0x08092a34 memset=0x0804b7cc */
#pragma interface

extern "C" void *memset(void *memory, int value, unsigned size);

enum { NO_THREAD = 0x7fff };

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual int read(void *data, unsigned size);
    CHBInputStream &operator>>(unsigned short &value) __asm__("FUN_0805e99c");
};

class CHBRemoteEvent {
public:
    CHBRemoteEvent();
    CHBRemoteEvent(CHBInputStream &stream);
    virtual ~CHBRemoteEvent();
    CHBInputStream &readHeader(CHBInputStream &stream) __asm__("FUN_0807613c");

private:
    int m_4[4];
};

enum { TERMINATE_DEFAULT = 1 };

struct CHBTerminateReason {
    CHBTerminateReason(int reason) : m_reason(reason) {}

    int m_reason;
};

CHBInputStream &operator>>(CHBInputStream &stream, CHBTerminateReason &reason) __asm__("FUN_0809221c");

class CHBTerminateRequestEvent : public CHBRemoteEvent {
public:
    CHBTerminateRequestEvent(CHBInputStream &stream);
    virtual ~CHBTerminateRequestEvent();

private:
    unsigned short m_threadId;
    CHBTerminateReason m_reason;
};

CHBTerminateRequestEvent::CHBTerminateRequestEvent(CHBInputStream &stream)
    : m_threadId(NO_THREAD), m_reason(TERMINATE_DEFAULT)
{
    readHeader(stream) >> m_threadId >> m_reason;
}

struct CHBErrorNotification {
    CHBErrorNotification() { memset(this, 0, sizeof(*this)); }

    int m_0[3];
};

class CHBErrorNotificationEvent : public CHBRemoteEvent {
public:
    CHBErrorNotificationEvent(CHBInputStream &stream);
    virtual ~CHBErrorNotificationEvent();

private:
    CHBErrorNotification m_notification;
};

CHBErrorNotificationEvent::CHBErrorNotificationEvent(CHBInputStream &stream)
{
    readHeader(stream);
    stream.read(&m_notification, sizeof(m_notification));
}

class CHBComponentLoadStatus {
public:
    CHBComponentLoadStatus();

private:
    const char *m_component;
    const char *m_status;
};

CHBInputStream &operator>>(CHBInputStream &stream, CHBComponentLoadStatus &status) __asm__("FUN_08092aa4");

class CHBComponentLoadNotificationEvent : public CHBRemoteEvent {
public:
    CHBComponentLoadNotificationEvent(CHBInputStream &stream);
    virtual ~CHBComponentLoadNotificationEvent();

private:
    unsigned short m_threadId;
    CHBComponentLoadStatus m_status;
};

CHBComponentLoadNotificationEvent::CHBComponentLoadNotificationEvent(CHBInputStream &stream)
    : CHBRemoteEvent(stream), m_threadId(NO_THREAD)
{
    stream >> m_threadId;
    stream >> m_status;
}
