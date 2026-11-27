/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZdaPv=0x08045984 */
extern "C" int pthread_create(void *t, void *attr, void *(*fn)(void *), void *arg) __attribute__((weak));
extern "C" int pthread_mutex_lock(void *m);
extern "C" int pthread_mutex_unlock(void *m);
void operator delete[](void *p) throw();

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");

class CNvDescriptor;

struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual unsigned long Release();
    virtual ~CNvDescriptorParser();
    ft_dp_handler table[256];
    void *listener;
    unsigned long ref;
};

unsigned long CNvDescriptorParser::Release()
{
    unsigned long r = --ref;

    if (r == 0) {
        delete this;
        return 0;
    }
    return r;
}

static inline int ft_dr_active(void)
{
    return &pthread_create != 0;
}

int ft_dr_mutex_lock(void *m) __asm__("FUN_081c01a0");
int ft_dr_mutex_lock(void *m)
{
    if (ft_dr_active())
        return pthread_mutex_lock(m);
    return 0;
}

int ft_dr_mutex_unlock(void *m) __asm__("FUN_081c01e0");
int ft_dr_mutex_unlock(void *m)
{
    if (ft_dr_active())
        return pthread_mutex_unlock(m);
    return 0;
}

void ft_dr_trace_tcf(void) __asm__("FUN_081c0220");
void ft_dr_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        delete[] nv_trace_obj.buf;
}

struct ft_dr_listener {
    virtual void l0();
    virtual void l1();
    virtual void Empty();
};

void ft_dr_listener::Empty()
{
}
