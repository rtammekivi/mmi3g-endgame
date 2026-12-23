/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x0804584c _ZN9W08049a84C1ERKS_=0x080499f0 _ZN9W08049a84aSERKS_=0x08049860 */
void *operator new(unsigned int n) throw();

struct W08049a84 {
    unsigned char type;
    unsigned char m1[3];
    int m4[6];
    W08049a84 *next;

    W08049a84(const W08049a84 &other);
    W08049a84 &operator=(const W08049a84 &other);
};

struct MessageQueue {
    int m_count;
    W08049a84 *m_head;
    W08049a84 *m_tail;

    int count() const { return m_count; }
};

struct Mutex {
    int m[2];
};

struct Semaphore {
    int m[8];
};

void lock(Mutex *mutex) __asm__("FUN_080459e4");
void unlock(Mutex *mutex) __asm__("FUN_08045a3c");
W08049a84 *pop(MessageQueue *queue) __asm__("FUN_08049f04");
void push(MessageQueue *queue, W08049a84 *message) __asm__("FUN_08049fd4");
void signal(Semaphore *semaphore) __asm__("FUN_080469a4");

struct MutexLock {
    Mutex *m_mutex;

    MutexLock(Mutex *mutex) : m_mutex(mutex) { lock(m_mutex); }
    ~MutexLock() { unlock(m_mutex); }
};

struct M08049f30 {
    void *m0;
    MessageQueue m_low;
    MessageQueue m_high;
    Mutex m_mutex;
    Semaphore m_available;
    int m68;
    int m_lowLimit;
    int m_lost;
    int m_keepOldest;
    int m84;

    void post(const W08049a84 &message) __asm__("FUN_0804a04c");
    int enqueue(W08049a84 *message, MessageQueue *queue) __asm__("FUN_0804a004");
};

void M08049f30::post(const W08049a84 &message)
{
    int wake = 0;
    switch (message.type) {
    default:
        wake = enqueue(new W08049a84(message), &m_high);
        break;
    case 17:
    case 38:
        if (m_lowLimit == 0 || m_low.count() < m_lowLimit) {
            wake = enqueue(new W08049a84(message), &m_low);
        } else {
            if (m_keepOldest == 0) {
                MutexLock guard(&m_mutex);
                W08049a84 *oldest = pop(&m_low);
                if (oldest) {
                    *oldest = message;
                    push(&m_low, oldest);
                }
            }
            m_lost++;
        }
        break;
    }
    if (wake)
        signal(&m_available);
}
