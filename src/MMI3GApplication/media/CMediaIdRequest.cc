/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct T { void call(long long id, int a, unsigned long long b, int c, void *d) __asm__("FUN_0918d768"); };
struct Sub { char pad[20]; long long m_id; unsigned m_1c; };
struct C {
  void f() __asm__("FUN_0879a700");
  char pad0[0x3fc];
  Sub m_3fc;
  char pad41c[0x468 - 0x41c];
  T *m_468;
  char m_46c[4];
};
void C::f() {
  Sub *s = &m_3fc;
  m_468->call(s->m_id, 0, s->m_1c, 0, m_46c);
}
