/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
void operator delete(void *p) throw();

extern void *const hc_mem_vt[] __asm__("hc_h264dec_memory_vt");
__asm__(".set hc_h264dec_memory_vt, d_082bf5bf + 9");

struct hc_Mem {
    void *const *vt;
};

void hc_mem_dtor(hc_Mem *m) __asm__("hc_h264dec_memory_d1");
void hc_mem_dtor(hc_Mem *m)
{
    m->vt = hc_mem_vt;
}

void hc_mem_ddtor(hc_Mem *m)
{
    m->vt = hc_mem_vt;
    operator delete(m);
}
