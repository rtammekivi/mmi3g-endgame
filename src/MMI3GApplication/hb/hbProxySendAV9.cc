/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

char *newMsg091489d4(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send091489d4(CHBProxy *self, const int *p1, const int *p2, const int *p3, const int *p4) __asm__("FUN_091489d4");

void send091489d4(CHBProxy *self, const int *p1, const int *p2, const int *p3, const int *p4)
{
    char *msg = newMsg091489d4(self, 32);
    char *body0 = msg + 120;
    *(int *)(body0 + 8) = *p1;
    *(int *)(body0 + 12) = *p2;
    *(int *)(body0 + 16) = *p3;
    *(int *)(body0 + 20) = *p4;
    proxySend(self, msg);
}

char *newMsg09148a28(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send09148a28(CHBProxy *self, const int *p1, const int *p2, const int *p3, const int *p4) __asm__("FUN_09148a28");

void send09148a28(CHBProxy *self, const int *p1, const int *p2, const int *p3, const int *p4)
{
    char *msg = newMsg09148a28(self, 33);
    char *body0 = msg + 120;
    *(int *)(body0 + 8) = *p1;
    *(int *)(body0 + 12) = *p2;
    *(int *)(body0 + 16) = *p3;
    *(int *)(body0 + 20) = *p4;
    proxySend(self, msg);
}

char *newMsg09148a7c(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send09148a7c(CHBProxy *self, const int *p1, const int *p2, const int *p3, const int *p4) __asm__("FUN_09148a7c");

void send09148a7c(CHBProxy *self, const int *p1, const int *p2, const int *p3, const int *p4)
{
    char *msg = newMsg09148a7c(self, 34);
    char *body0 = msg + 120;
    *(int *)(body0 + 8) = *p1;
    *(int *)(body0 + 12) = *p2;
    *(int *)(body0 + 16) = *p3;
    *(int *)(body0 + 20) = *p4;
    proxySend(self, msg);
}

char *newMsg09148ad0(CHBProxy *self, int kind) __asm__("FUN_091481d4");
void send09148ad0(CHBProxy *self, const int *p1, const int *p2, const int *p3, const int *p4) __asm__("FUN_09148ad0");

void send09148ad0(CHBProxy *self, const int *p1, const int *p2, const int *p3, const int *p4)
{
    char *msg = newMsg09148ad0(self, 38);
    char *body0 = msg + 120;
    *(int *)(body0 + 8) = *p1;
    *(int *)(body0 + 12) = *p2;
    *(int *)(body0 + 16) = *p3;
    *(int *)(body0 + 20) = *p4;
    proxySend(self, msg);
}
