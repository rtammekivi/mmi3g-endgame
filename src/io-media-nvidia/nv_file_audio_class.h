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
    virtual int p1();
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};
