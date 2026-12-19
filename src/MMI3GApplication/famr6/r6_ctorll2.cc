/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZTV9S08daefb4=0x0984f398 _ZN9B08daefb4C2Ev=0x08daeda0 _ZN9S08daefb4C1Ev=0x08daefb4 _ZTV9S08daefe8=0x0984f45c _ZN9B08daefe8C2Ev=0x08daeda0 _ZN9S08daefe8C1Ev=0x08daefe8 _ZTV9S08daf01c=0x0984f68c _ZN9B08daf01cC2Ev=0x08daeda0 _ZN9S08daf01cC1Ev=0x08daf01c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B08daefb4 { B08daefb4(); virtual void v(); char p[12]; int m16, m20, m24; };
struct S08daefb4 : B08daefb4 { long long m28; S08daefb4(); virtual void v(); };
S08daefb4::S08daefb4() { m16 = 0; m20 = 0; m24 = 0; m28 = 0; }

struct B08daefe8 { B08daefe8(); virtual void v(); char p[12]; int m16, m20, m24; };
struct S08daefe8 : B08daefe8 { long long m28; S08daefe8(); virtual void v(); };
S08daefe8::S08daefe8() { m16 = 0; m20 = 0; m24 = 0; m28 = 0; }

struct B08daf01c { B08daf01c(); virtual void v(); char p[12]; int m16, m20, m24; };
struct S08daf01c : B08daf01c { long long m28; S08daf01c(); virtual void v(); };
S08daf01c::S08daf01c() { m16 = 0; m20 = 0; m24 = 0; m28 = 0; }
