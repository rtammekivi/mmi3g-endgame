/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 __movstrSI12_i4=0x0804d180 _ZN9S08f43e00C1ERKS_=0x08f43e00 */

struct P0 { int a, b; };
struct M12 { int a, b, c; };

struct S08f43e00 {
    S08f43e00(const S08f43e00 &o);
    M12 m_0;
};

S08f43e00::S08f43e00(const S08f43e00 &o) : m_0(o.m_0)
{
}
