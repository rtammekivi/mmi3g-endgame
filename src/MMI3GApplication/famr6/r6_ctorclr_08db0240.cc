/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZTV9S08db0240=0x0984f504 _ZN9B08db0240C2Ev=0x08daeda0 _ZN9L08db0240C1Ei=0x08db01ac _ZN9S08db0240C1Ei=0x08db0240 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct P08db0240 { int a, b; void clear() { a = 0; b = 0; } };
struct B08db0240 { B08db0240(); virtual void v(); char p[12]; P08db0240 q; char r[8]; };
struct L08db0240 { L08db0240(int); };
struct S08db0240 : B08db0240 { int m32, m36, m40; long long m44; L08db0240 l; S08db0240(int x); virtual void v(); };
S08db0240::S08db0240(int x) : m32(x), m36(0), m40(0), m44(0), l(4) { q.clear(); }
