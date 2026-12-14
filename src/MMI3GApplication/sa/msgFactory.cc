/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CHBAddressD1Ev=0x0806b194 _ZN9O091cfcfcC1ERK10CHBAddressi=0x091d0b54 _ZN9O091cfcfcnwEj=0x0807e738 */
class CHBAddress {
public:
    char m_[16];
    ~CHBAddress();
};
class HolderBase {
public:
    CHBAddress address() const __asm__("FUN_0809313c");
};

struct S091cfd4c { int v[1]; S091cfd4c &operator=(const S091cfd4c &s) __asm__("FUN_080641d0"); };
class O091cfcfc {
public:
    O091cfcfc(const CHBAddress &a, int p) __asm__("FUN_091d0b54");
    void *operator new(unsigned) throw();
    char m_[56];
    S091cfd4c f0;
};
class F091cfcfc : public HolderBase {
public:
    O091cfcfc *make(int p) __asm__("FUN_091cfcfc");
    void send(const S091cfd4c &p1) __asm__("FUN_091cfd4c");
};
void post091cfd4c(F091cfcfc *self, O091cfcfc *m) __asm__("FUN_08093164");
O091cfcfc *F091cfcfc::make(int p)
{
    return new O091cfcfc(address(), p);
}

void F091cfcfc::send(const S091cfd4c &p1)
{
    O091cfcfc *m = make(1);
    m->f0 = p1;
    post091cfd4c(this, m);
}
