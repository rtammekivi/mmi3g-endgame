#ifndef MOSTMESSAGE_H
#define MOSTMESSAGE_H

class CHBMessageStream;

class MOSTHeader {
public:
    MOSTHeader(int control, int fblock, int instance, int functionId, int opType, unsigned short length);
    ~MOSTHeader();

private:
    int m_0[3];
};

class MOSTMessage {
public:
    MOSTMessage(const MOSTHeader &header, const CHBMessageStream &data, int retries, int priority);
    ~MOSTMessage();

private:
    int m_0[11];
};

class CHBThreadAddress {
public:
    CHBThreadAddress(int threadId, int flags);
    ~CHBThreadAddress() {}

private:
    int m_0[2];
};

class CHBQueueAddress {
public:
    CHBQueueAddress(unsigned short queueId, int flags);
    ~CHBQueueAddress() {}

private:
    int m_0[2];
};

class CHBMessageEvent {
public:
    static CHBMessageEvent *create(const MOSTMessage &message) __asm__("FUN_08065548");
    void post(const CHBThreadAddress &sender, const CHBQueueAddress &receiver) __asm__("FUN_08073964");
};

int hbThreadId() __asm__("FUN_08083014");

inline CHBThreadAddress currentThread()
{
    return CHBThreadAddress(hbThreadId(), 0);
}

inline CHBQueueAddress queueAddress(unsigned short queueId)
{
    return CHBQueueAddress(queueId, 0);
}

#endif
