/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CHBConditionD1Ev=0x08056e10 */
struct pthread_mutex_t;
struct pthread_cond_t;
extern "C" int pthread_cond_destroy(pthread_cond_t *condition);
extern "C" int pthread_mutex_destroy(pthread_mutex_t *mutex);

struct CHBCondition {
    ~CHBCondition();

    int m_state;
    int m_mutex[2];
    int m_condition[2];
    int m_waiters;
    int m_signals;
    int m_broadcast;
};

CHBCondition::~CHBCondition()
{
    pthread_cond_destroy((pthread_cond_t *)m_condition);
    pthread_mutex_destroy((pthread_mutex_t *)m_mutex);
    m_broadcast = 0;
    m_waiters = 0;
    m_signals = 0;
    m_state = 0;
}
