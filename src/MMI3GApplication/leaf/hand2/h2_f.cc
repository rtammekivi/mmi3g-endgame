/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
struct M;
struct MV { void *p[3]; void (*f12)(M *); };
struct Q { int a; int c; int b; int d; };
struct M { MV *vt; int e; int pad[3]; Q q; };
M *FUN_0902a438(void);
M *FUN_0902c5b0(void);
M *FUN_0902deac(void);
M *FUN_0902ef78(void);
M *FUN_09030490(void);
M *FUN_090316ac(void);
M *FUN_09050414(void);
M *FUN_0905ed88(void);
M *FUN_09060738(void);
M *FUN_0906501c(void);
M *FUN_09069324(void);
M *FUN_0906b520(void);
M *FUN_0906d6b0(void);
M *FUN_0906ee58(void);
M *FUN_090705cc(void);
M *FUN_09071f50(void);
M *FUN_090802a0(void);
M *FUN_09080c78(void);
M *FUN_09081c5c(void);
M *FUN_09082718(void);
M *FUN_09084fd8(void);
M *FUN_090878f4(void);
M *FUN_09088c50(void);
M *FUN_09089b0c(void);
M *FUN_09125838(void);
M *FUN_091293e8(void);
M *FUN_0912bc98(void);
M *FUN_0912f408(void);
M *FUN_09131d98(void);
M *FUN_09135e04(void);
M *FUN_091397fc(void);
M *FUN_0913bce8(void);
M *FUN_0913dfa8(void);
M *FUN_091406e0(void);
M *FUN_09142bf8(void);
M *FUN_0914817c(void);
M *FUN_0914ea78(void);
M *FUN_09152640(void);
M *FUN_09157974(void);
M *FUN_0915b278(void);
M *FUN_0915e280(void);
M *FUN_09162330(void);
M *FUN_0916502c(void);
M *FUN_0916751c(void);
M *FUN_0916a4b4(void);
M *FUN_0916ec10(void);
M *FUN_091720a0(void);
M *FUN_09173d94(void);
M *FUN_09175600(void);
M *FUN_09177970(void);
M *FUN_0917b418(void);
M *FUN_0917d0e0(void);
M *FUN_0917e374(void);
M *FUN_0917fdbc(void);
M *FUN_091813f0(void);
M *FUN_091854d8(void);
M *FUN_09188ccc(void);
M *FUN_0918a15c(void);
M *FUN_0918b5f4(void);
M *FUN_0918d674(void);
M *FUN_09190fe4(void);
M *FUN_09193724(void);
M *FUN_09195064(void);
M *FUN_091971d4(void);
M *FUN_09198714(void);
M *FUN_0919a654(void);
M *FUN_0919d314(void);
M *FUN_091a0208(void);
M *FUN_091a35dc(void);
M *FUN_091a4e78(void);
M *FUN_091a8138(void);
M *FUN_091ace94(void);
M *FUN_091b025c(void);
M *FUN_091b5bbc(void);
M *FUN_091b72d4(void);
M *FUN_091b8de8(void);
M *FUN_091bac18(void);
M *FUN_091bdb88(void);
M *FUN_091c0f64(void);
M *FUN_091c47b4(void);
M *FUN_091c688c(void);
M *FUN_091c82b4(void);
M *FUN_091c98c8(void);
M *FUN_091cb614(void);
M *FUN_091cd608(void);
M *FUN_091cfc8c(void);
M *FUN_091d1788(void);
M *FUN_091d2c78(void);
M *FUN_0922d6bc(void);
M *FUN_09373d40(void);
M *FUN_093bca60(void);

void FUN_0902a6f0(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0902a438();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0902c8fc(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0902c5b0();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0902e050(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0902deac();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0902f194(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0902ef78();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_090308e8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09030490();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_090318e4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_090316ac();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0905065c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09050414();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0905f0d8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0905ed88();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09060a7c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09060738();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09065c70(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0906501c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09069484(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09069324();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0906b68c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0906b520();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0906d948(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0906d6b0();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0906efa4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0906ee58();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09070724(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_090705cc();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0907203c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09071f50();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09080544(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_090802a0();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09080de0(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09080c78();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09081dc4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09081c5c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09082888(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09082718();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09085148(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09084fd8();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_090879bc(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_090878f4();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09088e9c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09088c50();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09089ce8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09089b0c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09126238(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09125838();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091296f8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091293e8();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0912c030(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0912bc98();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0912f9cc(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0912f408();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091320e4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09131d98();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091364ec(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09135e04();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09139d2c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091397fc();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0913be34(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0913bce8();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0913e4d8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0913dfa8();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091409d4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091406e0();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09142ddc(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09142bf8();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09148fd4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0914817c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0914f42c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0914ea78();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09152c6c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09152640();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0915822c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09157974();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0915b7bc(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0915b278();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0915e85c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0915e280();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09162474(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09162330();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0916558c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0916502c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09167744(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0916751c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0916a8d4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0916a4b4();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0916f010(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0916ec10();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091726c4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091720a0();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09173fc0(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09173d94();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091757e4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09175600();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0917805c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09177970();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0917bbb0(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0917b418();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0917d230(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0917d0e0();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0917e8d8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0917e374();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0917ff94(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0917fdbc();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09181508(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091813f0();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09185d6c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091854d8();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09188f5c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09188ccc();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0918a3a8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0918a15c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0918b85c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0918b5f4();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0918d8a8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0918d674();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09191484(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09190fe4();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09193950(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09193724();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09195218(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09195064();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09197468(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091971d4();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091989b4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09198714();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0919a93c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0919a654();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0919d594(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0919d314();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091a066c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091a0208();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091a3720(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091a35dc();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091a50d4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091a4e78();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091a8670(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091a8138();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091adea4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091ace94();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091b0400(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091b025c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091b5d90(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091b5bbc();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091b7484(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091b72d4();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091b8fb8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091b8de8();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091bad90(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091bac18();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091bde24(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091bdb88();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091c1448(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091c0f64();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091c4b30(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091c47b4();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091c6b24(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091c688c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091c84c4(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091c82b4();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091c9a44(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091c98c8();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091cb8e8(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091cb614();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091cd8b0(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091cd608();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091cff54(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091cfc8c();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091d18c0(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091d1788();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_091d2e9c(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_091d2c78();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_0922d7dc(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_0922d6bc();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_09373f04(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_09373d40();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

void FUN_093bcbb0(int a0, int b0, int c0, int d0, int e)
{
    register int a __asm__("r8") = a0;
    register int b __asm__("r9") = b0;
    register int c __asm__("r10") = c0;
    register int d __asm__("r11") = d0;
    M *m = FUN_093bca60();
    Q &q = m->q;
    q.d = d;
    q.b = b;
    q.c = c;
    m->e = e;
    q.a = a;
    m->vt->f12(m);
}

}
