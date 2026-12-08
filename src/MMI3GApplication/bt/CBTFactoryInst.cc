/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x0807e738 _ZN9S08488ec0C1Eiii=0x08488070 _ZN9S0849db1cC1Eiii=0x08498dcc _ZN9S0849db90C1Eiii=0x08497b74 _ZN9S0849f654C1Eiii=0x0849eeb8 _ZN9S084a07dcC1Eiii=0x084a038c _ZN9S084a0850C1Eiii=0x084a029c _ZN9S084a53a4C1Eiii=0x084a2588 _ZN9S084a5418C1Eiii=0x084a2498 _ZN9S084a6e00C1Eiii=0x084a6c68 _ZN9S084b8610C1Eiii=0x084b0b0c _ZN9S084b8684C1Eiii=0x084b0568 _ZN9S084bcab4C1Eiii=0x084bc6c8 _ZN9S084c100cC1Eiii=0x084be644 _ZN9S084c1080C1Eiii=0x084be528 */
void *operator new(unsigned size) throw();

struct S08488ec0 { S08488ec0(int a0, int a1, int a2); char m_d[16]; };
S08488ec0 *create08488ec0(const int *m) __asm__("FUN_08488ec0");
S08488ec0 *create08488ec0(const int *m) { return new S08488ec0(m[1], m[2], m[3]); }

struct S0849db1c { S0849db1c(int a0, int a1, int a2); char m_d[16]; };
S0849db1c *create0849db1c(const int *m) __asm__("FUN_0849db1c");
S0849db1c *create0849db1c(const int *m) { return new S0849db1c(m[1], m[2], m[3]); }

struct S0849db90 { S0849db90(int a0, int a1, int a2); char m_d[16]; };
S0849db90 *create0849db90(const int *m) __asm__("FUN_0849db90");
S0849db90 *create0849db90(const int *m) { return new S0849db90(m[1], m[2], m[3]); }

struct S0849f654 { S0849f654(int a0, int a1, int a2); char m_d[16]; };
S0849f654 *create0849f654(const int *m) __asm__("FUN_0849f654");
S0849f654 *create0849f654(const int *m) { return new S0849f654(m[1], m[2], m[3]); }

struct S084a07dc { S084a07dc(int a0, int a1, int a2); char m_d[16]; };
S084a07dc *create084a07dc(const int *m) __asm__("FUN_084a07dc");
S084a07dc *create084a07dc(const int *m) { return new S084a07dc(m[1], m[2], m[3]); }

struct S084a0850 { S084a0850(int a0, int a1, int a2); char m_d[16]; };
S084a0850 *create084a0850(const int *m) __asm__("FUN_084a0850");
S084a0850 *create084a0850(const int *m) { return new S084a0850(m[1], m[2], m[3]); }

struct S084a53a4 { S084a53a4(int a0, int a1, int a2); char m_d[16]; };
S084a53a4 *create084a53a4(const int *m) __asm__("FUN_084a53a4");
S084a53a4 *create084a53a4(const int *m) { return new S084a53a4(m[1], m[2], m[3]); }

struct S084a5418 { S084a5418(int a0, int a1, int a2); char m_d[16]; };
S084a5418 *create084a5418(const int *m) __asm__("FUN_084a5418");
S084a5418 *create084a5418(const int *m) { return new S084a5418(m[1], m[2], m[3]); }

struct S084a6e00 { S084a6e00(int a0, int a1, int a2); char m_d[16]; };
S084a6e00 *create084a6e00(const int *m) __asm__("FUN_084a6e00");
S084a6e00 *create084a6e00(const int *m) { return new S084a6e00(m[1], m[2], m[3]); }

struct S084b8610 { S084b8610(int a0, int a1, int a2); char m_d[16]; };
S084b8610 *create084b8610(const int *m) __asm__("FUN_084b8610");
S084b8610 *create084b8610(const int *m) { return new S084b8610(m[1], m[2], m[3]); }

struct S084b8684 { S084b8684(int a0, int a1, int a2); char m_d[16]; };
S084b8684 *create084b8684(const int *m) __asm__("FUN_084b8684");
S084b8684 *create084b8684(const int *m) { return new S084b8684(m[1], m[2], m[3]); }

struct S084bcab4 { S084bcab4(int a0, int a1, int a2); char m_d[16]; };
S084bcab4 *create084bcab4(const int *m) __asm__("FUN_084bcab4");
S084bcab4 *create084bcab4(const int *m) { return new S084bcab4(m[1], m[2], m[3]); }

struct S084c100c { S084c100c(int a0, int a1, int a2); char m_d[16]; };
S084c100c *create084c100c(const int *m) __asm__("FUN_084c100c");
S084c100c *create084c100c(const int *m) { return new S084c100c(m[1], m[2], m[3]); }

struct S084c1080 { S084c1080(int a0, int a1, int a2); char m_d[16]; };
S084c1080 *create084c1080(const int *m) __asm__("FUN_084c1080");
S084c1080 *create084c1080(const int *m) { return new S084c1080(m[1], m[2], m[3]); }
