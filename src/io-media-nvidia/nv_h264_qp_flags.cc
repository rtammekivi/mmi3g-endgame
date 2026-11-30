/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueI5fz_evEC1Ej=FUN_081d47e0,_ZN8hc_QueueI5fz_evED1Ev=FUN_081d4960 -lsda=FUN_081d47e0=d_0837ddf8,FUN_081d4960=d_0837de02 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _ZdaPv=0x08045984 */
struct fz_qmb {
    int x0;
    short qp;
};

struct fz_qstate {
    void *sink;
    int pend0;
    short *flags;
    int pend1;
    fz_qmb *mb;
    int pend2;
};

struct fz_qctx {
    char pad0[64];
    fz_qstate st;
};

struct fz_qparser {
    char pad0[68];
    fz_qctx ctx;
};

void fz_check_qp(fz_qparser *p) __asm__("FUN_081d4720");

void fz_check_qp(fz_qparser *p)
{
    fz_qctx *c = &p->ctx;
    short *qp = &c->st.mb->qp;
    if (*qp >= 0 && *qp <= 25)
        *c->st.flags |= 0x100;
    if (c->st.mb->qp < 0)
        *c->st.flags |= 8;
}

void fz_dtor_a(char *p) __asm__("FUN_081ce0a0");
void fz_dtor_b(char *p) __asm__("FUN_081ce460");
void fz_x4360(char *p) __asm__("FUN_081d4360");

void fz_thunk_dtor_a(char *p)
{
    fz_dtor_a(p - 4);
}

void fz_thunk_dtor_b(char *p)
{
    fz_dtor_b(p - 4);
}

void fz_thunk_x4360(char *p)
{
    fz_x4360(p - 4);
}

struct hc_Mutex {
    int d[2];
    hc_Mutex();
    ~hc_Mutex();
};
__asm__(".set _ZN8hc_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8hc_MutexD1Ev, FUN_08165400");

struct hc_Sem {
    int d[2];
    hc_Sem(unsigned init, unsigned max);
    ~hc_Sem();
};
__asm__(".set _ZN6hc_SemC1Ejj, FUN_08165c00");
__asm__(".set _ZN6hc_SemD1Ev, FUN_08165d00");

struct hc_QListener;

template <class T> struct hc_Queue {
    T *buf;
    hc_Mutex mutex;
    hc_Sem free_sem;
    hc_Sem used_sem;
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    hc_QListener *listener;
    hc_Queue(unsigned n);
    ~hc_Queue();
};

template <class T> hc_Queue<T>::hc_Queue(unsigned n)
    : free_sem(n, n), used_sem(0, n)
{
    size = n;
    count = 0;
    rd = 0;
    wr = 0;
    listener = 0;
    buf = new T[n];
}

template <class T> hc_Queue<T>::~hc_Queue()
{
    if (buf)
        delete[] buf;
}

struct fz_ev {
    int d[0x13c8 / 4];
    fz_ev() {}
};

template hc_Queue<fz_ev>::hc_Queue(unsigned n);
template hc_Queue<fz_ev>::~hc_Queue();
