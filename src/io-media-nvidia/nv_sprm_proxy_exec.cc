/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct sp_cmd {
    unsigned char b[8];
};

struct sp_buf {
    virtual ~sp_buf() {}
    virtual void key();
    char d[28];
    sp_buf(int a, const sp_cmd *p, int b, int n);
};
__asm__(".set _ZN6sp_bufC1EiPK6sp_cmdii, FUN_08181fe0");
__asm__(".set _ZTV6sp_buf, 0x082b836c - 8");

struct sp_proxy {
    void *vt1;
    void *vt2;
    void *owner;
    sp_buf *cur;
    int flag;
    int *res;
    int exec(const sp_cmd &a, int *r) __asm__("FUN_082623e0");
    int run() __asm__("FUN_08262540");
};

int sp_proxy::exec(const sp_cmd &a, int *r)
{
    try {
        sp_buf b(0, &a, 0, sizeof(a));
        cur = &b;
        if (r) {
            res = r;
        } else {
            flag = 1;
            res = &flag;
        }
        return run();
    } catch (int e) {
        return e;
    }
}
