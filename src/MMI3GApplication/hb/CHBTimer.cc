/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CHBTimerKeyC1EP12CHBTimerData=0x0809ae9e _ZN11CHBTimerKeyD1Ev=0x0809aeae __udivdi3_i4=0x0804c428 memmove=0x0804929c memcpy=0x08049910 _ZdlPv=0x0807e414 _ZnwjRK9nothrow_t=0x0807e74c _ZN13CHBTimerQueueC1Ej=0x0809aa10 _Znwj=0x0807e738 memset=0x0804b7cc MsgSend_r=0x08049a7c __get_errno_ptr=0x0804acc0 */
struct CHBTimerData {
    int m_0;
    int m_interval;
    int m_due;
    int m_singleShot;
};

class CHBTimer;

extern "C" void *memmove(void *dst, const void *src, unsigned n);
extern "C" void *memcpy(void *dst, const void *src, unsigned n);
extern "C" void *memset(void *dst, int c, unsigned n);
extern "C" int MsgSend_r(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes);
extern "C" int *__get_errno_ptr() __attribute__((__const__));

struct CHBChannel {
    int m_0;
    int m_4;
    int m_coid;
};

struct CHBPulseMsg {
    int m_type;
    int m_code;
    int m_value;
    int m_12;
    int m_16;
    void (*m_handler)();
    void *m_owner;
};

struct nothrow_t {};
extern const char nothrowData[] __asm__("d_093d592e");
void *operator new(unsigned size, const nothrow_t &) throw();
void *operator new(unsigned size);
void operator delete(void *p);

typedef int (*CHBTimerCompare)(const CHBTimerData *a, const CHBTimerData *b);
int hbTimerCompare(const CHBTimerData *a, const CHBTimerData *b) __asm__("FUN_0809a9d4");
int hbTimerSearch(CHBTimerData **data, int count, const CHBTimerData *key, CHBTimerCompare compare) __asm__("FUN_0809aa50");

class CHBTimerQueue {
public:
    void remove(CHBTimerData *timer) __asm__("FUN_0809aabc");
    void insert(CHBTimerData *timer) __asm__("FUN_0809ab1c");
    int expire(unsigned now, void *receiver) __asm__("FUN_0809ac9c");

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
    void start(CHBTimerData *timer, int ms, int singleShot) __asm__("FUN_080946c8");
    void stop(CHBTimer *timer) __asm__("FUN_08094698");
    void update() __asm__("FUN_080945d8");
    void disarm() __asm__("FUN_08094594");
    void expire() __asm__("FUN_0809472c");

private:
    void *m_receiver;
    CHBTimerQueue m_queue;
    int m_pulse;
    unsigned m_flags;
    int m_armed;
    CHBChannel *m_channel;
};

struct CHBTimerEvent {
    char m_0[20];
    CHBTimer *m_timer;
};

typedef bool (*CHBTimerCallback)(void *msg, CHBTimer *timer);

class CHBDispatcher {
public:
    void cancel(CHBTimerData *data, CHBTimerCallback *callback, CHBTimer *timer) __asm__("FUN_08076c10");
};

class CHBTimer {
public:
    void stop() __asm__("FUN_08094a38");

private:
    CHBTimerData *m_data;
};

