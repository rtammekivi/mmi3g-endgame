/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
void operator delete(void *p) throw();

struct CBuffers {
    void *vt;
};

extern char cbuffers_reference_vt __asm__("d_082b0ae0");

void cbuffers_dtor(CBuffers *p) __asm__("FUN_08105f40");

void cbuffers_reference_dtor(CBuffers *p) __asm__("FUN_08107640");
void cbuffers_reference_dtor(CBuffers *p)
{
    p->vt = &cbuffers_reference_vt;
    cbuffers_dtor(p);
    __asm__ __volatile__("");
}

void cbuffers_reference_ddtor(CBuffers *p) __asm__("FUN_08107660");
void cbuffers_reference_ddtor(CBuffers *p)
{
    p->vt = &cbuffers_reference_vt;
    cbuffers_dtor(p);
    operator delete(p);
}
