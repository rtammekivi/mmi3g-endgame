/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZN29CNvNetDirectoryVersionRequestC1Ev=0x08278da0 _ZN29CNvNetDirectoryVersionRequest9SerializeEP9INvBuffer=0x08278dc0 _ZN30CNvNetDirectoryVersionResponseC1Ev=0x08278f00 _ZN30CNvNetDirectoryVersionResponse11DeserializeEP9INvBuffer=0x08278fa0 */
struct INvBuffer;
extern char lv_iface_vt[] __asm__("d_082bef5c");
extern char lv_sub_vt[] __asm__("d_082b5f44");

struct lv_link {
    void *vt;
    int x4;
    INvBuffer *buf;
};

int lv_link_call(lv_link *l, int arg) __asm__("FUN_08232c20");

struct lv_sub {
    void *vt;
    ~lv_sub() { vt = lv_sub_vt; }
};

struct lv_iface {
    union { void *vt; };
    ~lv_iface() { *(void **)this = lv_iface_vt; }
};

struct CNvNetDirectoryVersionRequest : lv_iface {
    int version;
    lv_sub sub;
    CNvNetDirectoryVersionRequest();
    int Serialize(INvBuffer *b);
};

struct CNvNetDirectoryVersionResponse : lv_iface {
    union { int version; };
    lv_sub sub;
    CNvNetDirectoryVersionResponse();
    int Deserialize(INvBuffer *b);
};

int lv_link_version(lv_link *l, int arg) __asm__("FUN_08232e20");

int lv_link_version(lv_link *const l, int arg)
{
    CNvNetDirectoryVersionRequest q;
    CNvNetDirectoryVersionResponse v;
    q.Serialize(l->buf);
    int r = lv_link_call(l, arg);
    if (__builtin_expect(r < 0, 1))
        return r;
    v.Deserialize(l->buf);
    if (v.version != 0x200)
        return (int)0x8000000a;
    return 0;
}
