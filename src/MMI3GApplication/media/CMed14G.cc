/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char s0_087bb0c0[] __asm__("s_096108b8");
extern const char s1_087bb0c0[] __asm__("s_09610e48");

struct Elem087bb0c0 {
    int m_0;
    int m_4;
    CHBString m_8;
};

struct List087bb0c0 {
    int m_count;
    Elem087bb0c0 *at(int i) __asm__("FUN_0877793c");
};

class Obj087bb0c0 {
public:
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
    virtual int *v33();
};

class Cls087bb0c0 {
public:
    CHBString f087bb0c0(List087bb0c0 *l) __asm__("FUN_087bb0c0");
    char m_pad0[0x40c];
    Obj087bb0c0 *m_40c;
};

CHBString Cls087bb0c0::f087bb0c0(List087bb0c0 *l)
{
    int *p = m_40c->v33();
    int start = 0;
    if (*p)
        start = 2;
    CHBString result(s0_087bb0c0);
    for (int i = start; i < l->m_count; i++)
        result.append(l->at(i)->m_8 + CHBString(s0_087bb0c0));
    if (result == CHBString(s1_087bb0c0))
        result = s0_087bb0c0;
    return result;
}
