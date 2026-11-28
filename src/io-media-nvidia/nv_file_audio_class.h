#pragma interface

struct INvmFileAudio : INvRefCount {
    virtual int Open(void *sink) = 0;
    virtual int Close() = 0;
    virtual int SetAudioConf(void *conf) = 0;
    virtual int Configure(const char *url, int arg) = 0;
    virtual int GetInfo(void *info) = 0;
    virtual int PlayStart() = 0;
    virtual int PlayStop() = 0;
    virtual int SetSpeed(float speed) = 0;
    virtual int SetPosition(long long t) = 0;
};

struct INvAvSync : INvRefCount {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int c0();
        virtual int OnPtm(long long t) = 0;
    };
};

struct CMediaAudio {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int a0() = 0;
        virtual int a1() = 0;
        virtual int a2() = 0;
    };
    struct Conf {
        int x0;
        int x4;
        int x8;
        int channels;
        int rate;
        char pad20[76];
        Conf();
    };
    CMediaAudio();
    ~CMediaAudio();
    char pad[40];
};

struct CDemux {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int d0() = 0;
        virtual int d1() = 0;
        virtual int d2() = 0;
        virtual int d3() = 0;
        virtual int d4() = 0;
    };
    CDemux();
    ~CDemux();
    int a;
    int type;
    void *dev;
};

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

extern const char s_fa_m_pt[] __asm__("s_082a9830");
extern const char s_fa_nvptr_h[] __asm__("s_082a9838");

template <class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
    T **operator&()
    {
        (!m_pT) || (fprintf(_Stderr, nv_rc_fmt, s_fa_nvptr_h, 106, s_fa_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
};

class CFileAudio : public INvmFileAudio,
                   INvRefCountImpl,
                   CMediaAudio::ICallback,
                   CDemux::ICallback,
                   INvAvSync::ICallback {
public:
    CFileAudio();
    ~CFileAudio();
    int AddRef();
    int Release();
    int Open(void *sink);
    int Close();
    int SetAudioConf(void *conf);
    int Configure(const char *url, int arg);
    int GetInfo(void *info);
    int PlayStart();
    int PlayStop();
    int SetSpeed(float speed);
    int SetPosition(long long t);
    int a0();
    int a1();
    int a2();
    int d0();
    int d1();
    int d2();
    int d3();
    int d4();
    int OnPtm(long long t);

private:
    int m_running;
    long long m_pts;
    long long m_start;
    float m_speed;
    float m_saved;
    void *m_sink;
    NvPtr<INvAvSync> m_clock;
    CDemux m_demux;
    CMediaAudio m_audio;
    CMediaAudio::Conf m_conf;
    int m_started;
    std::string m_next;
    int m_next_arg;
    INvProfiler *m_prof;
    int m_id;
};
