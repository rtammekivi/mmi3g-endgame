/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
struct Str { Str & operator=(const Str &) __asm__("FUN_08078b38"); int m; };
struct Base { void init(int, int) __asm__("FUN_083337b0"); char pad[16]; };
struct C : Base {
  void f(const Str &a, int b, const Str &c) __asm__("FUN_08f630ec");
  Str m_10; int m_14x; Str m_18;
};
void C::f(const Str &a, int b, const Str &c) {
init(0x100, 0x100); m_10 = a; m_14x = b; m_18 = c;
}
