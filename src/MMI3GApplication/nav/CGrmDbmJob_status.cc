/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface

void navTrace(void *trace, const char *format, ...) __asm__("FUN_08e832b0");

extern char jobTrace[] __asm__("d_09b0dac8");
extern const char formatJobReturnStatus[] __asm__("s_0941d990");

class CGrmDbmJob {
public:
    void setJobReturnStatus(int status, int error) __asm__("FUN_0820c688");

private:
    void *m_vtable;
    int m_type;
    const char *m_name;
    int m_status;
    int m_error;
    int m_finished;
};

void CGrmDbmJob::setJobReturnStatus(int status, int error)
{
    navTrace(jobTrace, formatJobReturnStatus, m_name, status, error);
    m_status = status;
    m_error = error;
    m_finished = 1;
}

class CGrmJobSlot {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void cancel(int reason);
    virtual void slot3();
    virtual void slot4();
    virtual int jobId();
    int isActive() __asm__("FUN_08217baa");

private:
    char m_slot[16864];
};

class CGrmJobTable {
public:
    void cancel(int reason, unsigned index, int jobId) __asm__("FUN_08218108");

private:
    char m_table[68];
    CGrmJobSlot m_slots[8];
};

void CGrmJobTable::cancel(int reason, unsigned index, int jobId)
{
    if (index <= 7) {
        CGrmJobSlot &slot = m_slots[index];
        if (slot.isActive() && jobId == slot.jobId())
            slot.cancel(reason);
    }
}
