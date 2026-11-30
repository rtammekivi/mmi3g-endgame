/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZN8INvmCdda9ICallbackD2Ev=FUN_08063290,_ZN13INvmFileAudio9ICallbackC2Ev=FUN_080632bc,_ZN13INvmFileAudio9ICallbackD2Ev=FUN_080632d0,_ZN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackC2Ev=FUN_080632fc,_ZN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackD2Ev=FUN_08063310,_ZN13INvmFileVideo9ICallbackC2Ev=FUN_0806333c,_ZN13INvmFileVideo9ICallbackD2Ev=FUN_08063350,_ZN13INvmFileVideo9ICallback1jEv */
__asm__("_ZTVN8INvmCdda9ICallbackE = d_0829bd84");
__asm__("_ZTVN13INvmFileAudio9ICallbackE = d_0829bd60");
__asm__("_ZTVN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackE = d_0829bd4c");
__asm__("_ZTVN13INvmFileVideo9ICallbackE = d_0829bd28");

struct INvmCdda {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void f(int, int, int) {}
        virtual void g(int) {}
        virtual void h() {}
    };
};

struct INvmFileAudio {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void f(int, int) {}
        virtual void g(int) {}
        virtual void h() {}
        virtual void i() {}
        virtual void j() {}
    };
};

struct CNvDriveReadErrNotify {
    struct INvDriveReadErrNotifyCallback {
        virtual void n() {}
        virtual ~INvDriveReadErrNotifyCallback() {}
    };
};

struct INvmFileVideo {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void f(int, int) {}
        virtual void g(int) {}
        virtual void h() {}
        virtual void i() {}
        virtual void j() {}
    };
};

template <int> struct Root : INvmCdda::ICallback, INvmFileAudio::ICallback,
                            CNvDriveReadErrNotify::INvDriveReadErrNotifyCallback, INvmFileVideo::ICallback {
    Root() {}
    ~Root() {}
};

template struct Root<0>;
