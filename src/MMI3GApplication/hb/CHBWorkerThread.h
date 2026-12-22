#ifndef CHBWORKERTHREAD_H
#define CHBWORKERTHREAD_H

#pragma interface

void **hbThreadSlot(int key) __asm__("FUN_08080f34");

struct CHBSemaphoreData {
    int m_0[8];
};

extern const CHBSemaphoreData semaphoreInit __asm__("d_093d5ec0");

class CHBSemaphore {
public:
    CHBSemaphore() : m_data(semaphoreInit) {}
    void create(int count, int a, int max) __asm__("FUN_08080380");
    void destroy() __asm__("FUN_08080488");
    int wait(int timeout) __asm__("FUN_080804bc");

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
    void enter() __asm__("FUN_08082f98");
    void leave() __asm__("FUN_08082f7e");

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
