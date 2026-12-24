#ifndef CJOBLIST_H
#define CJOBLIST_H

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

    int m_id;
    CJobLink m_link;
};

class CJobIterator {
public:
    CJobIterator(IJob *job);
    CJobIterator(const CJobIterator &other);

    CJobIterator &operator++() __asm__("FUN_08227e48");
    IJob *&operator*() __asm__("FUN_08227846");
    IJob *operator->() __asm__("FUN_08227836");
    bool operator!=(const CJobIterator &other) __asm__("FUN_08227e08");

    IJob *m_job;
    IJob *m_next;
};

class CJobList {
public:
    bool isEmpty() const __asm__("FUN_08227822");
    void insert(IJob *job) __asm__("FUN_08227a84");
    IJob *popFront() __asm__("FUN_08227a08");
    int popBack() __asm__("FUN_08227e94");
    CJobIterator begin() __asm__("FUN_08227d88");
    CJobIterator end() __asm__("FUN_08227e68");
    CJobIterator erase(CJobIterator position) __asm__("FUN_08227f00");

private:
    IJob *m_first;
    IJob *m_last;
    int m_count;
};

#endif
