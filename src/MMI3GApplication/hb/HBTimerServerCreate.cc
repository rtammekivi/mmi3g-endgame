/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fstrict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *data) __asm__("FUN_0807e3c4");
int *errnoLocation() __asm__("FUN_0804acc0");
int ChannelCreate(unsigned flags) __asm__("FUN_0804ba18");
int ConnectAttach(unsigned node, int process, int channel, unsigned index, int flags) __asm__("FUN_0804b4a0");
int ConnectDetach(int connection) __asm__("FUN_08049114");
int ChannelDestroy(int channel) __asm__("FUN_0804b91c");
int TimerCreate(int clock, const struct sigevent *event) __asm__("FUN_0804b820");
int TimerDestroy(int timer) __asm__("FUN_0804bc9c");

struct sigevent {
    int sigev_notify;
    int sigev_coid;
    int sigev_value;
    short sigev_code;
    short sigev_priority;
};

struct pthread_attr_t {
    int m_0[19];
};

struct sched_param {
    int sched_priority;
    int m_4[9];
};

int pthread_attr_init(pthread_attr_t *attributes) __asm__("FUN_08049210");
int pthread_attr_destroy(pthread_attr_t *attributes) __asm__("FUN_08049088");
int pthread_attr_getschedparam(const pthread_attr_t *attributes, sched_param *param) __asm__("FUN_0804d164");
int pthread_attr_setschedparam(pthread_attr_t *attributes, const sched_param *param) __asm__("FUN_0804ce8c");
int pthread_attr_setinheritsched(pthread_attr_t *attributes, int inherit) __asm__("FUN_0804aa58");
int pthread_attr_setschedpolicy(pthread_attr_t *attributes, int policy) __asm__("FUN_0804caf0");
int pthread_attr_setstacksize(pthread_attr_t *attributes, unsigned size) __asm__("FUN_0804b078");
int pthread_create(int *thread, const pthread_attr_t *attributes, void *(*run)(void *), void *data)
    __asm__("FUN_0804914c");
void *hbTimerThread(void *server) __asm__("FUN_0807eef8");

struct HBTimer {
    HBTimer *m_next;
    long long m_time __attribute__((packed));
    int m_id;
    int m_state;
    int (*m_expired)(void *data);
    void *m_data;
};

struct HBTimerServer {
    int m_thread;
    int m_channel;
    int m_connection;
    HBTimer *m_free;
    unsigned m_count;
    HBTimer m_timers[1];
};

static inline int rejected(int error)
{
    return error != 0;
}

static inline int startThread(HBTimerServer *server)
{
    pthread_attr_t attributes;
    sched_param param;
    pthread_attr_init(&attributes);
    pthread_attr_getschedparam(&attributes, &param);
    param.sched_priority = 63;
    int result;
    int error = 0;
    if (rejected(result = pthread_attr_setschedparam(&attributes, &param)) ||
        (result = pthread_attr_setinheritsched(&attributes, 2)) != 0)
        error = 1;
    int second = 0;
    if (error || (result = pthread_attr_setschedpolicy(&attributes, 2)) != 0)
        second = 1;
    error = 0;
    if (second || (result = pthread_attr_setstacksize(&attributes, 0x1000)) != 0)
        error = 1;
    do {
        result = pthread_create(&server->m_thread, &attributes, hbTimerThread, server);
    } while (result == 4);
    int failed = 0;
    if (error || (error = result))
        failed = 1;
    error = failed;
    if (failed)
        *errnoLocation() = result;
    pthread_attr_destroy(&attributes);
    return error;
}

HBTimerServer *hbCreateTimerServer(unsigned count) __asm__("FUN_0807f27c");
HBTimerServer *hbCreateTimerServer(unsigned count)
{
    unsigned more = 0;
    if (count > 1)
        more = count - 1;
    HBTimerServer *server = (HBTimerServer *)hbMalloc(more * sizeof(HBTimer) + sizeof(HBTimerServer));
    if (server) {
        bool failed = false;
        server->m_thread = 0;
        server->m_channel = -1;
        server->m_connection = -1;
        server->m_free = 0;
        if (count)
            server->m_free = &server->m_timers[count - 1];
        server->m_count = count;
        HBTimer *next = 0;
        for (unsigned i = 0; i < count; i++) {
            server->m_timers[i].m_next = next;
            server->m_timers[i].m_time = 0;
            server->m_timers[i].m_id = -1;
            server->m_timers[i].m_state = 0;
            server->m_timers[i].m_expired = 0;
            server->m_timers[i].m_data = 0;
            next = &server->m_timers[i];
        }
        server->m_channel = ChannelCreate(2);
        if (server->m_channel != -1)
            server->m_connection = ConnectAttach(0, 0, server->m_channel, 0x40000000, 1);
        if (server->m_connection != -1) {
            for (unsigned i = 0; !failed && i < count; i++) {
                sigevent event;
                event.sigev_notify = 4;
                event.sigev_coid = server->m_connection;
                event.sigev_priority = 63;
                event.sigev_code = 0;
                event.sigev_value = i;
                server->m_timers[i].m_id = TimerCreate(2, &event);
                failed = server->m_timers[i].m_id == -1;
            }
        }
        if (!failed)
            failed = startThread(server);
        if (failed) {
            for (unsigned i = 0; i < count; i++)
                TimerDestroy(server->m_timers[i].m_id);
            ConnectDetach(server->m_connection);
            ChannelDestroy(server->m_channel);
            hbFree(server);
            server = 0;
        }
    }
    return server;
}
