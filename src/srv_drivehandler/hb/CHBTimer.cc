/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: __udivdi3_i4=0x08074640 _ZdlPv=0x08054dcc _ZnwjRK9nothrow_t=0x080550b4 _ZN13CHBTimerQueueC1Ej=0x0805f280 _Znwj=0x080550a0 */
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
extern const char nothrowData[] __asm__("d_0807703e");
void *operator new(unsigned size, const nothrow_t &) throw();
void *operator new(unsigned size);
void operator delete(void *p);

typedef int (*CHBTimerCompare)(const CHBTimerData *a, const CHBTimerData *b);
int hbTimerCompare(const CHBTimerData *a, const CHBTimerData *b) __asm__("FUN_0805f244");
int hbTimerSearch(CHBTimerData **data, int count, const CHBTimerData *key, CHBTimerCompare compare) __asm__("FUN_0805f2c0");

class CHBTimerQueue {
public:
    void remove(CHBTimerData *timer) __asm__("FUN_0809aabc");
    void insert(CHBTimerData *timer) __asm__("FUN_0805f32c");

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
    void update() __asm__("FUN_0805d1b0");
    void disarm() __asm__("FUN_0805d16c");

private:
    int m_0;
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

int hbTickCount() __asm__("FUN_0805cfec");
CHBTimerManager *hbTimerManager() __asm__("FUN_08094a18");
CHBDispatcher *hbDispatcher() __asm__("FUN_0804f088");
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
bool hbTimerExpired(void *msg, CHBTimer *timer) __asm__("FUN_080949e8");
CHBTimerEvent *hbTimerEvent(void *msg) __asm__("FUN_080949c4");
int hbTimerEquals(CHBTimer *a, CHBTimer *b) __asm__("FUN_080949b0");
unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_08057134");
unsigned long long hbClockStart(unsigned long long *time) __asm__("FUN_0805ed24");
unsigned long long hbClockGet(int id) __asm__("FUN_080570b8");
int hbPulseArm(CHBChannel *channel, int pulse, int ms, void (*handler)(), void *owner) __asm__("FUN_08056080");
extern const char sourceFileClock[] __asm__("s_08077618");
extern const char msgDisarmFailed[] __asm__("s_08077f4c");
extern int s_clockStarted __asm__("d_0807faf8");
extern unsigned long long s_clockStart __asm__("d_080807d4");
void hbTimerPulse() __asm__("FUN_0805d044");
void hbFatal(int code, const char *fmt, ...) __asm__("FUN_08058c74") __attribute__((noreturn));
extern const char sourceFileTimer[] __asm__("s_093d7b1c");
extern const char sourceFileTimerManager[] __asm__("s_08077f6c");
extern const char msgArmFailed[] __asm__("s_08077f80");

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
