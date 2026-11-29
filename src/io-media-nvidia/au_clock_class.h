#pragma interface
#include "nv_demux_base.h"

struct ev32 {
    unsigned long long key;
    char d[24];
};

struct ev36 {
    long long key;
    int rev;
    int d[6];
};

struct ev32_less {
    bool operator()(const ev32 &a, const ev32 &b) const { return a.key > b.key; }
};

struct ev36_less {
    bool operator()(const ev36 &a, const ev36 &b) const
    {
        if (a.rev)
            return b.key > a.key;
        return a.key > b.key;
    }
};

template <class It, class Cmp> void nv_make_heap(It first, It last, Cmp comp) throw();

template <class T, class Seq, class Cmp> struct nv_priority_queue {
    Seq c;
    Cmp comp;
    explicit nv_priority_queue(const Cmp &x = Cmp(), const Seq &s = Seq()) : c(s), comp(x)
    {
        nv_make_heap(c.begin(), c.end(), comp);
    }
};

struct CNvThreading;
CNvThreading *NvThreadingGet();

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

struct CNvCmdQueue {
    CNvCmdQueue(int n);
    ~CNvCmdQueue();
    char pad[24];
};

struct INvClock {
    virtual void c0() = 0;
    virtual void c1() = 0;
    virtual long long Get() = 0;
};

struct CNvSysClock : INvClock {
    CNvSysClock() {}
    ~CNvSysClock() throw();
    virtual void c0();
    virtual void c1();
    virtual long long Get();
};

struct INvPtmSink;

struct INvAvSync : INvRefCount {
    virtual void s0(), s1(), s2(), s3(), s4(), s5(), s6(), s7(), s8(), s9(), s10(), s11(), s12(), s13();
    virtual void s14(), s15(), s16(), s17(), s18(), s19(), s20(), s21(), s22(), s23(), s24(), s25(), s26(), s27();
    virtual void s28(), s29(), s30(), s31(), s32(), s33(), s34(), s35(), s36(), s37(), s38(), s39(), s40(), s41();
};

struct CNvAvSyncBase : INvAvSync, INvRefCountImpl, CNvThread {
    CNvThreading *m_threading;
    CNvMutex m_lock;
    CNvMutex m_lock2;
    int m_flushing;
    CNvCmdQueue m_cmds;
    char m_time[40];
    long long m_start;
    INvClock *m_clock;
    nv_priority_queue<ev32, std::vector<ev32>, ev32_less> m_q32;
    nv_priority_queue<ev36, std::vector<ev36>, ev36_less> m_q36;
    CNvSysClock m_sysclock;
    std::list<INvPtmSink *> m_sinks;
    float m_rate;
    float m_dir;
    CNvAvSyncBase();
    virtual ~CNvAvSyncBase();
};
