/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1ZC1Ev=0x087935d4 _ZN1YC1Ev=0x0879e9e4 */
struct Z { int a; long long b; long long c; int d; Z(); };
Z::Z() : a(0), b(0), c(0), d(0) {}
extern char g_09a31390[] __asm__("d_09a31390");
struct Y { int m_0; long long m_4; int m_c; int m_10; int m_14; int m_18; void *m_1c; int m_20; int m_24; long long m_28; Y(); };
Y::Y() : m_0(-1), m_4(0), m_c(0), m_10(0), m_14(0), m_18(0), m_1c(g_09a31390), m_20(0), m_24(0), m_28(0) {}
