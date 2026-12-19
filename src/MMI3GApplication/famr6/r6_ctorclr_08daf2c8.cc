/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZTV9S08daf2c8=0x0984f408 _ZN9B08daf2c8C2Ev=0x08daeda0 _ZN9L08daf2c8C1Ei=0x08daf234 _ZN9S08daf2c8C1Ev=0x08daf2c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct P08daf2c8 { int a, b; void clear() { a = 0; b = 0; } };
struct B08daf2c8 { B08daf2c8(); virtual void v(); char p[12]; P08daf2c8 q; char r[8]; };
struct L08daf2c8 { L08daf2c8(int); };
struct S08daf2c8 : B08daf2c8 { int m32, m36, m40; long long m44; L08daf2c8 l; S08daf2c8(); virtual void v(); };
S08daf2c8::S08daf2c8() : m32(0), m36(0), m40(0), m44(0), l(4) { q.clear(); }
