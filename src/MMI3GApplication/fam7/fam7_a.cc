/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void g0808489c(int *) __asm__("FUN_0808489c");
void *g0807e760(int) __asm__("FUN_0807e760");

void f0840ee74(int *self) __asm__("FUN_0840ee74");
void f0840ee74(int *self) { g0808489c(self); self[2] = (int)g0807e760(self[1] << 2); self[3] = 0; }
void f0840eea4(int *self) __asm__("FUN_0840eea4");
void f0840eea4(int *self) { g0808489c(self); self[2] = (int)g0807e760(self[1] << 2); self[3] = 0; }
void f0840eed4(int *self) __asm__("FUN_0840eed4");
void f0840eed4(int *self) { g0808489c(self); self[2] = (int)g0807e760(self[1] << 2); self[3] = 0; }

void f084161dc(int *self) __asm__("FUN_084161dc");
void f084161dc(int *self) { int *o = (int *)self[1]; (*(void (**)(int *, const int &))(*o + 24))(o, 0); }
void f084161fc(int *self) __asm__("FUN_084161fc");
void f084161fc(int *self) { int *o = (int *)self[1]; (*(void (**)(int *, const int &))(*o + 24))(o, 0); }
void f084164d8(int *self) __asm__("FUN_084164d8");
void f084164d8(int *self) { int *o = (int *)self[1]; (*(void (**)(int *, const int &))(*o + 32))(o, 3); }
void f084164f8(int *self) __asm__("FUN_084164f8");
void f084164f8(int *self) { int *o = (int *)self[1]; (*(void (**)(int *, const int &))(*o + 32))(o, 2); }
