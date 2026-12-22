/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
int MsgReceive(int channel, void *message, int size, void *info) __asm__("FUN_0804c01c");
int MsgReply(int receive, int status, const void *message, int size) __asm__("FUN_0804cf6c");
int MsgError(int receive, int error) __asm__("FUN_0804a7b8");
int TimerSettime(int timer, int flags, const struct itimer *time, struct itimer *old) __asm__("FUN_0804cce8");
int *errnoLocation() __asm__("FUN_0804acc0");
void hbSetThreadName(const char *name) __asm__("FUN_08080ad4");
long long hbTime(int clock) __asm__("FUN_080807f0");
void hbSystemError(int thread, const char *text) __asm__("FUN_08082540") __attribute__((noreturn));
void hbFatalError(int thread, const char *text) __asm__("FUN_0808251c") __attribute__((noreturn));

extern const char threadName[] __asm__("s_093d5c68");
extern const char cannotSetTimer[] __asm__("s_093d5c78");
extern const char cannotReply[] __asm__("s_093d5c94");
extern const char invalidPulse[] __asm__("s_093d5cac");
extern const char invalidCommand[] __asm__("s_093d5cd4");
extern const char cannotReceive[] __asm__("s_093d5cf8");
extern const char invalidArgument[] __asm__("s_093d5d10");

struct itimer {
    unsigned long long m_time;
    unsigned long long m_interval;
};

struct HBTimerCommand {
    enum { Stop, Create, Destroy, Start, StartAt };

    unsigned m_command;
    unsigned m_timer;
    union {
        struct {
            int m_delay;
        } m_start;
        struct {
            int m_8;
            unsigned long long m_time __attribute__((packed));
        } m_startAt;
    };
    int (*m_expired)(void *data);
    void *m_data;
};

struct HBTimerPulse {
    unsigned short m_type;
    unsigned short m_subtype;
    signed char m_code;
    int m_value;
    int m_scoid;
};

union HBTimerMessage {
    HBTimerCommand m_command;
    HBTimerPulse m_pulse;
};

struct HBTimer {
    enum { Free, Single, Periodic };

    HBTimer *m_next;
    unsigned long long m_time __attribute__((packed));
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

static inline void expire(HBTimer *timer, long long now)
{
    if (timer->m_state == HBTimer::Single && (unsigned long long)now >= timer->m_time) {
        timer->m_state = HBTimer::Periodic;
        if (timer->m_expired) {
            unsigned delay = timer->m_expired(timer->m_data);
            if (delay != 0xffffffff) {
                itimer time;
                timer->m_state = HBTimer::Single;
                timer->m_time = delay * 1000000ULL;
                time.m_time = timer->m_time + 1;
                time.m_interval = 0;
                if (TimerSettime(timer->m_id, 0, &time, 0) == -1)
                    hbSystemError(0, cannotSetTimer);
                timer->m_time += now;
            }
        }
    }
}

void *hbTimerThread(void *data) __asm__("FUN_0807eef8");
void *hbTimerThread(void *data)
{
    HBTimerServer *server = static_cast<HBTimerServer *>(data);
    hbSetThreadName(threadName);
    if (server) {
        int running = 1;
        do {
            HBTimerMessage message;
            int receive = MsgReceive(server->m_channel, &message, sizeof(message), 0);
            if (receive == 0) {
                unsigned value = message.m_pulse.m_value;
                if (message.m_pulse.m_code == 0 && value < server->m_count) {
                    HBTimer *timer = &server->m_timers[value];
                    expire(timer, hbTime(0));
                } else if (message.m_pulse.m_code == -32) {
                    if (MsgError(value, 4) == -1 && *errnoLocation() != 3)
                        hbSystemError(0, cannotReply);
                } else {
                    hbFatalError(0, invalidPulse);
                }
            } else if (receive != -1) {
                int status = 0;
                HBTimer *timer;
                switch (message.m_command.m_command) {
                case HBTimerCommand::Stop:
                    running = 0;
                    break;
                case HBTimerCommand::Create: {
                    timer = server->m_free;
                    status = 0x7fffffff;
                    if (timer) {
                        server->m_free = timer->m_next;
                        status = timer - server->m_timers;
                        timer->m_state = HBTimer::Periodic;
                    }
                    break;
                }
                case HBTimerCommand::Destroy:
                    status = 22;
                    if (message.m_command.m_timer < server->m_count) {
                        timer = &server->m_timers[message.m_command.m_timer];
                        if (timer->m_state != HBTimer::Free) {
                            itimer time;
                            time.m_time = 0;
                            time.m_interval = 0;
                            if (TimerSettime(timer->m_id, 0, &time, 0) != -1) {
                                timer->m_next = server->m_free;
                                server->m_free = timer;
                                timer->m_state = HBTimer::Free;
                                status = 0;
                            } else {
                                status = *errnoLocation();
                            }
                        }
                    }
                    break;
                case HBTimerCommand::Start:
                    status = 22;
                    if (message.m_command.m_timer < server->m_count) {
                        timer = &server->m_timers[message.m_command.m_timer];
                        if (timer->m_state != HBTimer::Free) {
                            itimer time;
                            int delay = message.m_command.m_start.m_delay;
                            int state = delay == -1 ? HBTimer::Periodic : HBTimer::Single;
                            time.m_time = 0;
                            time.m_interval = 0;
                            if (state == HBTimer::Single)
                                time.m_time = (unsigned)delay * 1000000ULL + 1;
                            long long now = hbTime(0);
                            if (TimerSettime(timer->m_id, 0, &time, 0) != -1) {
                                status = 0;
                                timer->m_time = time.m_time + now;
                                timer->m_expired = message.m_command.m_expired;
                                timer->m_data = message.m_command.m_data;
                                timer->m_state = state;
                            } else {
                                status = *errnoLocation();
                            }
                        }
                    }
                    break;
                case HBTimerCommand::StartAt:
                    status = 22;
                    if (message.m_command.m_timer < server->m_count) {
                        timer = &server->m_timers[message.m_command.m_timer];
                        if (timer->m_state != HBTimer::Free) {
                            itimer time;
                            time.m_time = message.m_command.m_startAt.m_time;
                            time.m_interval = 0;
                            if (TimerSettime(timer->m_id, 0x80000000, &time, 0) != -1) {
                                status = 0;
                                timer->m_time = message.m_command.m_startAt.m_time;
                                timer->m_expired = message.m_command.m_expired;
                                timer->m_data = message.m_command.m_data;
                                timer->m_state = HBTimer::Single;
                            } else {
                                status = *errnoLocation();
                            }
                        }
                    }
                    break;
                default:
                    hbFatalError(0, invalidCommand);
                }
                if (MsgReply(receive, status, 0, 0) == -1)
                    hbSystemError(0, cannotReply);
            } else if (*errnoLocation() != 4) {
                hbSystemError(0, cannotReceive);
            }
        } while (running);
    } else {
        hbFatalError(0, invalidArgument);
    }
    hbSetThreadName(0);
    return 0;
}
