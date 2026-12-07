/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11ExtMed7KeyBC1Ev=0x085d43e8 _ZN11ExtMed7KeyBD1Ev=0x085d4898 _ZN11ExtMed7KeyAC1EiRK11ExtMed7KeyB=0x085d7a54 _ZN11ExtMed7KeyAD1Ev=0x085d48f0 _ZN11ExtMed7KeyCC1Ev=0x085d43b0 _ZN11ExtMed7KeyCD1Ev=0x085d4908 _ZN11ExtMed7KeyDC1EiRK11ExtMed7KeyC=0x085d6104 _ZN11ExtMed7KeyDD1Ev=0x085d4960 */

void *at085d92e0(void *self, int i) __asm__("FUN_085d5d28");
int cmp085d92e0(void *self, void *elem, int key) __asm__("FUN_085d7bf8");
int f085d928c(char *self, int key) __asm__("FUN_085d928c");
int f085d92e0(char *self, int key) __asm__("FUN_085d92e0");
int f085d9338(char *self, int key) __asm__("FUN_085d9338");
int f085d7d84(char *self, int key) __asm__("FUN_085d7d84");
int f085d7ddc(char *self, int key) __asm__("FUN_085d7ddc");

int f085d92e0(char *self, int key)
{
    int idx = f085d928c(self, key);
    if (idx >= *(int *)self || cmp085d92e0(self + 44, at085d92e0(self, idx), key))
        idx = -1;
    return idx;
}

struct ExtMed7KeyB {
    ExtMed7KeyB();
    ~ExtMed7KeyB();
    int m_[6];
};

struct ExtMed7KeyA {
    ExtMed7KeyA(int a, const ExtMed7KeyB &b);
    ~ExtMed7KeyA();
    int m_[7];
};

int call085d92e0(char *self, const ExtMed7KeyA &k) __asm__("FUN_085d92e0");

int f085d9338(char *self, int key)
{
    return call085d92e0(self, ExtMed7KeyA(key, ExtMed7KeyB()));
}

struct ExtMed7KeyC {
    ExtMed7KeyC();
    ~ExtMed7KeyC();
    int m_[14];
};

struct ExtMed7KeyD {
    ExtMed7KeyD(int a, const ExtMed7KeyC &b);
    ~ExtMed7KeyD();
    int m_[15];
};

int call085d7d84(char *self, const ExtMed7KeyD &k) __asm__("FUN_085d7d84");

int f085d7ddc(char *self, int key)
{
    return call085d7d84(self, ExtMed7KeyD(key, ExtMed7KeyC()));
}
