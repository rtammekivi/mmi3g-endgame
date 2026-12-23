#ifndef CHBWORKERTHREAD_H
#define CHBWORKERTHREAD_H

#pragma interface

void **hbThreadSlot(int key) __asm__("FUN_080577b0");

struct CHBSemaphoreData {
    int m_0[8];
};

extern const CHBSemaphoreData semaphoreInit __asm__("d_080775d0");

class CHBSemaphore {
public:
    CHBSemaphore() : m_data(semaphoreInit) {}
    void create(int count, int a, int max) __asm__("FUN_08056d08");
    void destroy() __asm__("FUN_08056e10");
    int wait(int timeout) __asm__("FUN_08056e44");

private:
    CHBSemaphoreData m_data;
};

template <class T> class CHBThreadLocal {
public:
    T *get() const { return *(T **)hbThreadSlot(m_key); }
    void set(T *const &value);

private:
    char m_0[12];
    int m_key;
};

class CHBRunnable {
public:
    CHBRunnable();
    virtual ~CHBRunnable();
    virtual int execute() = 0;
    virtual void stop() = 0;
    void enter() __asm__("FUN_0805979c");
    void leave() __asm__("FUN_08059782");

private:
    int m_4;
};

class CHBWorkerBase : public CHBRunnable {
public:
    CHBWorkerBase();
    virtual ~CHBWorkerBase();
};

class CHBWorkerThread : public CHBWorkerBase {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();
    virtual int execute();
    virtual void stop();

private:
    CHBSemaphore m_event;
    int m_running;
};

#endif
