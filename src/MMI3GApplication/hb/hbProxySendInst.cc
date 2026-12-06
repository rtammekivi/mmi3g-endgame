/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void putB(char *p, const char &v) { *p = v; }
static inline void putW(char *p, const short &v) { *(short *)p = v; }

char *newMsg08105f78(CHBProxy *self, int kind) __asm__("FUN_08105c90");
void send08105f78(CHBProxy *self, const int * p1) __asm__("FUN_08105f78");

void send08105f78(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08105f78(self, 16);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = *p1;
    proxySend(self, msg);
}

char *newMsg0838dc50(CHBProxy *self, int kind) __asm__("FUN_0838dc00");
void send0838dc50(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_0838dc50");

void send0838dc50(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg0838dc50(self, 0);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg0838dc8c(CHBProxy *self, int kind) __asm__("FUN_0838dc00");
void send0838dc8c(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_0838dc8c");

void send0838dc8c(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg0838dc8c(self, 1);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg0838dcc8(CHBProxy *self, int kind) __asm__("FUN_0838dc00");
void send0838dcc8(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_0838dcc8");

void send0838dcc8(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg0838dcc8(self, 2);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg0838dd04(CHBProxy *self, int kind) __asm__("FUN_0838dc00");
void send0838dd04(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_0838dd04");

void send0838dd04(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg0838dd04(self, 3);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg083911ac(CHBProxy *self, int kind) __asm__("FUN_0839089c");
void send083911ac(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_083911ac");

void send083911ac(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg083911ac(self, 22);
    char *body0 = msg + 56;
    *(int *)(body0 + 4) = *p1;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg08395814(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send08395814(CHBProxy *self, const int * p1) __asm__("FUN_08395814");

void send08395814(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08395814(self, 16);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg08395894(CHBProxy *self, int kind) __asm__("FUN_083953f0");
void send08395894(CHBProxy *self, const int * p1) __asm__("FUN_08395894");

void send08395894(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08395894(self, 18);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = *p1;
    proxySend(self, msg);
}

char *newMsg08462504(CHBProxy *self, int kind) __asm__("FUN_08462024");
void send08462504(CHBProxy *self, const int * p1) __asm__("FUN_08462504");

void send08462504(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08462504(self, 15);
    char *body0 = msg + 120;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg08465e8c(CHBProxy *self, int kind) __asm__("FUN_08465b80");
void send08465e8c(CHBProxy *self, const int * p1) __asm__("FUN_08465e8c");

void send08465e8c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08465e8c(self, 10);
    char *body0 = msg + 120;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg0846f9dc(CHBProxy *self, int kind) __asm__("FUN_0846f988");
void send0846f9dc(CHBProxy *self, char p1) __asm__("FUN_0846f9dc");

void send0846f9dc(CHBProxy *self, char p1)
{
    char *msg = newMsg0846f9dc(self, 18);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0846fbac(CHBProxy *self, int kind) __asm__("FUN_0846f988");
void send0846fbac(CHBProxy *self, const int * p1) __asm__("FUN_0846fbac");

void send0846fbac(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0846fbac(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 52) = *p1;
    proxySend(self, msg);
}

char *newMsg0846fbe4(CHBProxy *self, int kind) __asm__("FUN_0846f988");
void send0846fbe4(CHBProxy *self, const int * p1) __asm__("FUN_0846fbe4");

void send0846fbe4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0846fbe4(self, 8);
    char *body0 = msg + 56;
    *(int *)(body0 + 56) = *p1;
    proxySend(self, msg);
}

char *newMsg08478220(CHBProxy *self, int kind) __asm__("FUN_08478014");
void send08478220(CHBProxy *self, char p1) __asm__("FUN_08478220");

void send08478220(CHBProxy *self, char p1)
{
    char *msg = newMsg08478220(self, 7);
    char *body0 = msg + 105;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08478258(CHBProxy *self, int kind) __asm__("FUN_08478014");
void send08478258(CHBProxy *self, char p1) __asm__("FUN_08478258");

void send08478258(CHBProxy *self, char p1)
{
    char *msg = newMsg08478258(self, 8);
    char *body0 = msg + 106;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08478290(CHBProxy *self, int kind) __asm__("FUN_08478014");
void send08478290(CHBProxy *self, const int * p1) __asm__("FUN_08478290");

void send08478290(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08478290(self, 9);
    char *body0 = msg + 56;
    *(int *)(body0 + 52) = *p1;
    proxySend(self, msg);
}

char *newMsg08705aa8(CHBProxy *self, int kind) __asm__("FUN_087059fc");
void send08705aa8(CHBProxy *self, short p1, int p2) __asm__("FUN_08705aa8");

void send08705aa8(CHBProxy *self, short p1, int p2)
{
    char *msg = newMsg08705aa8(self, 1);
    char *body0 = msg + 56;
    putW(body0 + 0, p1);
    *(int *)(body0 + 4) = p2;
    proxySend(self, msg);
}

char *newMsg087111ec(CHBProxy *self, int kind) __asm__("FUN_08711134");
void send087111ec(CHBProxy *self, const int * p1) __asm__("FUN_087111ec");

void send087111ec(CHBProxy *self, const int * p1)
{
    char *msg = newMsg087111ec(self, 19);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg0871125c(CHBProxy *self, int kind) __asm__("FUN_08711134");
void send0871125c(CHBProxy *self, const int * p1) __asm__("FUN_0871125c");

void send0871125c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0871125c(self, 24);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg087198e4(CHBProxy *self, int kind) __asm__("FUN_08719630");
void send087198e4(CHBProxy *self, const int * p1) __asm__("FUN_087198e4");

void send087198e4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg087198e4(self, 12);
    char *body0 = msg + 120;
    *(int *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

char *newMsg0871991c(CHBProxy *self, int kind) __asm__("FUN_08719630");
void send0871991c(CHBProxy *self, const int * p1) __asm__("FUN_0871991c");

void send0871991c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0871991c(self, 13);
    char *body0 = msg + 120;
    *(int *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

char *newMsg087199a4(CHBProxy *self, int kind) __asm__("FUN_08719630");
void send087199a4(CHBProxy *self, const int * p1) __asm__("FUN_087199a4");

void send087199a4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg087199a4(self, 16);
    char *body0 = msg + 120;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg0871b8f8(CHBProxy *self, int kind) __asm__("FUN_0871b8a8");
void send0871b8f8(CHBProxy *self, const int * p1, char p2) __asm__("FUN_0871b8f8");

void send0871b8f8(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg0871b8f8(self, 0);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg0871b93c(CHBProxy *self, int kind) __asm__("FUN_0871b8a8");
void send0871b93c(CHBProxy *self, const int * p1) __asm__("FUN_0871b93c");

void send0871b93c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0871b93c(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg0871df08(CHBProxy *self, int kind) __asm__("FUN_0871deb8");
void send0871df08(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_0871df08");

void send0871df08(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg0871df08(self, 0);
    *(int *)(msg + 56) = *p1;
    *(int *)(msg + 60) = *p2;
    proxySend(self, msg);
}

char *newMsg08720dc8(CHBProxy *self, int kind) __asm__("FUN_08720cfc");
void send08720dc8(CHBProxy *self, char p1) __asm__("FUN_08720dc8");

void send08720dc8(CHBProxy *self, char p1)
{
    char *msg = newMsg08720dc8(self, 0);
    char *body0 = msg + 60;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08720ed8(CHBProxy *self, int kind) __asm__("FUN_08720cfc");
void send08720ed8(CHBProxy *self, char p1) __asm__("FUN_08720ed8");

void send08720ed8(CHBProxy *self, char p1)
{
    char *msg = newMsg08720ed8(self, 3);
    char *body0 = msg + 61;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08723d40(CHBProxy *self, int kind) __asm__("FUN_08723c44");
void send08723d40(CHBProxy *self, short p1) __asm__("FUN_08723d40");

void send08723d40(CHBProxy *self, short p1)
{
    char *msg = newMsg08723d40(self, 2);
    char *body0 = msg + 60;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08731efc(CHBProxy *self, int kind) __asm__("FUN_087319a4");
void send08731efc(CHBProxy *self, const int * p1) __asm__("FUN_08731efc");

void send08731efc(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08731efc(self, 20);
    char *body0 = msg + 56;
    *(int *)(body0 + 52) = *p1;
    proxySend(self, msg);
}

char *newMsg0876b898(CHBProxy *self, int kind) __asm__("FUN_0876b768");
void send0876b898(CHBProxy *self, const int * p1) __asm__("FUN_0876b898");

void send0876b898(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0876b898(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg0876b8d0(CHBProxy *self, int kind) __asm__("FUN_0876b768");
void send0876b8d0(CHBProxy *self, const int * p1) __asm__("FUN_0876b8d0");

void send0876b8d0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0876b8d0(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = *p1;
    proxySend(self, msg);
}

char *newMsg0876b9b8(CHBProxy *self, int kind) __asm__("FUN_0876b768");
void send0876b9b8(CHBProxy *self, const int * p1) __asm__("FUN_0876b9b8");

void send0876b9b8(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0876b9b8(self, 0);
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = *p1;
    proxySend(self, msg);
}

char *newMsg0876bbe0(CHBProxy *self, int kind) __asm__("FUN_0876b768");
void send0876bbe0(CHBProxy *self, const int * p1) __asm__("FUN_0876bbe0");

void send0876bbe0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0876bbe0(self, 23);
    char *body0 = msg + 56;
    *(int *)(body0 + 56) = *p1;
    proxySend(self, msg);
}

char *newMsg0876bc18(CHBProxy *self, int kind) __asm__("FUN_0876b768");
void send0876bc18(CHBProxy *self, char p1) __asm__("FUN_0876bc18");

void send0876bc18(CHBProxy *self, char p1)
{
    char *msg = newMsg0876bc18(self, 25);
    char *body0 = msg + 108;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0876bc50(CHBProxy *self, int kind) __asm__("FUN_0876b768");
void send0876bc50(CHBProxy *self, const int * p1) __asm__("FUN_0876bc50");

void send0876bc50(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0876bc50(self, 26);
    char *body0 = msg + 56;
    *(int *)(body0 + 60) = *p1;
    proxySend(self, msg);
}

char *newMsg08d2af64(CHBProxy *self, int kind) __asm__("FUN_08d2aea4");
void send08d2af64(CHBProxy *self, short p1) __asm__("FUN_08d2af64");

void send08d2af64(CHBProxy *self, short p1)
{
    char *msg = newMsg08d2af64(self, 2);
    char *body0 = msg + 64;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08d2afe0(CHBProxy *self, int kind) __asm__("FUN_08d2aea4");
void send08d2afe0(CHBProxy *self, const int * p1) __asm__("FUN_08d2afe0");

void send08d2afe0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08d2afe0(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 44) = *p1;
    proxySend(self, msg);
}

char *newMsg08dca950(CHBProxy *self, int kind) __asm__("FUN_08dca898");
void send08dca950(CHBProxy *self, char p1, int p2) __asm__("FUN_08dca950");

void send08dca950(CHBProxy *self, char p1, int p2)
{
    char *msg = newMsg08dca950(self, 10);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    *(int *)(body0 + 36) = p2;
    proxySend(self, msg);
}

char *newMsg08dca990(CHBProxy *self, int kind) __asm__("FUN_08dca898");
void send08dca990(CHBProxy *self, char p1, int p2) __asm__("FUN_08dca990");

void send08dca990(CHBProxy *self, char p1, int p2)
{
    char *msg = newMsg08dca990(self, 27);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    *(int *)(body0 + 40) = p2;
    proxySend(self, msg);
}

char *newMsg08dcaaa0(CHBProxy *self, int kind) __asm__("FUN_08dca898");
void send08dcaaa0(CHBProxy *self, const int * p1) __asm__("FUN_08dcaaa0");

void send08dcaaa0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08dcaaa0(self, 18);
    char *body0 = msg + 120;
    *(int *)(body0 + 36) = *p1;
    proxySend(self, msg);
}

char *newMsg08dcaad8(CHBProxy *self, int kind) __asm__("FUN_08dca898");
void send08dcaad8(CHBProxy *self, const int * p1) __asm__("FUN_08dcaad8");

void send08dcaad8(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08dcaad8(self, 38);
    char *body0 = msg + 120;
    *(int *)(body0 + 44) = *p1;
    proxySend(self, msg);
}

char *newMsg08dcfc58(CHBProxy *self, int kind) __asm__("FUN_08dcfb90");
void send08dcfc58(CHBProxy *self, const int * p1) __asm__("FUN_08dcfc58");

void send08dcfc58(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08dcfc58(self, 24);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    proxySend(self, msg);
}

char *newMsg08fad1c0(CHBProxy *self, int kind) __asm__("FUN_08fad170");
void send08fad1c0(CHBProxy *self, char p1) __asm__("FUN_08fad1c0");

void send08fad1c0(CHBProxy *self, char p1)
{
    char *msg = newMsg08fad1c0(self, 0);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08fae37c(CHBProxy *self, int kind) __asm__("FUN_08fae2cc");
void send08fae37c(CHBProxy *self, const int * p1, char p2) __asm__("FUN_08fae37c");

void send08fae37c(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg08fae37c(self, 0);
    *(int *)(msg + 60) = *p1;
    char *body0 = msg + 64;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg08fae52c(CHBProxy *self, int kind) __asm__("FUN_08fae2cc");
void send08fae52c(CHBProxy *self, const int * p1) __asm__("FUN_08fae52c");

void send08fae52c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08fae52c(self, 12);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg08faf114(CHBProxy *self, int kind) __asm__("FUN_08faef8c");
void send08faf114(CHBProxy *self, char p1) __asm__("FUN_08faf114");

void send08faf114(CHBProxy *self, char p1)
{
    char *msg = newMsg08faf114(self, 8);
    char *body0 = msg + 80;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08faf14c(CHBProxy *self, int kind) __asm__("FUN_08faef8c");
void send08faf14c(CHBProxy *self, char p1) __asm__("FUN_08faf14c");

void send08faf14c(CHBProxy *self, char p1)
{
    char *msg = newMsg08faf14c(self, 13);
    char *body0 = msg + 81;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg08faf1f4(CHBProxy *self, int kind) __asm__("FUN_08faef8c");
void send08faf1f4(CHBProxy *self, const int * p1) __asm__("FUN_08faf1f4");

void send08faf1f4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08faf1f4(self, 12);
    char *body0 = msg + 120;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg08faf22c(CHBProxy *self, int kind) __asm__("FUN_08faef8c");
void send08faf22c(CHBProxy *self, const int * p1) __asm__("FUN_08faf22c");

void send08faf22c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg08faf22c(self, 17);
    char *body0 = msg + 56;
    *(int *)(body0 + 44) = *p1;
    proxySend(self, msg);
}

char *newMsg090607e4(CHBProxy *self, int kind) __asm__("FUN_09060794");
void send090607e4(CHBProxy *self, short p1) __asm__("FUN_090607e4");

void send090607e4(CHBProxy *self, short p1)
{
    char *msg = newMsg090607e4(self, 0);
    char *body0 = msg + 56;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0906081c(CHBProxy *self, int kind) __asm__("FUN_09060794");
void send0906081c(CHBProxy *self, short p1) __asm__("FUN_0906081c");

void send0906081c(CHBProxy *self, short p1)
{
    char *msg = newMsg0906081c(self, 1);
    char *body0 = msg + 58;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg09060854(CHBProxy *self, int kind) __asm__("FUN_09060794");
void send09060854(CHBProxy *self, short p1) __asm__("FUN_09060854");

void send09060854(CHBProxy *self, short p1)
{
    char *msg = newMsg09060854(self, 2);
    char *body0 = msg + 60;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0906088c(CHBProxy *self, int kind) __asm__("FUN_09060794");
void send0906088c(CHBProxy *self, short p1) __asm__("FUN_0906088c");

void send0906088c(CHBProxy *self, short p1)
{
    char *msg = newMsg0906088c(self, 3);
    char *body0 = msg + 60;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg090608c4(CHBProxy *self, int kind) __asm__("FUN_09060794");
void send090608c4(CHBProxy *self, short p1) __asm__("FUN_090608c4");

void send090608c4(CHBProxy *self, short p1)
{
    char *msg = newMsg090608c4(self, 4);
    char *body0 = msg + 60;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg090650c8(CHBProxy *self, int kind) __asm__("FUN_09065074");
int assign090650c8_906176c(void *dst, const void *src) __asm__("FUN_0906176c");
void send090650c8(CHBProxy *self, char p1, const void * p2) __asm__("FUN_090650c8");

void send090650c8(CHBProxy *self, char p1, const void * p2)
{
    char *msg = newMsg090650c8(self, 7);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    assign090650c8_906176c(msg + 60, p2);
    proxySend(self, msg);
}

char *newMsg0906511c(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send0906511c(CHBProxy *self, char p1, int p2) __asm__("FUN_0906511c");

void send0906511c(CHBProxy *self, char p1, int p2)
{
    char *msg = newMsg0906511c(self, 6);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    *(int *)(body0 + 20) = p2;
    proxySend(self, msg);
}

char *newMsg0906515c(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send0906515c(CHBProxy *self, char p1, int p2) __asm__("FUN_0906515c");

void send0906515c(CHBProxy *self, char p1, int p2)
{
    char *msg = newMsg0906515c(self, 20);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    *(int *)(body0 + 24) = p2;
    proxySend(self, msg);
}

char *newMsg090651ec(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send090651ec(CHBProxy *self, char p1) __asm__("FUN_090651ec");

void send090651ec(CHBProxy *self, char p1)
{
    char *msg = newMsg090651ec(self, 13);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg09065224(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send09065224(CHBProxy *self, const int * p1) __asm__("FUN_09065224");

void send09065224(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09065224(self, 27);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg0906525c(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send0906525c(CHBProxy *self, const int * p1) __asm__("FUN_0906525c");

void send0906525c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0906525c(self, 12);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = *p1;
    proxySend(self, msg);
}

char *newMsg090653d0(CHBProxy *self, int kind) __asm__("FUN_09065074");
void send090653d0(CHBProxy *self, short p1) __asm__("FUN_090653d0");

void send090653d0(CHBProxy *self, short p1)
{
    char *msg = newMsg090653d0(self, 1);
    char *body0 = msg + 116;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0912bdc0(CHBProxy *self, int kind) __asm__("FUN_0912bd08");
void send0912bdc0(CHBProxy *self, int p1, short p2) __asm__("FUN_0912bdc0");

void send0912bdc0(CHBProxy *self, int p1, short p2)
{
    char *msg = newMsg0912bdc0(self, 0);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = p1;
    char *body1 = msg + 68;
    putW(body1 + 0, p2);
    proxySend(self, msg);
}

char *newMsg0912be04(CHBProxy *self, int kind) __asm__("FUN_0912bd08");
void send0912be04(CHBProxy *self, const int * p1) __asm__("FUN_0912be04");

void send0912be04(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0912be04(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg0912be3c(CHBProxy *self, int kind) __asm__("FUN_0912bd08");
void send0912be3c(CHBProxy *self, const int * p1) __asm__("FUN_0912be3c");

void send0912be3c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0912be3c(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = *p1;
    proxySend(self, msg);
}

char *newMsg0912beac(CHBProxy *self, int kind) __asm__("FUN_0912bd08");
void send0912beac(CHBProxy *self, const int * p1) __asm__("FUN_0912beac");

void send0912beac(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0912beac(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg0912bee4(CHBProxy *self, int kind) __asm__("FUN_0912bd08");
void send0912bee4(CHBProxy *self, const int * p1) __asm__("FUN_0912bee4");

void send0912bee4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0912bee4(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = *p1;
    proxySend(self, msg);
}

char *newMsg0912bf1c(CHBProxy *self, int kind) __asm__("FUN_0912bd08");
void send0912bf1c(CHBProxy *self, const int * p1) __asm__("FUN_0912bf1c");

void send0912bf1c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0912bf1c(self, 8);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = *p1;
    proxySend(self, msg);
}

char *newMsg0912bf54(CHBProxy *self, int kind) __asm__("FUN_0912bd08");
void send0912bf54(CHBProxy *self, int p1, const int * p2, short p3) __asm__("FUN_0912bf54");

void send0912bf54(CHBProxy *self, int p1, const int * p2, short p3)
{
    char *msg = newMsg0912bf54(self, 9);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = p1;
    *(int *)(body0 + 40) = *p2;
    char *body1 = msg + 68;
    putW(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg0912bfa0(CHBProxy *self, int kind) __asm__("FUN_0912bd08");
void send0912bfa0(CHBProxy *self, const int * p1) __asm__("FUN_0912bfa0");

void send0912bfa0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0912bfa0(self, 10);
    char *body0 = msg + 56;
    *(int *)(body0 + 44) = *p1;
    proxySend(self, msg);
}

char *newMsg0912f4e8(CHBProxy *self, int kind) __asm__("FUN_0912f464");
void send0912f4e8(CHBProxy *self, char p1) __asm__("FUN_0912f4e8");

void send0912f4e8(CHBProxy *self, char p1)
{
    char *msg = newMsg0912f4e8(self, 3);
    char *body0 = msg + 60;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0912f520(CHBProxy *self, int kind) __asm__("FUN_0912f464");
void send0912f520(CHBProxy *self, const int * p1) __asm__("FUN_0912f520");

void send0912f520(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0912f520(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg0912f558(CHBProxy *self, int kind) __asm__("FUN_0912f464");
void send0912f558(CHBProxy *self, int p1, char p2) __asm__("FUN_0912f558");

void send0912f558(CHBProxy *self, int p1, char p2)
{
    char *msg = newMsg0912f558(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = p1;
    char *body1 = msg + 72;
    putB(body1 + 0, p2);
    proxySend(self, msg);
}

char *newMsg0912f59c(CHBProxy *self, int kind) __asm__("FUN_0912f464");
void send0912f59c(CHBProxy *self, const int * p1) __asm__("FUN_0912f59c");

void send0912f59c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0912f59c(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = *p1;
    proxySend(self, msg);
}

char *newMsg0912f61c(CHBProxy *self, int kind) __asm__("FUN_0912f464");
void send0912f61c(CHBProxy *self, const int * p1) __asm__("FUN_0912f61c");

void send0912f61c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0912f61c(self, 0);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = *p1;
    proxySend(self, msg);
}

char *newMsg0912f654(CHBProxy *self, int kind) __asm__("FUN_0912f464");
void send0912f654(CHBProxy *self, char p1) __asm__("FUN_0912f654");

void send0912f654(CHBProxy *self, char p1)
{
    char *msg = newMsg0912f654(self, 1);
    char *body0 = msg + 96;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0914832c(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send0914832c(CHBProxy *self, const int * p1) __asm__("FUN_0914832c");

void send0914832c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0914832c(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg09148364(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send09148364(CHBProxy *self, const int * p1) __asm__("FUN_09148364");

void send09148364(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09148364(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg0914839c(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send0914839c(CHBProxy *self, const int * p1) __asm__("FUN_0914839c");

void send0914839c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0914839c(self, 8);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg09148524(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send09148524(CHBProxy *self, const int * p1) __asm__("FUN_09148524");

void send09148524(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09148524(self, 14);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

char *newMsg09148674(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send09148674(CHBProxy *self, const int * p1) __asm__("FUN_09148674");

void send09148674(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09148674(self, 18);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = *p1;
    proxySend(self, msg);
}

char *newMsg091486ac(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send091486ac(CHBProxy *self, const int * p1) __asm__("FUN_091486ac");

void send091486ac(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091486ac(self, 19);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = *p1;
    proxySend(self, msg);
}

char *newMsg09148754(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send09148754(CHBProxy *self, const int * p1) __asm__("FUN_09148754");

void send09148754(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09148754(self, 21);
    char *body0 = msg + 56;
    *(int *)(body0 + 44) = *p1;
    proxySend(self, msg);
}

char *newMsg0914ebf0(CHBProxy *self, int kind) __asm__("FUN_0914ead0");
void send0914ebf0(CHBProxy *self, const int * p1) __asm__("FUN_0914ebf0");

void send0914ebf0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0914ebf0(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg0914ec28(CHBProxy *self, int kind) __asm__("FUN_0914ead0");
void send0914ec28(CHBProxy *self, const int * p1) __asm__("FUN_0914ec28");

void send0914ec28(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0914ec28(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = *p1;
    proxySend(self, msg);
}

char *newMsg09152750(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send09152750(CHBProxy *self, const int * p1) __asm__("FUN_09152750");

void send09152750(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09152750(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg091527c0(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send091527c0(CHBProxy *self, const int * p1) __asm__("FUN_091527c0");

void send091527c0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091527c0(self, 13);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg0915282c(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send0915282c(CHBProxy *self, const int * p1) __asm__("FUN_0915282c");

void send0915282c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915282c(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = *p1;
    proxySend(self, msg);
}

char *newMsg09152864(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send09152864(CHBProxy *self, const int * p1) __asm__("FUN_09152864");

void send09152864(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09152864(self, 3);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

char *newMsg0915289c(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send0915289c(CHBProxy *self, const int * p1) __asm__("FUN_0915289c");

void send0915289c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915289c(self, 10);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg091528d4(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send091528d4(CHBProxy *self, const int * p1) __asm__("FUN_091528d4");

void send091528d4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091528d4(self, 0);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = *p1;
    proxySend(self, msg);
}

char *newMsg0915290c(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send0915290c(CHBProxy *self, const int * p1) __asm__("FUN_0915290c");

void send0915290c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915290c(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = *p1;
    proxySend(self, msg);
}

char *newMsg09152944(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send09152944(CHBProxy *self, const int * p1) __asm__("FUN_09152944");

void send09152944(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09152944(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    proxySend(self, msg);
}

char *newMsg0915297c(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send0915297c(CHBProxy *self, const int * p1) __asm__("FUN_0915297c");

void send0915297c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915297c(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 44) = *p1;
    proxySend(self, msg);
}

char *newMsg091529b4(CHBProxy *self, int kind) __asm__("FUN_09152698");
void send091529b4(CHBProxy *self, const int * p1) __asm__("FUN_091529b4");

void send091529b4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091529b4(self, 8);
    char *body0 = msg + 56;
    *(int *)(body0 + 48) = *p1;
    proxySend(self, msg);
}

char *newMsg09157b04(CHBProxy *self, int kind) __asm__("FUN_091579e4");
void send09157b04(CHBProxy *self, const int * p1) __asm__("FUN_09157b04");

void send09157b04(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09157b04(self, 3);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg0915b388(CHBProxy *self, int kind) __asm__("FUN_0915b2d0");
void send0915b388(CHBProxy *self, const int * p1) __asm__("FUN_0915b388");

void send0915b388(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915b388(self, 0);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    proxySend(self, msg);
}

char *newMsg0915b45c(CHBProxy *self, int kind) __asm__("FUN_0915b2d0");
void send0915b45c(CHBProxy *self, const int * p1) __asm__("FUN_0915b45c");

void send0915b45c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915b45c(self, 13);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = *p1;
    proxySend(self, msg);
}

char *newMsg0915e470(CHBProxy *self, int kind) __asm__("FUN_0915e2d8");
void send0915e470(CHBProxy *self, const int * p1) __asm__("FUN_0915e470");

void send0915e470(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915e470(self, 8);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg0915e4e0(CHBProxy *self, int kind) __asm__("FUN_0915e2d8");
void send0915e4e0(CHBProxy *self, const int * p1) __asm__("FUN_0915e4e0");

void send0915e4e0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915e4e0(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

char *newMsg0915e518(CHBProxy *self, int kind) __asm__("FUN_0915e2d8");
void send0915e518(CHBProxy *self, const int * p1) __asm__("FUN_0915e518");

void send0915e518(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915e518(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

char *newMsg0915e590(CHBProxy *self, int kind) __asm__("FUN_0915e2d8");
void send0915e590(CHBProxy *self, const int * p1) __asm__("FUN_0915e590");

void send0915e590(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915e590(self, 11);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = *p1;
    proxySend(self, msg);
}

char *newMsg0915e5c8(CHBProxy *self, int kind) __asm__("FUN_0915e2d8");
void send0915e5c8(CHBProxy *self, const int * p1) __asm__("FUN_0915e5c8");

void send0915e5c8(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0915e5c8(self, 12);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = *p1;
    proxySend(self, msg);
}

char *newMsg0916a5f0(CHBProxy *self, int kind) __asm__("FUN_0916a524");
void send0916a5f0(CHBProxy *self, const int * p1) __asm__("FUN_0916a5f0");

void send0916a5f0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0916a5f0(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg0916a6f4(CHBProxy *self, int kind) __asm__("FUN_0916a524");
void send0916a6f4(CHBProxy *self, const int * p1) __asm__("FUN_0916a6f4");

void send0916a6f4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0916a6f4(self, 10);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = *p1;
    proxySend(self, msg);
}

char *newMsg0916a764(CHBProxy *self, int kind) __asm__("FUN_0916a524");
void send0916a764(CHBProxy *self, const int * p1) __asm__("FUN_0916a764");

void send0916a764(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0916a764(self, 5);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    proxySend(self, msg);
}

char *newMsg0916a79c(CHBProxy *self, int kind) __asm__("FUN_0916a524");
void send0916a79c(CHBProxy *self, const int * p1) __asm__("FUN_0916a79c");

void send0916a79c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0916a79c(self, 9);
    char *body0 = msg + 56;
    *(int *)(body0 + 44) = *p1;
    proxySend(self, msg);
}

char *newMsg0916a7d4(CHBProxy *self, int kind) __asm__("FUN_0916a524");
void send0916a7d4(CHBProxy *self, const int * p1) __asm__("FUN_0916a7d4");

void send0916a7d4(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0916a7d4(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 48) = *p1;
    proxySend(self, msg);
}

char *newMsg0916a80c(CHBProxy *self, int kind) __asm__("FUN_0916a524");
void send0916a80c(CHBProxy *self, short p1) __asm__("FUN_0916a80c");

void send0916a80c(CHBProxy *self, short p1)
{
    char *msg = newMsg0916a80c(self, 7);
    char *body0 = msg + 108;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0916a844(CHBProxy *self, int kind) __asm__("FUN_0916a524");
void send0916a844(CHBProxy *self, const int * p1) __asm__("FUN_0916a844");

void send0916a844(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0916a844(self, 8);
    char *body0 = msg + 56;
    *(int *)(body0 + 56) = *p1;
    proxySend(self, msg);
}

char *newMsg0916ee30(CHBProxy *self, int kind) __asm__("FUN_0916ec6c");
void send0916ee30(CHBProxy *self, const int * p1) __asm__("FUN_0916ee30");

void send0916ee30(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0916ee30(self, 10);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg0916eee0(CHBProxy *self, int kind) __asm__("FUN_0916ec6c");
void send0916eee0(CHBProxy *self, char p1) __asm__("FUN_0916eee0");

void send0916eee0(CHBProxy *self, char p1)
{
    char *msg = newMsg0916eee0(self, 12);
    char *body0 = msg + 92;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0916ef18(CHBProxy *self, int kind) __asm__("FUN_0916ec6c");
void send0916ef18(CHBProxy *self, short p1) __asm__("FUN_0916ef18");

void send0916ef18(CHBProxy *self, short p1)
{
    char *msg = newMsg0916ef18(self, 0);
    char *body0 = msg + 94;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0916ef50(CHBProxy *self, int kind) __asm__("FUN_0916ec6c");
void send0916ef50(CHBProxy *self, short p1) __asm__("FUN_0916ef50");

void send0916ef50(CHBProxy *self, short p1)
{
    char *msg = newMsg0916ef50(self, 1);
    char *body0 = msg + 96;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0916ef88(CHBProxy *self, int kind) __asm__("FUN_0916ec6c");
void send0916ef88(CHBProxy *self, short p1) __asm__("FUN_0916ef88");

void send0916ef88(CHBProxy *self, short p1)
{
    char *msg = newMsg0916ef88(self, 2);
    char *body0 = msg + 98;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg09172200(CHBProxy *self, int kind) __asm__("FUN_09172110");
void send09172200(CHBProxy *self, char p1) __asm__("FUN_09172200");

void send09172200(CHBProxy *self, char p1)
{
    char *msg = newMsg09172200(self, 2);
    char *body0 = msg + 80;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg09177a70(CHBProxy *self, int kind) __asm__("FUN_091779b8");
void send09177a70(CHBProxy *self, const int * p1) __asm__("FUN_09177a70");

void send09177a70(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09177a70(self, 8);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = *p1;
    proxySend(self, msg);
}

char *newMsg09177aa8(CHBProxy *self, int kind) __asm__("FUN_091779b8");
void send09177aa8(CHBProxy *self, const int * p1) __asm__("FUN_09177aa8");

void send09177aa8(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09177aa8(self, 14);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg09177ae0(CHBProxy *self, int kind) __asm__("FUN_091779b8");
void send09177ae0(CHBProxy *self, char p1) __asm__("FUN_09177ae0");

void send09177ae0(CHBProxy *self, char p1)
{
    char *msg = newMsg09177ae0(self, 5);
    char *body0 = msg + 76;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg09177b18(CHBProxy *self, int kind) __asm__("FUN_091779b8");
void send09177b18(CHBProxy *self, const int * p1) __asm__("FUN_09177b18");

void send09177b18(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09177b18(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    proxySend(self, msg);
}

char *newMsg09177bf0(CHBProxy *self, int kind) __asm__("FUN_091779b8");
void send09177bf0(CHBProxy *self, const int * p1) __asm__("FUN_09177bf0");

void send09177bf0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09177bf0(self, 3);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg09177d9c(CHBProxy *self, int kind) __asm__("FUN_091779b8");
void send09177d9c(CHBProxy *self, const int * p1) __asm__("FUN_09177d9c");

void send09177d9c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09177d9c(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 36) = *p1;
    proxySend(self, msg);
}

char *newMsg0917e5d8(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e5d8(CHBProxy *self, char p1) __asm__("FUN_0917e5d8");

void send0917e5d8(CHBProxy *self, char p1)
{
    char *msg = newMsg0917e5d8(self, 5);
    char *body0 = msg + 116;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0917e610(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e610(CHBProxy *self, char p1) __asm__("FUN_0917e610");

void send0917e610(CHBProxy *self, char p1)
{
    char *msg = newMsg0917e610(self, 6);
    char *body0 = msg + 116;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0917e648(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e648(CHBProxy *self, char p1) __asm__("FUN_0917e648");

void send0917e648(CHBProxy *self, char p1)
{
    char *msg = newMsg0917e648(self, 7);
    char *body0 = msg + 116;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0917e680(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e680(CHBProxy *self, char p1) __asm__("FUN_0917e680");

void send0917e680(CHBProxy *self, char p1)
{
    char *msg = newMsg0917e680(self, 8);
    char *body0 = msg + 116;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0917e6b8(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e6b8(CHBProxy *self, char p1) __asm__("FUN_0917e6b8");

void send0917e6b8(CHBProxy *self, char p1)
{
    char *msg = newMsg0917e6b8(self, 12);
    char *body0 = msg + 116;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0917e6f0(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e6f0(CHBProxy *self, char p1) __asm__("FUN_0917e6f0");

void send0917e6f0(CHBProxy *self, char p1)
{
    char *msg = newMsg0917e6f0(self, 9);
    char *body0 = msg + 116;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0917e728(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e728(CHBProxy *self, char p1) __asm__("FUN_0917e728");

void send0917e728(CHBProxy *self, char p1)
{
    char *msg = newMsg0917e728(self, 10);
    char *body0 = msg + 116;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0917e760(CHBProxy *self, int kind) __asm__("FUN_0917e3e4");
void send0917e760(CHBProxy *self, char p1) __asm__("FUN_0917e760");

void send0917e760(CHBProxy *self, char p1)
{
    char *msg = newMsg0917e760(self, 11);
    char *body0 = msg + 116;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg091856ec(CHBProxy *self, int kind) __asm__("FUN_09185548");
void send091856ec(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_091856ec");

void send091856ec(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg091856ec(self, 6);
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = *p1;
    *(int *)(body0 + 24) = *p2;
    proxySend(self, msg);
}

char *newMsg0918572c(CHBProxy *self, int kind) __asm__("FUN_09185548");
void send0918572c(CHBProxy *self, const int * p1) __asm__("FUN_0918572c");

void send0918572c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg0918572c(self, 13);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg091859d0(CHBProxy *self, int kind) __asm__("FUN_09185548");
void send091859d0(CHBProxy *self, const int * p1) __asm__("FUN_091859d0");

void send091859d0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091859d0(self, 7);
    char *body0 = msg + 120;
    *(int *)(body0 + 52) = *p1;
    proxySend(self, msg);
}

char *newMsg09185a08(CHBProxy *self, int kind) __asm__("FUN_09185548");
void send09185a08(CHBProxy *self, const int * p1) __asm__("FUN_09185a08");

void send09185a08(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09185a08(self, 23);
    char *body0 = msg + 120;
    *(int *)(body0 + 56) = *p1;
    proxySend(self, msg);
}

char *newMsg09185a40(CHBProxy *self, int kind) __asm__("FUN_09185548");
void send09185a40(CHBProxy *self, const int * p1) __asm__("FUN_09185a40");

void send09185a40(CHBProxy *self, const int * p1)
{
    char *msg = newMsg09185a40(self, 10);
    char *body0 = msg + 120;
    *(int *)(body0 + 60) = *p1;
    proxySend(self, msg);
}

char *newMsg09188d78(CHBProxy *self, int kind) __asm__("FUN_09188d28");
void send09188d78(CHBProxy *self, char p1, int p2) __asm__("FUN_09188d78");

void send09188d78(CHBProxy *self, char p1, int p2)
{
    char *msg = newMsg09188d78(self, 0);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    *(int *)(body0 + 4) = p2;
    proxySend(self, msg);
}

char *newMsg091913f0(CHBProxy *self, int kind) __asm__("FUN_0919103c");
void send091913f0(CHBProxy *self, const int * p1) __asm__("FUN_091913f0");

void send091913f0(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091913f0(self, 16);
    char *body0 = msg + 120;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg091937d0(CHBProxy *self, int kind) __asm__("FUN_09193780");
void send091937d0(CHBProxy *self, char p1) __asm__("FUN_091937d0");

void send091937d0(CHBProxy *self, char p1)
{
    char *msg = newMsg091937d0(self, 0);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg0919510c(CHBProxy *self, int kind) __asm__("FUN_091950bc");
void send0919510c(CHBProxy *self, char p1, const int * p2) __asm__("FUN_0919510c");

void send0919510c(CHBProxy *self, char p1, const int * p2)
{
    char *msg = newMsg0919510c(self, 0);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    *(int *)(body0 + 4) = *p2;
    proxySend(self, msg);
}

char *newMsg09195150(CHBProxy *self, int kind) __asm__("FUN_091950bc");
void send09195150(CHBProxy *self, short p1) __asm__("FUN_09195150");

void send09195150(CHBProxy *self, short p1)
{
    char *msg = newMsg09195150(self, 1);
    char *body0 = msg + 64;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg09195188(CHBProxy *self, int kind) __asm__("FUN_091950bc");
void send09195188(CHBProxy *self, char p1) __asm__("FUN_09195188");

void send09195188(CHBProxy *self, char p1)
{
    char *msg = newMsg09195188(self, 2);
    char *body0 = msg + 56;
    putB(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg091acf54(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091acf54(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091acf54");

void send091acf54(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091acf54(self, 15);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091acfcc(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091acfcc(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091acfcc");

void send091acfcc(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091acfcc(self, 0);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad010(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad010(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091ad010");

void send091ad010(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091ad010(self, 1);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad054(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad054(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091ad054");

void send091ad054(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091ad054(self, 2);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad0cc(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad0cc(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091ad0cc");

void send091ad0cc(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091ad0cc(self, 24);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad110(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad110(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091ad110");

void send091ad110(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091ad110(self, 28);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad154(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad154(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091ad154");

void send091ad154(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091ad154(self, 3);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad1cc(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad1cc(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091ad1cc");

void send091ad1cc(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091ad1cc(self, 27);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad210(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad210(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091ad210");

void send091ad210(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091ad210(self, 31);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad254(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad254(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091ad254");

void send091ad254(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091ad254(self, 4);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad2cc(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad2cc(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091ad2cc");

void send091ad2cc(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091ad2cc(self, 26);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad310(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad310(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091ad310");

void send091ad310(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091ad310(self, 30);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad354(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad354(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091ad354");

void send091ad354(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091ad354(self, 5);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad3cc(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad3cc(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091ad3cc");

void send091ad3cc(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091ad3cc(self, 25);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad410(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad410(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091ad410");

void send091ad410(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091ad410(self, 29);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 62;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad454(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad454(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091ad454");

void send091ad454(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091ad454(self, 19);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad4cc(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad4cc(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091ad4cc");

void send091ad4cc(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091ad4cc(self, 12);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad544(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad544(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091ad544");

void send091ad544(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091ad544(self, 13);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad5bc(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad5bc(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_091ad5bc");

void send091ad5bc(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg091ad5bc(self, 14);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p2;
    proxySend(self, msg);
}

char *newMsg091ad630(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad630(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091ad630");

void send091ad630(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091ad630(self, 11);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 68;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad6a8(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad6a8(CHBProxy *self, const int * p1, short p2) __asm__("FUN_091ad6a8");

void send091ad6a8(CHBProxy *self, const int * p1, short p2)
{
    char *msg = newMsg091ad6a8(self, 32);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putW(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091ad720(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad720(CHBProxy *self, const int * p1, const int * p2, short p3) __asm__("FUN_091ad720");

void send091ad720(CHBProxy *self, const int * p1, const int * p2, short p3)
{
    char *msg = newMsg091ad720(self, 16);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    *(int *)(body0 + 20) = *p2;
    char *body1 = msg + 60;
    putW(body1 + 0, p3);
    proxySend(self, msg);
}

char *newMsg091ad770(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad770(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_091ad770");

void send091ad770(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg091ad770(self, 18);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = *p2;
    proxySend(self, msg);
}

char *newMsg091ad88c(CHBProxy *self, int kind) __asm__("FUN_091acf04");
void send091ad88c(CHBProxy *self, const int * p1) __asm__("FUN_091ad88c");

void send091ad88c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091ad88c(self, 40);
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = *p1;
    proxySend(self, msg);
}

char *newMsg091b8ea8(CHBProxy *self, int kind) __asm__("FUN_091b8e58");
void send091b8ea8(CHBProxy *self, const int * p1, char p2) __asm__("FUN_091b8ea8");

void send091b8ea8(CHBProxy *self, const int * p1, char p2)
{
    char *msg = newMsg091b8ea8(self, 0);
    *(int *)(msg + 56) = *p1;
    char *body0 = msg + 60;
    putB(body0 + 0, p2);
    proxySend(self, msg);
}

char *newMsg091b8f28(CHBProxy *self, int kind) __asm__("FUN_091b8e58");
void send091b8f28(CHBProxy *self, const int * p1) __asm__("FUN_091b8f28");

void send091b8f28(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091b8f28(self, 2);
    char *body0 = msg + 56;
    *(int *)(body0 + 16) = *p1;
    proxySend(self, msg);
}

char *newMsg091bdc48(CHBProxy *self, int kind) __asm__("FUN_091bdbf8");
void send091bdc48(CHBProxy *self, short p1) __asm__("FUN_091bdc48");

void send091bdc48(CHBProxy *self, short p1)
{
    char *msg = newMsg091bdc48(self, 0);
    char *body0 = msg + 56;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg091bdc80(CHBProxy *self, int kind) __asm__("FUN_091bdbf8");
void send091bdc80(CHBProxy *self, short p1) __asm__("FUN_091bdc80");

void send091bdc80(CHBProxy *self, short p1)
{
    char *msg = newMsg091bdc80(self, 1);
    char *body0 = msg + 58;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}

char *newMsg091c1064(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c1064(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_091c1064");

void send091c1064(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg091c1064(self, 1);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    *(int *)(body0 + 12) = *p2;
    proxySend(self, msg);
}

char *newMsg091c114c(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c114c(CHBProxy *self, const int * p1) __asm__("FUN_091c114c");

void send091c114c(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091c114c(self, 4);
    char *body0 = msg + 56;
    *(int *)(body0 + 28) = *p1;
    proxySend(self, msg);
}

char *newMsg091c11f4(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c11f4(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_091c11f4");

void send091c11f4(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg091c11f4(self, 7);
    char *body0 = msg + 56;
    *(int *)(body0 + 40) = *p1;
    *(int *)(body0 + 44) = *p2;
    proxySend(self, msg);
}

char *newMsg091c1278(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c1278(CHBProxy *self, const int * p1) __asm__("FUN_091c1278");

void send091c1278(CHBProxy *self, const int * p1)
{
    char *msg = newMsg091c1278(self, 10);
    char *body0 = msg + 120;
    *(int *)(body0 + 4) = *p1;
    proxySend(self, msg);
}

char *newMsg091c1328(CHBProxy *self, int kind) __asm__("FUN_091c0fd4");
void send091c1328(CHBProxy *self, const int * p1, const int * p2) __asm__("FUN_091c1328");

void send091c1328(CHBProxy *self, const int * p1, const int * p2)
{
    char *msg = newMsg091c1328(self, 14);
    char *body0 = msg + 120;
    *(int *)(body0 + 12) = *p1;
    *(int *)(body0 + 16) = *p2;
    proxySend(self, msg);
}

char *newMsg091c6934(CHBProxy *self, int kind) __asm__("FUN_091c68e4");
void send091c6934(CHBProxy *self, short p1) __asm__("FUN_091c6934");

void send091c6934(CHBProxy *self, short p1)
{
    char *msg = newMsg091c6934(self, 1);
    char *body0 = msg + 56;
    putW(body0 + 0, p1);
    proxySend(self, msg);
}
