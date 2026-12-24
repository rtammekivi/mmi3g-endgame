#ifndef CHBIPCPROTOCOL_H
#define CHBIPCPROTOCOL_H

#pragma interface

class CHBMutexSemaphore {
public:
    CHBMutexSemaphore(int isRecursive, int isShared) __asm__("FUN_080847d8");
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0[2];
};

class CHBCountingSemaphore {
public:
    CHBCountingSemaphore(int isShared, int count) __asm__("FUN_08084800");
    int wait(int timeout) __asm__("FUN_080804bc");
    void post() __asm__("FUN_08080678");

private:
    int m_0[8];
};

struct CHBIpcTelegram {
    unsigned char *m_data;
    unsigned short m_size;
};

class CHBIpcTelegramList {
public:
    int count() const { return m_count; }
    CHBIpcTelegram *&at(int index) __asm__("FUN_0805f3e4");
    void append(CHBIpcTelegram *const &telegram) __asm__("FUN_0805f580");
    void push(CHBIpcTelegram *telegram) { append(telegram); }
    void remove(int first, int last) __asm__("FUN_080772e0");

private:
    int m_count;
    int m_4[3];
};

class CHBIpcProtocolClient {
public:
    virtual int onReceived(int type, unsigned char size, const unsigned char *data) = 0;
    virtual void onSent(int result, void *data, unsigned short size) = 0;
    virtual ~CHBIpcProtocolClient();
};

class CHBIpcProtocol {
public:
    CHBIpcProtocol();
    int init(int channel, int frameSize, CHBIpcProtocolClient *client, int transmitPriority, int receivePriority)
        __asm__("FUN_093ca110");
    int send(unsigned short size, unsigned char *data, int isUrgent) __asm__("FUN_093ca948");

private:
    int startThread(void *(*thread)(CHBIpcProtocol *), int priority, void *argument) __asm__("FUN_093ca038");
    void transmitFrame(unsigned char *frame, int size, unsigned char header) __asm__("FUN_093c9f78");
    int enqueue(unsigned short size, unsigned char *data, int isUrgent) __asm__("FUN_093ca8b0");
    CHBIpcTelegram *firstTelegram(int waitMode) __asm__("FUN_093ca5b0");
    void removeFirstTelegram() __asm__("FUN_093ca620");
    static void *receiveThread(CHBIpcProtocol *protocol) __asm__("FUN_093ca218");
    static void *transmitThread(CHBIpcProtocol *protocol) __asm__("FUN_093ca680");

    signed char m_transmitCounter;
    signed char m_1;
    int m_channel;
    CHBMutexSemaphore m_mutex;
    int m_receiveThread;
    int m_transmitThread;
    int m_frameSize;
    CHBCountingSemaphore m_semaphore;
    CHBIpcProtocolClient *m_client;
    CHBIpcTelegramList m_telegrams;
    int m_maxTelegrams;
};

#endif
