/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SLimMessage {
    int m_header[4];
    int m_type;
};

class CLimRequestQueue {
public:
    int accept(const SLimMessage *message) __asm__("FUN_08f1b770");
    int cancel(const SLimMessage *message) __asm__("FUN_08f1bd88");
    int finish(const SLimMessage *message) __asm__("FUN_08f1bb58");
};

class CLimConfigurator {
public:
    int configure(const SLimMessage *message) __asm__("FUN_08f14c08");
};

class CLimInterface {
public:
    int dispatch(const SLimMessage *message) __asm__("FUN_08f08e74");

private:
    enum {
        Init = 3,
        Exit = 4,
        Position = 7,
        Configure = 10,
        State = 20,
        Finish = 26,
        Cancel = 27,
        Accept = 28,
        Map = 29,
        Guidance = 31
    };

    int init(const SLimMessage *message) __asm__("FUN_08f07d90");
    int exit(const SLimMessage *message) __asm__("FUN_08f07cbc");
    int position(const SLimMessage *message) __asm__("FUN_08f08364");
    int state(const SLimMessage *message) __asm__("FUN_08f07e6c");
    int map(const SLimMessage *message) __asm__("FUN_08f08954");
    int guidance(const SLimMessage *message) __asm__("FUN_08f082a8");

    char m_0[0xc090];
    CLimRequestQueue m_requests;
    char m_c091[0xd210 - 0xc091];
    CLimConfigurator m_configurator;
};

int CLimInterface::dispatch(const SLimMessage *message)
{
    int result = 0;
    switch (message->m_type) {
    case Position:
        result = position(message);
        break;
    case Guidance:
        result = guidance(message);
        break;
    case Map:
        result = map(message);
        break;
    case Init:
        result = init(message);
        break;
    case Exit:
        result = exit(message);
        break;
    case Accept:
        result = m_requests.accept(message);
        break;
    case Cancel:
        result = m_requests.cancel(message);
        break;
    case Finish:
        result = m_requests.finish(message);
        break;
    case State:
        result = state(message);
        break;
    case Configure:
        result = m_configurator.configure(message);
        break;
    }
    return result;
}
