#ifndef CACASYNCJOBLIST_H
#define CACASYNCJOBLIST_H

class IJob;

struct CJobLink {
    IJob *getNext() __asm__("FUN_082278ae");
    IJob *getPrevious() __asm__("FUN_08227a74");
    void setPrevious(IJob *job) __asm__("FUN_082279e8");
    void setNext(IJob *job) __asm__("FUN_082279f8");

    IJob *m_previous;
    IJob *m_next;
};

class IJob {
public:
    virtual void start();
    virtual void suspend();
    virtual void resume();
    virtual void cancel();
    virtual void finish();
    virtual unsigned long getPriority();
    virtual int execute();
    virtual unsigned long getJobId();
    virtual void notify();
    virtual void release();

    bool isBefore(IJob *other) __asm__("FUN_0822f664");

    int m_id;
    CJobLink m_link;
};

class CACAsyncJobList {
public:
    struct iterator {
        iterator() : m_job(0), m_next(0) {}
        iterator(const iterator &other) : m_job(0), m_next(0) { assign(other); }

        void assign(const iterator &other) __asm__("FUN_08227dac");
        iterator &operator++() __asm__("FUN_08227e48");
        IJob *&operator*() __asm__("FUN_08227846");

        IJob *m_job;
        IJob *m_next;
    };

    void clear() __asm__("FUN_0822780c");
    bool isEmpty() const __asm__("FUN_08227822");
    void releaseAll() __asm__("FUN_082278c0");
    IJob *popFront() __asm__("FUN_08227a08");
    void insert(IJob *job) __asm__("FUN_08227a84");
    void popBack() __asm__("FUN_08227e94");

private:
    IJob *m_first;
    IJob *m_last;
    int m_count;
};

#endif
