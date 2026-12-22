/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCodeCheck __asm__("d_09cff690");

class CCodeCheckDialog {
public:
    virtual void dialog0();
    virtual void dialog1();
    virtual void dialog2();
    virtual void dialog3();
    virtual void dialog4();
    virtual void dialog5();
    virtual void dialog6();
    virtual void dialog7();
    virtual void dialog8();
    virtual void dialog9();
    virtual void dialog10();
    virtual void dialog11();
    virtual void dialog12();
    virtual void dialog13();
    virtual void accept();
};

class CCodeCheck {
public:
    void accept() __asm__("FUN_088837e8");

private:
    int m_check[5];
    CCodeCheckDialog *m_dialog;
};

void CCodeCheck::accept()
{
    CHBTrace trace(&traceCodeCheck);
    m_dialog->accept();
}
