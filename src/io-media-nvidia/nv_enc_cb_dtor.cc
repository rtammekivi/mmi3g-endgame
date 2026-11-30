/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZN15INvmEncodeAudio9ICallbackD2Ev=FUN_0804f89c */
__asm__("_ZTVN15INvmEncodeAudio9ICallbackE = d_08298150");

struct INvmEncodeAudio {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void key();
    };
};

template <int> struct Root : INvmEncodeAudio::ICallback {
    ~Root() {}
};

template struct Root<0>;
