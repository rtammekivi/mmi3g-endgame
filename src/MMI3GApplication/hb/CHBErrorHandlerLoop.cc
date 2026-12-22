/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBErrorEventC1EiiPK14CHBErrorSource=0x0809272c _ZnwjRKSt9nothrow_t=0x0807e74c _ZSt7nothrow=0x093d5930 */
#pragma interface

namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}

void *operator new(__SIZE_TYPE__ size, const std::nothrow_t &) throw();
void *fillMemory(void *to, int value, unsigned size) __asm__("FUN_0804b7cc");

extern const char errorHandlerFile[] __asm__("s_093d4490");
extern const char cannotReply[] __asm__("s_093d44ac");
extern const char watchdogExpired[] __asm__("s_093d44bc");
extern const char cannotNotify[] __asm__("s_093d4500");
extern const char invalidCommand[] __asm__("s_093d4534");

struct CHBThreadInfo {
    int processId() const { return m_process; }
    int threadId() const { return m_thread; }
    const char *name() const { return m_name; }

    unsigned short m_id;
    int m_state;
    int m_thread;
    int m_process;
    int m_16[3];
    char m_name[68];
};

struct CHBErrorSource {
    unsigned short m_thread;
};

class CHBErrorEvent {
public:
    CHBErrorEvent(int target, int code, const CHBErrorSource *source);
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void send();

private:
    int m_4[7];
};

struct CHBErrorCommand {
    enum { Notify = 1, Watchdog, Stop };

    int m_command;
    unsigned short m_thread;
};

class CHBThreadRegistry {
public:
    int errorThread() const __asm__("FUN_0806b9a8");
    int channel() const { return m_channel; }

private:
    int m_0[3];
    int m_channel;
};

class CHBTimeouts {
public:
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_0806baf8");

private:
    int m_count;
};

int hbReceive(const int &channel, void *message, int size) __asm__("FUN_08080c8c");
int MsgReply(int receive, int status, const void *message, int size) __asm__("FUN_0804cf6c");
void hbSystemError(int thread, const char *text) __asm__("FUN_08082540") __attribute__((noreturn));
void hbErrorLog(int thread, int level, const char *format, ...) __asm__("FUN_08082e60");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbExit(int status) __asm__("FUN_0806b224");
CHBThreadInfo hbThreadInfo(int threadId) __asm__("FUN_0806b27c");

class CHBErrorHandlerThread {
public:
    virtual ~CHBErrorHandlerThread();
    virtual void run() __asm__("FUN_0806bb2c");

private:
    int m_4;
    CHBThreadRegistry *m_registry;
    int m_stopped;
    CHBTimeouts *m_timeouts;
};

static inline int reply(int receive)
{
    return MsgReply(receive, 0, 0, 0) != -1;
}

void CHBErrorHandlerThread::run()
{
    while (!m_stopped) {
        CHBErrorCommand command;
        fillMemory(&command, 0, sizeof(command));
        int receive = hbReceive(m_registry->channel(), &command, sizeof(command));
        if (receive > 0) {
            int target = m_registry->errorThread();
            CHBErrorSource source;
            fillMemory(&source, 0, 4);
            short thread = command.m_thread;
            source.m_thread = thread;
            int failed = 1;
            switch (command.m_command) {
            case CHBErrorCommand::Stop:
                m_stopped = 1;
                MsgReply(receive, 0, 0, 0);
                break;
            case CHBErrorCommand::Watchdog:
                if (!reply(receive))
                    hbSystemError(0, cannotReply);
                if (command.m_thread >= m_timeouts->count()) {
                    hbAssertFailed(158, errorHandlerFile);
                } else {
                    (*m_timeouts)[command.m_thread]++;
                    if ((*m_timeouts)[command.m_thread] == 1)
                        hbErrorLog(0, 4, watchdogExpired, command.m_thread, hbThreadInfo(command.m_thread).processId(),
                                   hbThreadInfo(command.m_thread).threadId(), hbThreadInfo(command.m_thread).name());
                    CHBErrorEvent *event = new (std::nothrow) CHBErrorEvent(target, 2, &source);
                    if (event)
                        event->send();
                }
                break;
            case CHBErrorCommand::Notify: {
                if (target != 0x7fff) {
                    if (target == (unsigned short)thread) {
                        hbExit(-1);
                        failed = 0;
                    } else {
                        CHBErrorEvent *event = new (std::nothrow) CHBErrorEvent(target, 1, &source);
                        if (event) {
                            failed = 0;
                            event->send();
                        }
                    }
                } else {
                    failed = 0;
                }
                if (!reply(receive))
                    hbSystemError(0, cannotReply);
                if (failed) {
                    hbErrorLog(0, 1, cannotNotify, target);
                    hbExit(-1);
                }
                break;
            }
            default:
                hbErrorLog(0, 4, invalidCommand, command.m_command);
                if (!reply(receive))
                    hbSystemError(0, cannotReply);
            }
        }
    }
}
