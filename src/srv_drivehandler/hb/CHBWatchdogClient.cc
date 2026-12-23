/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV18CHBWatchdogHandler=0x0807832c _ZN18CHBWatchdogHandlerD2Ev=0x0805e624 _ZN18CHBWatchdogHandlerD0Ev=0x0805e654 _ZdlPv=0x08054dcc */
void hbFatalSystemError(int code, const char *text) __asm__("FUN_08058d44") __attribute__((noreturn));

class CHBWatchdogHandler {
public:
    virtual void warn() = 0;
    virtual void expire() = 0;
    virtual void restart() = 0;
    virtual ~CHBWatchdogHandler();
};

CHBWatchdogHandler::~CHBWatchdogHandler()
{
}

class CHBConnection {
public:
    int send(int code, int value, int priority, int flags) __asm__("FUN_0805755c");

private:
    int m_0[2];
};

class CHBWatchdogClient {
public:
    void trigger(int code, int value) __asm__("FUN_0805e670");

private:
    int m_0;
    CHBConnection m_connection;
};

void CHBWatchdogClient::trigger(int code, int value)
{
    if (m_connection.send(code, value, 0, 0) < 0)
        hbFatalSystemError(0, "cannot send watchdog message");
}
