/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce=_ZN6nv_dbgC1Ev=FUN_0804f90c */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 pthread_mutex_init=0x08045d14 pthread_cond_init=0x0804581c */
__asm__(".set _ZN8nv_propsC1Ev, FUN_0804fb50");
__asm__(".set _ZN8nv_propsD1Ev, FUN_0804fae8");

extern "C" {
int pthread_mutex_init(void *m, const void *attr);
int pthread_cond_init(void *c, const void *attr);
}

struct nv_props {
    int x0;
    int x4;
    float x8;
    float xc;
    int x10;
    int x14;
    int x18;
    int x1c;
    int x20;
    nv_props();
    ~nv_props();
};

struct nv_dbg {
    unsigned short magic;
    unsigned char x2;
    char x3;
    char lang_a[2];
    char lang_c[2];
    char lang_b[2];
    char xa[2];
    nv_props props;
    char x30;
    char pad31[7];
    int verbose;
    int dsp_users;
    int x40;
    char mutex[8];
    char cond[8];
    char mutex2[8];
    char cond2[8];
    nv_dbg()
    {
        verbose = 0;
        dsp_users = 0;
        x40 = 0;
        magic = 0x5553;
        x2 = 8;
        lang_a[0] = 'e';
        lang_a[1] = 'n';
        lang_b[0] = 'e';
        lang_b[1] = 'n';
        lang_c[0] = 'e';
        lang_c[1] = 'n';
        x30 = 0;
        props.x0 = 800;
        props.x4 = 480;
        props.x8 = 16.0f / 9;
        props.xc = 60.0f;
        props.x10 = 1;
        pthread_mutex_init(mutex, 0);
        pthread_cond_init(cond, 0);
        pthread_mutex_init(mutex2, 0);
        pthread_cond_init(cond2, 0);
    }
};

struct nv_place {
};
inline void *operator new(unsigned, void *p, nv_place)
{
    return p;
}

template <int N> void nv_dbg_mk(void *p)
{
    new (p, nv_place()) nv_dbg;
}
template void nv_dbg_mk<0>(void *);
