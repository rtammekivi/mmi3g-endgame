/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CJobIteratorC1EP4IJob=0x08227d5c _ZN12CJobIteratorC1ERKS_=0x08227dc8 */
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

CJobIterator CJobList::begin()
{
    return CJobIterator(m_first);
}

CJobIterator CJobList::end()
{
    CJobIterator last(m_last);
    ++last;
    return last;
}

CJobIterator CJobList::erase(CJobIterator position)
{
    if (isEmpty())
        return end();
    if (!position.m_job->m_link.getPrevious()) {
        popFront();
        return begin();
    }
    if (!position.m_job->m_link.getNext()) {
        popBack();
        return end();
    }
    CJobIterator next(position.m_job->m_link.getNext());
    position.m_job->m_link.getNext()->m_link.setPrevious(position.m_job->m_link.getPrevious());
    position.m_job->m_link.getPrevious()->m_link.setNext(position.m_job->m_link.getNext());
    position.m_job->m_link.setNext(0);
    position.m_job->m_link.setPrevious(0);
    if (--m_count == 0) {
        m_last = 0;
        m_first = 0;
    }
    return CJobIterator(next);
}
