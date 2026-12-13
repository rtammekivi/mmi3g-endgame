/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN4SnapC1ERKS_=0x0876f624 _ZN4SnapD1Ev=0x0876e40c */
struct Snap { Snap(const Snap &); ~Snap(); char m[68]; };
struct C {
  void set(int v) __asm__("FUN_08770a28");
  void publish(const Snap &s) __asm__("FUN_08770900");
  char pad0[108]; Snap m_6c; char pad1[0x240 - 108 - 68];
  unsigned m_240;
};
void C::set(int v) {
if (v) m_240 |= 8; else m_240 &= ~8;
  Snap s(m_6c);
  publish(s);
}
