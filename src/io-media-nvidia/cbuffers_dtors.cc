/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
void operator delete(void *p) throw();

struct CNvQueueCallback;

struct CNvQueueCallbackVt {
    void *d1;
    void *d0;
    void (*notify)(CNvQueueCallback *c);
};

struct CNvQueueCallback {
    CNvQueueCallbackVt *vt;
};

struct CBuffers {
    void *vt;
    unsigned esize;
    unsigned count;
    char *buf;
    char q[56];
    int mutex[2];
    CNvQueueCallback *cb;
};

struct VtObj {
    void *vt;
};

extern char vt_689c __asm__("d_082a689c");
extern char vt_0d10 __asm__("d_082b0d10");
extern char cbuffers_client_vt __asm__("d_082b0b28");
extern char cbuffers_fixed_vt __asm__("d_082b0b10");

void cbuffers_dtor(CBuffers *p) __asm__("FUN_08105f40");

void cbuffers_reference_notify(CBuffers *p) __asm__("FUN_08107300");
void cbuffers_reference_notify(CBuffers *p)
{
    p->cb->vt->notify(p->cb);
}

void cbuffers_reference_free(CBuffers *p, void *b) __asm__("FUN_08107320");
void cbuffers_reference_free(CBuffers *p, void *b)
{
}

void cbuffer_base_dtor(VtObj *p) __asm__("FUN_08107340");
void cbuffer_base_dtor(VtObj *p)
{
    p->vt = &vt_689c;
}

void cbuffer_base_ddtor(VtObj *p) __asm__("FUN_08107360");
void cbuffer_base_ddtor(VtObj *p)
{
    p->vt = &vt_689c;
    operator delete(p);
}

void callback_ddtor(VtObj *p) __asm__("FUN_08107380");
void callback_ddtor(VtObj *p)
{
    p->vt = &vt_0d10;
    operator delete(p);
}

void callback_dtor(VtObj *p) __asm__("FUN_081073a0");
void callback_dtor(VtObj *p)
{
    p->vt = &vt_0d10;
}

void cbuffers_client_dtor(CBuffers *p) __asm__("FUN_081073c0");
void cbuffers_client_dtor(CBuffers *p)
{
    p->vt = &cbuffers_client_vt;
    cbuffers_dtor(p);
    __asm__ __volatile__("");
}

void cbuffers_client_ddtor(CBuffers *p) __asm__("FUN_081073e0");
void cbuffers_client_ddtor(CBuffers *p)
{
    p->vt = &cbuffers_client_vt;
    cbuffers_dtor(p);
    operator delete(p);
}

void cbuffers_fixed_dtor(CBuffers *p) __asm__("FUN_08107420");
void cbuffers_fixed_dtor(CBuffers *p)
{
    p->vt = &cbuffers_fixed_vt;
    cbuffers_dtor(p);
    __asm__ __volatile__("");
}

void cbuffers_fixed_ddtor(CBuffers *p) __asm__("FUN_08107440");
void cbuffers_fixed_ddtor(CBuffers *p)
{
    p->vt = &cbuffers_fixed_vt;
    cbuffers_dtor(p);
    operator delete(p);
}
