/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZN15INvmEncodeAudio9ICallbackD1Ev=FUN_0804fbec,_ZN15INvmEncodeAudio9ICallbackD0Ev=FUN_0804fc18 */
__asm__("_ZTVN15INvmEncodeAudio9ICallbackE = d_08298150");

struct INvmEncodeAudio {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void f() {}
    };
};

template <int> struct Use {
    static void g() { INvmEncodeAudio::ICallback b; }
};

template struct Use<0>;
