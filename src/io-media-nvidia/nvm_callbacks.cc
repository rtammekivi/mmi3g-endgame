/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZN8INvmCdda9ICallbackD1Ev=FUN_08063a80,_ZN8INvmCdda9ICallbackD0Ev=FUN_08063aac,_ZN8INvmCdda9ICallback1fEiii,_ZN8INvmCdda9ICallback1gEi,_ZN8INvmCdda9ICallback1hEv,_ZN13INvmFileAudio9ICallbackD1Ev=FUN_08063b00,_ZN13INvmFileAudio9ICallbackD0Ev=FUN_08063b2c,_ZN13INvmFileAudio9ICallback1fEii,_ZN13INvmFileAudio9ICallback1gEi,_ZN13INvmFileAudio9ICallback1hEv,_ZN13INvmFileAudio9ICallback1iEv,_ZN13INvmFileAudio9ICallback1jEv,_ZN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackD1Ev=FUN_08063b90,_ZN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackD0Ev=FUN_08063bbc,_ZN13INvmFileVideo9ICallbackD1Ev=FUN_08063be8,_ZN13INvmFileVideo9ICallbackD0Ev=FUN_08063c14,_ZN13INvmFileVideo9ICallback1fEii,_ZN13INvmFileVideo9ICallback1gEi,_ZN13INvmFileVideo9ICallback1hEv,_ZN13INvmFileVideo9ICallback1iEv */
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

template <int> struct Use {
    static void g()
    {
        new INvmCdda::ICallback;
        new INvmFileAudio::ICallback;
        new CNvDriveReadErrNotify::INvDriveReadErrNotifyCallback;
        new INvmFileVideo::ICallback;
    }
};

template struct Use<0>;
