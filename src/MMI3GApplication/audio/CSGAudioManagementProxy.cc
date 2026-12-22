/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CSGAudioManagementArgs {
    int m_0;
    int m_sink;
    int m_source;
    bool m_connect;
    bool m_immediate;
    bool m_allSources;
    bool m_allSinks;
    char m_16[5];
    unsigned char m_steps;
    char m_22[2];
    int m_control;
};

struct CSGAudioManagementRequest {
    char m_0[56];
    CSGAudioManagementArgs m_args;
};

static inline void putSteps(unsigned char *p, const unsigned char &v) { *p = v; }

static inline void put(bool &dst, const bool &value) { dst = value; }

static inline bool get(const bool &value) { return value; }

class CSGAudioManagementProxy {
public:
    void switchSink(const int &sink, bool connect, bool immediate, bool allSources) __asm__("FUN_08390948");
    void switchSource(const int &source, bool connect, bool immediate, bool allSinks) __asm__("FUN_083909fc");
    void increaseVolume(const int &sink, const int &source, unsigned char steps, const int &control)
        __asm__("FUN_08390c3c");
    void decreaseVolume(const int &sink, const int &source, unsigned char steps, const int &control)
        __asm__("FUN_08390c94");

private:
    CSGAudioManagementRequest *newRequest(int id) __asm__("FUN_0839089c");
    void send(CSGAudioManagementRequest *req) __asm__("FUN_08093164");
};

void CSGAudioManagementProxy::increaseVolume(const int &sink, const int &source, unsigned char steps,
                                             const int &control)
{
    CSGAudioManagementRequest *req = newRequest(18);
    CSGAudioManagementArgs &args = req->m_args;
    args.m_sink = sink;
    args.m_source = source;
    putSteps(&args.m_steps, steps);
    args.m_control = control;
    send(req);
}

void CSGAudioManagementProxy::decreaseVolume(const int &sink, const int &source, unsigned char steps,
                                             const int &control)
{
    CSGAudioManagementRequest *req = newRequest(19);
    CSGAudioManagementArgs &args = req->m_args;
    args.m_sink = sink;
    args.m_source = source;
    putSteps(&args.m_steps, steps);
    args.m_control = control;
    send(req);
}

void CSGAudioManagementProxy::switchSink(const int &sink, bool connect, bool immediate, bool allSources)
{
    const bool now = get(immediate);
    CSGAudioManagementRequest *req = newRequest(0);
    CSGAudioManagementArgs &args = req->m_args;
    args.m_sink = sink;
    put(args.m_connect, connect);
    args.m_immediate = now;
    put(args.m_allSources, allSources);
    send(req);
}

void CSGAudioManagementProxy::switchSource(const int &source, bool connect, bool immediate, bool allSinks)
{
    const bool now = get(immediate);
    CSGAudioManagementRequest *req = newRequest(1);
    CSGAudioManagementArgs &args = req->m_args;
    args.m_source = source;
    put(args.m_connect, connect);
    args.m_immediate = now;
    put(args.m_allSinks, allSinks);
    send(req);
}
