/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */

struct CSGSoundArgs {
    int m_sink;
    int m_source;
    int m_type;
    short m_level;
    int m_on;
};

struct CSGSoundRequest {
    char m_0[56];
    CSGSoundArgs m_args;
};

static inline void put(short &dst, const short &value) { dst = value; }

class CSGSoundProxy {
public:
    void setLoweringEntertainment(const int &sink, const int &source, const int &type, short level)
        __asm__("FUN_08395440");
    void setDynSoundControl(const int &sink, const int &source, int off) __asm__("FUN_0839556c");

private:
    CSGSoundRequest *newRequest(int id) __asm__("FUN_083953f0");
    void send(CSGSoundRequest *req) __asm__("FUN_08093164");
};

void CSGSoundProxy::setLoweringEntertainment(const int &sink, const int &source, const int &type, short level)
{
    CSGSoundRequest *req = newRequest(1);
    CSGSoundArgs &args = req->m_args;
    args.m_sink = sink;
    args.m_source = source;
    args.m_type = type;
    put(args.m_level, level);
    send(req);
}

void CSGSoundProxy::setDynSoundControl(const int &sink, const int &source, int off)
{
    CSGSoundRequest *req = newRequest(6);
    CSGSoundArgs &args = req->m_args;
    args.m_sink = sink;
    args.m_source = source;
    args.m_on = off;
    send(req);
}
