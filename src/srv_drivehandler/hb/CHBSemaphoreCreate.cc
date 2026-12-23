/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
struct pthread_mutex_t;
struct pthread_cond_t;
struct pthread_mutexattr_t {
    int m_0[8];
};
struct pthread_condattr_t {
    int m_0[8];
};

extern "C" {
int pthread_mutexattr_init(pthread_mutexattr_t *attributes);
int pthread_mutexattr_setpshared(pthread_mutexattr_t *attributes, int shared);
int pthread_mutexattr_destroy(pthread_mutexattr_t *attributes);
int pthread_condattr_init(pthread_condattr_t *attributes);
int pthread_condattr_setpshared(pthread_condattr_t *attributes, int shared);
int pthread_condattr_destroy(pthread_condattr_t *attributes);
int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attributes);
int pthread_mutex_destroy(pthread_mutex_t *mutex);
int pthread_cond_init(pthread_cond_t *condition, const pthread_condattr_t *attributes);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

static inline int sharing(bool shared)
{
    if (shared)
        return 1;
    return 0;
}

class CHBSemaphore {
public:
    void create(int count, int max, bool shared) __asm__("FUN_08056d08");

private:
    void setCreated(bool created, int max, int count)
    {
        if (created) {
            m_created = 1;
            m_max = max;
            m_count = count;
        }
    }

    int m_created;
    int m_mutex[2];
    int m_condition[2];
    int m_count;
    int m_max;
    int m_waiters;
};

void CHBSemaphore::create(int count, int max, bool shared)
{
    int created = false;
    int value = count;
    if (max > 0) {
        if (count < 0)
            value = 0;
        if (value > max)
            value = max;
        m_max = 0;
        m_count = 0;
        m_waiters = 0;
        pthread_mutexattr_t mutexAttributes;
        pthread_condattr_t conditionAttributes;
        if (!pthread_mutexattr_init(&mutexAttributes) && !pthread_condattr_init(&conditionAttributes)
            && !pthread_mutexattr_setpshared(&mutexAttributes, sharing(shared))
            && !pthread_condattr_setpshared(&conditionAttributes, sharing(shared))) {
            created = true;
            if (!pthread_mutex_init((pthread_mutex_t *)m_mutex, &mutexAttributes)) {
                if (pthread_cond_init((pthread_cond_t *)m_condition, &conditionAttributes)) {
                    pthread_mutex_destroy((pthread_mutex_t *)m_mutex);
                    created = false;
                }
            } else {
                created = false;
            }
            if (created)
                setCreated(created, max, value);
        }
        pthread_condattr_destroy(&conditionAttributes);
        pthread_mutexattr_destroy(&mutexAttributes);
    }
    if (!created)
        hbAssertFailed(123, "HBSemaphoreAccessQNX.cpp");
}
