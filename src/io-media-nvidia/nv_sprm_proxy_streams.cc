/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pj_bits {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned bit();
    virtual unsigned read(int n);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void skip(int n);
    virtual void v14();
    virtual void seek(int pos, int whence);
};

struct pj_flags {
    int b10;
    int b11;
    int b12;
    int b2;
    int b3;
    int b4;
};

struct pj_sprm {
    void set_astn(int v) __asm__("FUN_08260a20");
    void set_sp(int n, int on) __asm__("FUN_08260a60");
    void set_agln(int v) __asm__("FUN_08260b20");
    void set_pair(unsigned short v, unsigned short n) __asm__("FUN_08260d20");
    void set_flags(const pj_flags *f) __asm__("FUN_08260d80");
    void set_audio(unsigned n) __asm__("FUN_08260ca0");
};

struct pj_disc;
pj_sprm *pj_sprm_of(pj_disc *d) __asm__("FUN_08205ae0");

int pj_disc_kind(pj_disc *d) __asm__("FUN_08205ce0");

struct pj_nav {
    int set_audio(int v) __asm__("FUN_0820e120");
    int set_subpic(int n, int on) __asm__("FUN_0820e280");
    int set_angle(int v) __asm__("FUN_0820e540");
};

struct pj_state {
    bool stopped() __asm__("FUN_08208ba0");
};

struct pj_title {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual pj_nav *nav();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual pj_state *state();
    virtual void v9();
    virtual pj_disc *disc();
};

struct pj_owner {
    virtual void v0();
    virtual void v1();
    virtual pj_title *title();
};

struct pj_ix {
    virtual void f0();
};

struct pj_proxy : pj_ix, pj_owner {
    void *owner;
    pj_bits *cur;

    int set_streams(int a) throw(int) __asm__("FUN_08264460");
    int set_pair(int a) throw(int) __asm__("FUN_08264b80");
    int set_flags(int a) throw(int) __asm__("FUN_08264ea0");
    int set_audio(int a) throw(int) __asm__("FUN_08265060");
    unsigned short gprm(int i) __asm__("FUN_082667a0");
};

int pj_proxy::set_streams(int a) throw(int)
{
    int r;
    int n;
    int stream;
    int show;
    int angle;
    cur->skip(8);
    if (cur->read(1)) {
        switch (pj_disc_kind(title()->disc())) {
        case 1:
            if (a) {
                cur->skip(3);
                n = cur->read(4);
            } else {
                cur->skip(3);
                n = gprm(cur->read(4)) & 15;
            }
            if (!title()->state()->stopped()) {
                r = title()->nav()->set_audio(n);
                if (r == (int)0x80000036)
                    pj_sprm_of(title()->disc())->set_astn(n);
                else if (r)
                    return r;
            } else
                pj_sprm_of(title()->disc())->set_astn(n);
            break;
        case 2:
            if (a) {
                cur->skip(6);
                n = cur->read(1);
            } else {
                cur->skip(3);
                n = gprm(cur->read(4)) & 1;
            }
            if (!title()->state()->stopped()) {
                r = title()->nav()->set_audio(n);
                if (r == (int)0x80000036)
                    pj_sprm_of(title()->disc())->set_astn(n);
                else if (r)
                    return r;
            } else
                pj_sprm_of(title()->disc())->set_astn(n);
            break;
        default:
            cur->skip(7);
            break;
        }
    } else
        cur->skip(7);
    if (cur->read(1)) {
        if (a) {
            show = cur->bit();
            stream = cur->read(6);
        } else {
            cur->skip(3);
            unsigned g = gprm(cur->read(4));
            show = g >> 6;
            show &= 1;
            stream = g & 63;
        }
        if (!title()->state()->stopped()) {
            r = title()->nav()->set_subpic(stream, show);
            if (r == (int)0x80000037)
                pj_sprm_of(title()->disc())->set_sp(stream, show);
            else if (r)
                return r;
        } else
            pj_sprm_of(title()->disc())->set_sp(stream, show);
    } else
        cur->skip(7);
    if (cur->read(1)) {
        if (a) {
            cur->skip(3);
            angle = cur->read(4);
        } else {
            cur->skip(3);
            angle = gprm(cur->read(4)) & 15;
        }
        if (!title()->state()->stopped()) {
            r = title()->nav()->set_angle(angle);
            if (r == (int)0x80000038)
                pj_sprm_of(title()->disc())->set_agln(angle);
            if (r)
                return r;
        } else
            pj_sprm_of(title()->disc())->set_agln(angle);
    } else
        cur->skip(7);
    return 0;
}
