/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN11CHBTimerKeyC1EP12CHBTimerData=0x0805f6ae _ZN11CHBTimerKeyD1Ev=0x0805f6be */
struct CHBTimerData {
    int m_0;
    int m_interval;
    int m_due;
    int m_singleShot;
};

class CHBTimer;

struct CHBChannel {
    int m_0;
    int m_4;
    int m_coid;
};

class CHBTimerQueue {
public:
    void insert(CHBTimerData *timer) __asm__("FUN_0805f32c");
    int expire(unsigned now, void *receiver) __asm__("FUN_0805f4ac");

    CHBTimerQueue(unsigned capacity);
    CHBTimerData *last() const
    {
        CHBTimerData *timer = 0;
        if (m_count)
            timer = m_data[m_count - 1];
        return timer;
    }

private:
    unsigned m_count;
    unsigned m_capacity;
    CHBTimerData **m_data;
};

class CHBTimerManager {
public:
    void update() __asm__("FUN_0805d1b0");
    void disarm() __asm__("FUN_0805d16c");
    void expire() __asm__("FUN_0805d270");

private:
    void *m_receiver;
    CHBTimerQueue m_queue;
    int m_pulse;
    unsigned m_flags;
    int m_armed;
    CHBChannel *m_channel;
};

int hbTickCount() __asm__("FUN_0805cfec");
void hbTimersExpired(void *receiver) __asm__("FUN_0804ef64");

struct CHBTimerMark {
    ~CHBTimerMark() {}
};

struct CHBTimerKey {
    CHBTimerKey(CHBTimerData *timer);
    ~CHBTimerKey();

    CHBTimerData *m_timer;
};

class CHBTimerMessage {
public:
    static CHBTimerMessage *create(const CHBTimerKey &key) __asm__("FUN_0805f474");
    virtual ~CHBTimerMessage();
    virtual void vf08();
    virtual void send();

    int m_id;
};

extern const int timerForever __asm__("d_0807848c");

int CHBTimerQueue::expire(unsigned now, void *receiver)
{
    int count = 0;
    CHBTimerData *timer = last();
    while (timer && (unsigned)timer->m_due <= now) {
        CHBTimerMark mark;
        CHBTimerMessage *message = CHBTimerMessage::create(CHBTimerKey(timer));
        message->m_id = timer->m_0;
        message->send();
        m_count--;
        if (timer->m_singleShot != timerForever)
            timer->m_singleShot--;
        timer->m_due += timer->m_interval;
        if (timer->m_singleShot)
            insert(timer);
        count++;
        timer = last();
    }
    return count;
}

void CHBTimerManager::expire()
{
    if (m_flags & 1) {
        m_armed = 0;
        m_flags &= ~1;
        int expired = m_queue.expire(hbTickCount(), m_receiver);
        update();
        if (expired)
            hbTimersExpired(m_receiver);
    }
}
