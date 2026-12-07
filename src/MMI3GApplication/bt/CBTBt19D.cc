/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN7CReqObjnwEj=0x0807e738 _ZN7CReqObjC1Ei=0x0848f314 _ZN7CReq24AnwEj=0x0807e738 _ZN7CReq24AC1Ei=0x0849302c _ZN7CReq24BnwEj=0x0807e738 _ZN7CReq24BC1Ei=0x0849330c _ZN7CReq28AnwEj=0x0807e738 _ZN7CReq28AC1Eii=0x08493210 _ZN7CReq28BnwEj=0x0807e738 _ZN7CReq28BC1Eii=0x08493114 */

struct CReqObj {
    CReqObj(int handle);
    void *operator new(unsigned size) throw();
    int m_0[2];
};

int newRequestHandle(char *sub) __asm__("FUN_0806fb00");
int postReq08491ed0(char *sub, int a, int b, int c, int d, CReqObj *req) __asm__("FUN_084993f8");
int postReq084911b4(char *sub, int a, int b, int c, int d, CReqObj *req) __asm__("FUN_08499dd4");

void FUN_08491ed0(char *self, int a, int b, int c, int d) __asm__("FUN_08491ed0");
void FUN_08491ed0(char *self, int a, int b, int c, int d)
{
    int handle = newRequestHandle(self + 20);
    CReqObj *req = new CReqObj(handle);
    postReq08491ed0(self + 0x88, a, b, c, d, req);
}

void FUN_084911b4(char *self, int a, int b, int c, int d) __asm__("FUN_084911b4");
void FUN_084911b4(char *self, int a, int b, int c, int d)
{
    int handle = newRequestHandle(self + 20);
    CReqObj *req = new CReqObj(handle);
    postReq084911b4(self + 0x88, a, b, d, c, req);
}

struct CReq24A {
    CReq24A(int handle);
    void *operator new(unsigned size) throw();
    int m_0[6];
};

struct CReq24B {
    CReq24B(int handle);
    void *operator new(unsigned size) throw();
    int m_0[6];
};

struct CReq28A {
    CReq28A(int handle, int value);
    void *operator new(unsigned size) throw();
    int m_0[7];
};

struct CReq28B {
    CReq28B(int handle, int value);
    void *operator new(unsigned size) throw();
    int m_0[7];
};

int call0849a634(char *sub, const int *a, const int *b, CReq24A *req) __asm__("FUN_0849a634");
int call0849b898(char *sub, const int *a, const int *b, CReq24B *req) __asm__("FUN_0849b898");
int call0849b284(char *sub, const int *a, const int *b, const int *c, CReq28A *req) __asm__("FUN_0849b284");
int call0849ac9c(char *sub, const int *a, const int *b, const int *c, CReq28B *req) __asm__("FUN_0849ac9c");

void FUN_0849305c(char *self) __asm__("FUN_0849305c");
void FUN_0849305c(char *self)
{
    int L[2];
    int handle = newRequestHandle(self + 20);
    CReq24A *req = new CReq24A(handle);
    L[0] = 200;
    L[1] = 0;
    call0849a634(self + 0x88, &L[0], &L[1], req);
}

void FUN_0849333c(char *self) __asm__("FUN_0849333c");
void FUN_0849333c(char *self)
{
    int L[2];
    int handle = newRequestHandle(self + 20);
    CReq24B *req = new CReq24B(handle);
    L[0] = 200;
    L[1] = 0;
    call0849b898(self + 0x88, &L[0], &L[1], req);
}

void FUN_08493248(char *self, const int *p) __asm__("FUN_08493248");
void FUN_08493248(char *self, const int *p)
{
    int L[2];
    int handle = newRequestHandle(self + 20);
    CReq28A *req = new CReq28A(handle, *p);
    L[0] = 200;
    L[1] = 0;
    call0849b284(self + 0x88, p, &L[0], &L[1], req);
}

void FUN_0849314c(char *self, const int *p) __asm__("FUN_0849314c");
void FUN_0849314c(char *self, const int *p)
{
    int L[2];
    int handle = newRequestHandle(self + 20);
    CReq28B *req = new CReq28B(handle, *p);
    L[0] = 200;
    L[1] = 0;
    call0849ac9c(self + 0x88, p, &L[0], &L[1], req);
}
