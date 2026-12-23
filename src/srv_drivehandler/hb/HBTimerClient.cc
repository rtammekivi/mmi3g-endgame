/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int abs(int value);
int MsgSend_r(int connection, const void *message, int size, void *reply, int replySize) __asm__("FUN_0804296c");
int pthread_join(int thread, void **result) __asm__("FUN_0804361c");
int ConnectDetach(int connection) __asm__("FUN_08042c44");
int ChannelDestroy(int channel) __asm__("FUN_08043018");
int TimerDestroy(int timer) __asm__("FUN_08042988");
int *errnoLocation() __asm__("FUN_08042d78");
void hbFree(void *data) __asm__("FUN_08054d7c");
void hbSystemError(int thread, int error, const char *text) __asm__("FUN_08056514") __attribute__((noreturn));
int hbClockId(int process, int thread) __asm__("FUN_080434cc");
long long hbClockTime(int clock) __asm__("FUN_080570b8");

extern const char cannotStop[] __asm__("s_08077450");

struct HBTimerCommand {
    enum { Stop, Create, Destroy, Start, StartAt };

    unsigned m_command;
    unsigned m_timer;
    int m_8[5];
};

struct HBTimer {
    HBTimer *m_next;
    int m_time[2];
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

int hbStopTimerServer(HBTimerServer *server) __asm__("FUN_08055e08");
int hbStopTimerServer(HBTimerServer *server)
{
    int error = 0;
    if (server) {
        HBTimerCommand command;
        memset(&command, 0, sizeof(command));
        command.m_command = HBTimerCommand::Stop;
        do {
            error = MsgSend_r(server->m_connection, &command, sizeof(command), 0, 0);
            if (error)
                error = abs(error);
        } while (error == 4);
        if (!error) {
            do {
                error = pthread_join(server->m_thread, 0);
            } while (error == 4);
        }
        if (error)
            hbSystemError(0, error, cannotStop);
        server->m_thread = 0;
        if (ConnectDetach(server->m_connection) == -1)
            error = *errnoLocation();
        if (ChannelDestroy(server->m_channel) == -1 && !error)
            error = *errnoLocation();
        server->m_connection = -1;
        server->m_channel = -1;
        for (unsigned i = 0; i < server->m_count; i++) {
            if (TimerDestroy(server->m_timers[i].m_id) == -1 && !error)
                error = *errnoLocation();
            server->m_timers[i].m_id = -1;
        }
        hbFree(server);
    }
    *errnoLocation() = error;
    return error == 0;
}

struct HBThreadClock {
    int m_thread;
    long long m_time __attribute__((packed));
};

int hbThreadClock(const int &thread, HBThreadClock &clock) __asm__("FUN_08055f28");
int hbThreadClock(const int &thread, HBThreadClock &clock)
{
    int valid = 0;
    clock.m_thread = thread;
    int id = hbClockId(0, clock.m_thread);
    if (id != -1) {
        clock.m_time = hbClockTime(id);
        valid = clock.m_time != 0;
    }
    if (!valid) {
        clock.m_thread = valid;
        clock.m_time = 0;
    }
    return valid;
}

int hbCreateTimer(HBTimerServer *server) __asm__("FUN_08055f80");
int hbCreateTimer(HBTimerServer *server)
{
    HBTimerCommand command;
    int timer = 0x7fffffff;
    memset(&command, 0, sizeof(command));
    command.m_command = HBTimerCommand::Create;
    int created = MsgSend_r(server->m_connection, &command, sizeof(command), 0, 0);
    if (created >= 0) {
        if ((unsigned)created < server->m_count)
            timer = created;
        else
            *errnoLocation() = 11;
    } else {
        *errnoLocation() = -created;
    }
    return timer;
}

int hbDestroyTimer(HBTimerServer *server, int timer) __asm__("FUN_08056000");
int hbDestroyTimer(HBTimerServer *server, int timer)
{
    int error = 0;
    if (timer != 0x7fffffff) {
        HBTimerCommand command;
        memset(&command, 0, sizeof(command));
        command.m_command = HBTimerCommand::Destroy;
        command.m_timer = timer;
        do {
            error = MsgSend_r(server->m_connection, &command, sizeof(command), 0, 0);
            if (error) {
                error = abs(error);
                *errnoLocation() = error;
            }
        } while (error == 4);
    }
    return error == 0;
}