int hbTickCount() __asm__("FUN_08094414");
void hbTimersExpired(void *receiver) __asm__("FUN_08076938");
CHBTimerManager *hbTimerManager() __asm__("FUN_08094a18");
CHBDispatcher *hbDispatcher() __asm__("FUN_08076a5c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
bool hbTimerExpired(void *msg, CHBTimer *timer) __asm__("FUN_080949e8");
CHBTimerEvent *hbTimerEvent(void *msg) __asm__("FUN_080949c4");
int hbTimerEquals(CHBTimer *a, CHBTimer *b) __asm__("FUN_080949b0");
unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_080807f0");
unsigned long long hbClockStart(unsigned long long *time) __asm__("FUN_080966e4");
unsigned long long hbClockGet(int id) __asm__("FUN_08080730");
int hbPulseArm(CHBChannel *channel, int pulse, int ms, void (*handler)(), void *owner) __asm__("FUN_0807f718");
extern const char sourceFileClock[] __asm__("s_093d5f08");
extern const char msgDisarmFailed[] __asm__("s_093d7a60");
extern int s_clockStarted __asm__("d_09a318ac");
extern unsigned long long s_timeBase __asm__("d_09a6b8fc");
void hbStartTimeBase() __asm__("FUN_0809677c");
extern unsigned long long s_clockStart __asm__("d_09a6b904");
void hbTimerPulse() __asm__("FUN_0809446c");
void hbFatal(int code, const char *fmt, ...) __asm__("FUN_08082470") __attribute__((noreturn));
extern const char sourceFileTimer[] __asm__("s_093d7b1c");
extern const char sourceFileTimerManager[] __asm__("s_093d7a80");
extern const char msgArmFailed[] __asm__("s_093d7a94");

int hbTickCount()
{
    return (hbClockTime(0) - hbClockStart(0) + 999999) / 1000000;
}

void CHBTimerManager::update()
{
    CHBTimerData *first = m_queue.last();
    if (first) {
        int due = first->m_due;
        if (due == 0)
            hbAssertFailed(184, sourceFileTimerManager);
        if (m_armed != due && !(m_flags & 1)) {
            int target = first->m_due;
            int ms = target - hbTickCount();
            if (ms <= 0)
                ms = 1;
            if (!hbPulseArm(m_channel, m_pulse, ms, hbTimerPulse, this))
                hbFatal(0, msgArmFailed, m_pulse);
            m_armed = due;
        }
    } else {
        if (m_armed != 0) {
            disarm();
            m_armed = 0;
        }
        m_flags &= ~1;
    }
}

bool hbTimerExpired(void *msg, CHBTimer *timer)
{
    if (hbTimerEquals(hbTimerEvent(msg)->m_timer, timer))
        return true;
    return false;
}

void CHBTimerManager::start(CHBTimerData *timer, int ms, int singleShot)
{
    m_queue.remove(timer);
    int due = hbTickCount() + ms;
    timer->m_interval = ms;
    if (due == 0)
        due = 1;
    timer->m_due = due;
    timer->m_singleShot = singleShot;
    m_queue.insert(timer);
    update();
}

void CHBTimer::stop()
{
    CHBTimerManager *manager = hbTimerManager();
    if (manager == 0) {
        hbAssertFailed(128, sourceFileTimer);
        return;
    }
    if (m_data->m_singleShot) {
        CHBDispatcher *dispatcher = hbDispatcher();
        if (dispatcher) {
            CHBTimerCallback callback = hbTimerExpired;
            dispatcher->cancel(m_data, &callback, this);
        }
    }
    manager->stop(this);
}

int hbTimerCompare(const CHBTimerData *a, const CHBTimerData *b)
{
    int result = -1;
    if (a->m_due == b->m_due)
        result = 0;
    else if ((unsigned)a->m_due > (unsigned)b->m_due)
        result = 1;
    int tie = result == 0 && a != b;
    if (tie) {
        result = -1;
        if (a > b)
            result = 1;
    }
    return result;
}

CHBTimerQueue::CHBTimerQueue(unsigned capacity) : m_count(0), m_capacity(capacity)
{
    m_data = (CHBTimerData **)operator new(capacity * sizeof(CHBTimerData *));
}

int hbTimerSearch(CHBTimerData **data, int count, const CHBTimerData *key, CHBTimerCompare compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(data[first + half], key) > 0) {
            rest++;
            count -= rest;
            first += rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

void CHBTimerQueue::remove(CHBTimerData *timer)
{
    if (m_count != 0) {
        unsigned index = hbTimerSearch(m_data, m_count, timer, hbTimerCompare);
        if (index < m_count && m_data[index] == timer) {
            memmove(&m_data[index], &m_data[index + 1], (m_count - index - 1) * sizeof(CHBTimerData *));
            m_count--;
        }
    }
}

void CHBTimerQueue::insert(CHBTimerData *timer)
{
    unsigned index = hbTimerSearch(m_data, m_count, timer, hbTimerCompare);
    if (index != m_count && m_data[index] == timer)
        return;
    unsigned offset = index * sizeof(CHBTimerData *);
    if (m_count == m_capacity) {
        m_capacity = m_count * 2;
        char *data = (char *)operator new(m_capacity * sizeof(CHBTimerData *), *(const nothrow_t *)(nothrowData + 2));
        memcpy(data, m_data, offset);
        memcpy(data + offset + sizeof(CHBTimerData *), (char *)m_data + offset, (m_count - index) * sizeof(CHBTimerData *));
        operator delete(m_data);
        m_data = (CHBTimerData **)data;
    } else {
        memmove((char *)m_data + offset + sizeof(CHBTimerData *), (char *)m_data + offset, (m_count - index) * sizeof(CHBTimerData *));
    }
    m_data[index] = timer;
    m_count++;
}

int hbPulseArm(CHBChannel *channel, int pulse, int ms, void (*handler)(), void *owner)
{
    int err = 0;
    if (pulse != 0x7fffffff) {
        CHBPulseMsg msg;
        memset(&msg, 0, sizeof(msg));
        msg.m_type = 3;
        msg.m_code = pulse;
        msg.m_value = ms;
        msg.m_handler = handler;
        msg.m_owner = owner;
        do {
            err = MsgSend_r(channel->m_coid, &msg, sizeof(msg), 0, 0);
            if (err != 0) {
                err = err < 0 ? -err : err;
                *__get_errno_ptr() = err;
            }
        } while (err == 4);
    }
    return err == 0;
}

unsigned long long hbClockTime(unsigned long long *time)
{
    unsigned long long now = hbClockGet(2);
    int *errnoPtr = __get_errno_ptr();
    int saved = *errnoPtr;
    if (now == 0)
        hbAssertFailed(199, sourceFileClock);
    *errnoPtr = saved;
    if (time)
        *time = now;
    return now;
}

unsigned long long hbClockStart(unsigned long long *time)
{
    if (!s_clockStarted) {
        hbClockTime(&s_clockStart);
        s_clockStarted = 1;
    }
    if (time)
        *time = s_clockStart;
    return s_clockStart;
}

void CHBTimerManager::disarm()
{
    if (!hbPulseArm(m_channel, m_pulse, -1, 0, 0))
        hbFatal(0, msgDisarmFailed, m_pulse);
}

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
    static CHBTimerMessage *create(const CHBTimerKey &key) __asm__("FUN_0809ac64");
    virtual ~CHBTimerMessage();
    virtual void vf08();
    virtual void send();

    int m_id;
};

extern const int timerForever __asm__("d_093d7ab4");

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

void hbStartTimeBase()
{
    s_timeBase = hbClockStart(0);
}
