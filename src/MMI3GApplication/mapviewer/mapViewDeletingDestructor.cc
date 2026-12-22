/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern char mapViewVtable[] __asm__("d_0955b730");
extern char mapViewVtable616[] __asm__("d_0955b928");
extern char mapViewVtable636[] __asm__("d_0955b938");
extern char mapViewVtable652[] __asm__("d_0955b94c");
extern char mapViewVtable656[] __asm__("d_0955b960");
extern char mapViewVtable660[] __asm__("d_0955b974");
extern char mapViewVtable664[] __asm__("d_0955b9a0");
extern char mapViewVtable668[] __asm__("d_0955b9ac");

struct CMapViewBase {
    char *m_vtable;
    void destroyBase() __asm__("FUN_08d45134");
    void operator delete(void *object) __asm__("FUN_0807e414");
};

void mapViewDeletingDestructor(CMapViewBase *self) __asm__("FUN_08557750");

void mapViewDeletingDestructor(CMapViewBase *self)
{
    self->m_vtable = mapViewVtable;
    { register int offset __asm__("r0") = 616; *(char **)((char *)self + offset) = mapViewVtable616; }
    { register int offset __asm__("r0") = 636; *(char **)((char *)self + offset) = mapViewVtable636; }
    { register int offset __asm__("r0") = 652; *(char **)((char *)self + offset) = mapViewVtable652; }
    { register int offset __asm__("r0") = 656; *(char **)((char *)self + offset) = mapViewVtable656; }
    { register int offset __asm__("r0") = 660; *(char **)((char *)self + offset) = mapViewVtable660; }
    { register int offset __asm__("r0") = 664; *(char **)((char *)self + offset) = mapViewVtable664; }
    { register int offset __asm__("r0") = 668; *(char **)((char *)self + offset) = mapViewVtable668; }
    self->destroyBase();
    CMapViewBase::operator delete(self);
}
