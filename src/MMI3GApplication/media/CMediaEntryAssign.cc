/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct Str { Str &operator=(const Str &) __asm__("FUN_080641d0"); int m; };
struct T { T &operator=(const T &o) __asm__("FUN_0879da68"); long long m_0; long long m_8; int m_10; Str m_14; Str m_18; int m_1c; };
T &T::operator=(const T &o) { m_0 = o.m_0; m_8 = o.m_8; m_10 = o.m_10; m_14 = o.m_14; m_18 = o.m_18; m_1c = o.m_1c; return *this; }
