/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc */
extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int abs(int value);
int MsgSend_r(int connection, const void *message, int size, void *reply, int replySize) __asm__("FUN_08049a7c");
int pthread_join(int thread, void **result) __asm__("FUN_0804d0a0");
int ConnectDetach(int connection) __asm__("FUN_0804a87c");
int ChannelDestroy(int channel) __asm__("FUN_0804b6d0");
int TimerDestroy(int timer) __asm__("FUN_08049ab4");
int *errnoLocation() __asm__("FUN_0804acc0");
void hbFree(void *data) __asm__("FUN_0807e3c4");
void hbSystemError(int thread, int error, const char *text) __asm__("FUN_0807fb8c") __attribute__((noreturn));
int hbClockId(int process, int thread) __asm__("FUN_0804ca2c");
long long hbClockTime(int clock) __asm__("FUN_08080730");

extern const char cannotStop[] __asm__("s_093d5d40");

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

int hbStopTimerServer(HBTimerServer *server) __asm__("FUN_0807f4a0");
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

int hbThreadClock(const int &thread, HBThreadClock &clock) __asm__("FUN_0807f5c0");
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

int hbCreateTimer(HBTimerServer *server) __asm__("FUN_0807f618");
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

int hbDestroyTimer(HBTimerServer *server, int timer) __asm__("FUN_0807f698");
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
