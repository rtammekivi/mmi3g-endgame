/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxyTrack(CHBProxy *self, unsigned flags, int id, int a) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

char *newMsg080d1b34(CHBProxy *self, int kind) __asm__("FUN_080d19f0");
int req080d1b34(CHBProxy *self, int a, const int *p) __asm__("FUN_080d1b34");

int req080d1b34(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg080d1b34(self, 3);
    char *body = msg + 56;
    *(int *)(body + 16) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg080f2f28(CHBProxy *self, int kind) __asm__("FUN_080f2bc4");
int assign080f2f28(void *dst, const void *src) __asm__("FUN_080ed91c");
int req080f2f28(CHBProxy *self, int a, const void *p) __asm__("FUN_080f2f28");

int req080f2f28(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg080f2f28(self, 2);
    assign080f2f28(msg + 64, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08105e70(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign08105e70(void *dst, const void *src) __asm__("FUN_080641d0");
int req08105e70(CHBProxy *self, int a, const void *p) __asm__("FUN_08105e70");

int req08105e70(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg08105e70(self, 18);
    assign08105e70(msg + 76, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08105ed4(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign08105ed4(void *dst, const void *src) __asm__("FUN_080641d0");
int req08105ed4(CHBProxy *self, int a, const void *p) __asm__("FUN_08105ed4");

int req08105ed4(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000014, ++self->m_16, a);
    char *msg = newMsg08105ed4(self, 41);
    assign08105ed4(msg + 80, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08105fb0(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign08105fb0(void *dst, const void *src) __asm__("FUN_080641d0");
int req08105fb0(CHBProxy *self, int a, const void *p) __asm__("FUN_08105fb0");

int req08105fb0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000010, ++self->m_16, a);
    char *msg = newMsg08105fb0(self, 30);
    assign08105fb0(msg + 116, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08106134(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign08106134(void *dst, const void *src) __asm__("FUN_0834498c");
int req08106134(CHBProxy *self, int a, const void *p) __asm__("FUN_08106134");

int req08106134(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg08106134(self, 5);
    assign08106134(msg + 208, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0810619c(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign0810619c(void *dst, const void *src) __asm__("FUN_0834498c");
int req0810619c(CHBProxy *self, int a, const void *p) __asm__("FUN_0810619c");

int req0810619c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg0810619c(self, 12);
    assign0810619c(msg + 208, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08106310(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign08106310(void *dst, const void *src) __asm__("FUN_0834498c");
int req08106310(CHBProxy *self, int a, const void *p) __asm__("FUN_08106310");

int req08106310(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg08106310(self, 22);
    assign08106310(msg + 208, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08106378(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign08106378(void *dst, const void *src) __asm__("FUN_0834498c");
int req08106378(CHBProxy *self, int a, const void *p) __asm__("FUN_08106378");

int req08106378(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000a, ++self->m_16, a);
    char *msg = newMsg08106378(self, 23);
    assign08106378(msg + 208, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg081063e0(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign081063e0(void *dst, const void *src) __asm__("FUN_0833f170");
int req081063e0(CHBProxy *self, int a, const void *p) __asm__("FUN_081063e0");

int req081063e0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000c, ++self->m_16, a);
    char *msg = newMsg081063e0(self, 26);
    assign081063e0(msg + 264, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08106d00(CHBProxy *self, int kind) __asm__("FUN_08105c90");
int assign08106d00(void *dst, const void *src) __asm__("FUN_08339850");
int req08106d00(CHBProxy *self, int a, const void *p) __asm__("FUN_08106d00");

int req08106d00(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000015, ++self->m_16, a);
    char *msg = newMsg08106d00(self, 43);
    assign08106d00(msg + 2228, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08175b9c(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08175b9c(void *dst, const void *src) __asm__("FUN_0834498c");
int req08175b9c(CHBProxy *self, int a, const void *p) __asm__("FUN_08175b9c");

int req08175b9c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000a, ++self->m_16, a);
    char *msg = newMsg08175b9c(self, 64);
    assign08175b9c(msg + 584, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08175c04(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08175c04(void *dst, const void *src) __asm__("FUN_080641d0");
int req08175c04(CHBProxy *self, int a, const void *p) __asm__("FUN_08175c04");

int req08175c04(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg08175c04(self, 23);
    assign08175c04(msg + 616, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08175e30(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08175e30(void *dst, const void *src) __asm__("FUN_0807d6b4");
int req08175e30(CHBProxy *self, int a, const void *p) __asm__("FUN_08175e30");

int req08175e30(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08175e30(self, 21);
    assign08175e30(msg + 716, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08175e98(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08175e98(void *dst, const void *src) __asm__("FUN_080641d0");
int req08175e98(CHBProxy *self, int a, const void *p) __asm__("FUN_08175e98");

int req08175e98(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08175e98(self, 9);
    assign08175e98(msg + 740, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0817637c(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign0817637c(void *dst, const void *src) __asm__("FUN_080641d0");
int req0817637c(CHBProxy *self, int a, const void *p) __asm__("FUN_0817637c");

int req0817637c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg0817637c(self, 37);
    assign0817637c(msg + 740, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0817642c(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign0817642c(void *dst, const void *src) __asm__("FUN_0834498c");
int req0817642c(CHBProxy *self, int a, const void *p) __asm__("FUN_0817642c");

int req0817642c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg0817642c(self, 62);
    assign0817642c(msg + 584, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0817695c(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign0817695c(void *dst, const void *src) __asm__("FUN_0807d6b4");
int req0817695c(CHBProxy *self, int a, const void *p) __asm__("FUN_0817695c");

int req0817695c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg0817695c(self, 47);
    assign0817695c(msg + 908, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08176ea4(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08176ea4(void *dst, const void *src) __asm__("FUN_0833e998");
int req08176ea4(CHBProxy *self, int a, const void *p) __asm__("FUN_08176ea4");

int req08176ea4(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000009, ++self->m_16, a);
    char *msg = newMsg08176ea4(self, 56);
    assign08176ea4(msg + 1048, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08176ff0(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08176ff0(void *dst, const void *src) __asm__("FUN_0833f170");
int req08176ff0(CHBProxy *self, int a, const void *p) __asm__("FUN_08176ff0");

int req08176ff0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000b, ++self->m_16, a);
    char *msg = newMsg08176ff0(self, 74);
    assign08176ff0(msg + 296, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08177058(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08177058(void *dst, const void *src) __asm__("FUN_0833e998");
int req08177058(CHBProxy *self, int a, const void *p) __asm__("FUN_08177058");

int req08177058(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000b, ++self->m_16, a);
    char *msg = newMsg08177058(self, 75);
    assign08177058(msg + 620, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08177108(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08177108(void *dst, const void *src) __asm__("FUN_0833f170");
int req08177108(CHBProxy *self, int a, const void *p) __asm__("FUN_08177108");

int req08177108(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000b, ++self->m_16, a);
    char *msg = newMsg08177108(self, 76);
    assign08177108(msg + 296, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08177d38(CHBProxy *self, int kind) __asm__("FUN_081755c0");
int assign08177d38(void *dst, const void *src) __asm__("FUN_0816ffc8");
int req08177d38(CHBProxy *self, int a, const void *p) __asm__("FUN_08177d38");

int req08177d38(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg08177d38(self, 82);
    assign08177d38(msg + 432, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08390a5c(CHBProxy *self, int kind) __asm__("FUN_0839089c");
int req08390a5c(CHBProxy *self, int a, const int *p) __asm__("FUN_08390a5c");

int req08390a5c(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg08390a5c(self, 32);
    char *body = msg + 56;
    *(int *)(body + 8) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084625ec(CHBProxy *self, int kind) __asm__("FUN_08462024");
int assign084625ec(void *dst, const void *src) __asm__("FUN_080641d0");
int req084625ec(CHBProxy *self, int a, const void *p) __asm__("FUN_084625ec");

int req084625ec(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg084625ec(self, 23);
    assign084625ec(msg + 212, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0846fa3c(CHBProxy *self, int kind) __asm__("FUN_0846f988");
int req0846fa3c(CHBProxy *self, int a, const int *p) __asm__("FUN_0846fa3c");

int req0846fa3c(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg0846fa3c(self, 0);
    char *body = msg + 56;
    *(int *)(body + 8) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0846fc1c(CHBProxy *self, int kind) __asm__("FUN_0846f988");
int req0846fc1c(CHBProxy *self, int a, const int *p) __asm__("FUN_0846fc1c");

int req0846fc1c(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg0846fc1c(self, 9);
    char *body = msg + 56;
    *(int *)(body + 60) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08472928(CHBProxy *self, int kind) __asm__("FUN_084728d8");
int assign08472928(void *dst, const void *src) __asm__("FUN_08f7e658");
int req08472928(CHBProxy *self, int a, const void *p) __asm__("FUN_08472928");

int req08472928(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg08472928(self, 0);
    assign08472928(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0848a78c(CHBProxy *self, int kind) __asm__("FUN_0848a664");
int assign0848a78c(void *dst, const void *src) __asm__("FUN_08f6e78c");
int req0848a78c(CHBProxy *self, int a, const void *p) __asm__("FUN_0848a78c");

int req0848a78c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg0848a78c(self, 3);
    assign0848a78c(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0848c9f0(CHBProxy *self, int kind) __asm__("FUN_0848c99c");
int assign0848c9f0(void *dst, const void *src) __asm__("FUN_0807d6b4");
int req0848c9f0(CHBProxy *self, int a, const void *p) __asm__("FUN_0848c9f0");

int req0848c9f0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg0848c9f0(self, 0);
    assign0848c9f0(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0848ca54(CHBProxy *self, int kind) __asm__("FUN_0848c99c");
int assign0848ca54(void *dst, const void *src) __asm__("FUN_0807d6b4");
int req0848ca54(CHBProxy *self, int a, const void *p) __asm__("FUN_0848ca54");

int req0848ca54(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg0848ca54(self, 1);
    assign0848ca54(msg + 80, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0848cab8(CHBProxy *self, int kind) __asm__("FUN_0848c99c");
int assign0848cab8(void *dst, const void *src) __asm__("FUN_0807d6b4");
int req0848cab8(CHBProxy *self, int a, const void *p) __asm__("FUN_0848cab8");

int req0848cab8(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg0848cab8(self, 2);
    assign0848cab8(msg + 104, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084c88d4(CHBProxy *self, int kind) __asm__("FUN_084c8880");
int req084c88d4(CHBProxy *self, int a, const int *p) __asm__("FUN_084c88d4");

int req084c88d4(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000012, ++self->m_16, a);
    char *msg = newMsg084c88d4(self, 18);
    char *body = msg + 56;
    *(int *)(body + 8) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084c89e8(CHBProxy *self, int kind) __asm__("FUN_084c8880");
int req084c89e8(CHBProxy *self, int a, const int *p) __asm__("FUN_084c89e8");

int req084c89e8(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x8000001b, ++self->m_16, a);
    char *msg = newMsg084c89e8(self, 27);
    char *body = msg + 56;
    *(int *)(body + 32) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084c8aa4(CHBProxy *self, int kind) __asm__("FUN_084c8880");
int req084c8aa4(CHBProxy *self, int a, const int *p) __asm__("FUN_084c8aa4");

int req084c8aa4(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000021, ++self->m_16, a);
    char *msg = newMsg084c8aa4(self, 33);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084c8b7c(CHBProxy *self, int kind) __asm__("FUN_084c8880");
int req084c8b7c(CHBProxy *self, int a, const int *p) __asm__("FUN_084c8b7c");

int req084c8b7c(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000032, ++self->m_16, a);
    char *msg = newMsg084c8b7c(self, 50);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084c8c1c(CHBProxy *self, int kind) __asm__("FUN_084c8880");
int req084c8c1c(CHBProxy *self, int a, const int *p) __asm__("FUN_084c8c1c");

int req084c8c1c(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x8000002e, ++self->m_16, a);
    char *msg = newMsg084c8c1c(self, 46);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084cf198(CHBProxy *self, int kind) __asm__("FUN_084cebc0");
int assign084cf198(void *dst, const void *src) __asm__("FUN_084cd800");
int req084cf198(CHBProxy *self, int a, const void *p) __asm__("FUN_084cf198");

int req084cf198(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg084cf198(self, 4);
    assign084cf198(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084cf1fc(CHBProxy *self, int kind) __asm__("FUN_084cebc0");
int assign084cf1fc(void *dst, const void *src) __asm__("FUN_084cd800");
int req084cf1fc(CHBProxy *self, int a, const void *p) __asm__("FUN_084cf1fc");

int req084cf1fc(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg084cf1fc(self, 3);
    assign084cf1fc(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0852bdc0(CHBProxy *self, int kind) __asm__("FUN_0852bd70");
int assign0852bdc0(void *dst, const void *src) __asm__("FUN_080641d0");
int req0852bdc0(CHBProxy *self, int a, const void *p) __asm__("FUN_0852bdc0");

int req0852bdc0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg0852bdc0(self, 3);
    assign0852bdc0(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0852be6c(CHBProxy *self, int kind) __asm__("FUN_0852bd70");
int req0852be6c(CHBProxy *self, int a, const int *p) __asm__("FUN_0852be6c");

int req0852be6c(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg0852be6c(self, 8);
    char *body = msg + 56;
    *(int *)(body + 20) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0853811c(CHBProxy *self, int kind) __asm__("FUN_0853806c");
int req0853811c(CHBProxy *self, int a, const int *p) __asm__("FUN_0853811c");

int req0853811c(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg0853811c(self, 2);
    char *body = msg + 56;
    *(int *)(body + 12) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08538174(CHBProxy *self, int kind) __asm__("FUN_0853806c");
int assign08538174(void *dst, const void *src) __asm__("FUN_085393c0");
int req08538174(CHBProxy *self, int a, const void *p) __asm__("FUN_08538174");

int req08538174(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg08538174(self, 3);
    assign08538174(msg + 72, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg085f5644(CHBProxy *self, int kind) __asm__("FUN_085f54d0");
int req085f5644(CHBProxy *self, int a, const int *p) __asm__("FUN_085f5644");

int req085f5644(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg085f5644(self, 5);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg086c32ac(CHBProxy *self, int kind) __asm__("FUN_086c2d6c");
int req086c32ac(CHBProxy *self, int a, const int *p) __asm__("FUN_086c32ac");

int req086c32ac(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x8000000a, ++self->m_16, a);
    char *msg = newMsg086c32ac(self, 18);
    char *body = msg + 56;
    *(int *)(body + 32) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg086c3304(CHBProxy *self, int kind) __asm__("FUN_086c2d6c");
int req086c3304(CHBProxy *self, int a, const int *p) __asm__("FUN_086c3304");

int req086c3304(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x8000000b, ++self->m_16, a);
    char *msg = newMsg086c3304(self, 19);
    char *body = msg + 56;
    *(int *)(body + 32) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg087114f4(CHBProxy *self, int kind) __asm__("FUN_08711134");
int assign087114f4(void *dst, const void *src) __asm__("FUN_08709244");
int req087114f4(CHBProxy *self, int a, const void *p) __asm__("FUN_087114f4");

int req087114f4(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg087114f4(self, 22);
    assign087114f4(msg + 340, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0871155c(CHBProxy *self, int kind) __asm__("FUN_08711134");
int assign0871155c(void *dst, const void *src) __asm__("FUN_080641d0");
int req0871155c(CHBProxy *self, int a, const void *p) __asm__("FUN_0871155c");

int req0871155c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg0871155c(self, 9);
    assign0871155c(msg + 460, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0871317c(CHBProxy *self, int kind) __asm__("FUN_08711134");
int assign0871317c(void *dst, const void *src) __asm__("FUN_085655c4");
int req0871317c(CHBProxy *self, int a, const void *p) __asm__("FUN_0871317c");

int req0871317c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg0871317c(self, 37);
    assign0871317c(msg + 732, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08713274(CHBProxy *self, int kind) __asm__("FUN_08711134");
int assign08713274(void *dst, const void *src) __asm__("FUN_085655c4");
int req08713274(CHBProxy *self, int a, const void *p) __asm__("FUN_08713274");

int req08713274(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08713274(self, 7);
    assign08713274(msg + 356, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08723cdc(CHBProxy *self, int kind) __asm__("FUN_08723c44");
int assign08723cdc(void *dst, const void *src) __asm__("FUN_080641d0");
int req08723cdc(CHBProxy *self, int a, const void *p) __asm__("FUN_08723cdc");

int req08723cdc(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08723cdc(self, 0);
    assign08723cdc(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0872bca0(CHBProxy *self, int kind) __asm__("FUN_0872bb9c");
int assign0872bca0(void *dst, const void *src) __asm__("FUN_080641d0");
int req0872bca0(CHBProxy *self, int a, const void *p) __asm__("FUN_0872bca0");

int req0872bca0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000009, ++self->m_16, a);
    char *msg = newMsg0872bca0(self, 6);
    assign0872bca0(msg + 64, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0872bd48(CHBProxy *self, int kind) __asm__("FUN_0872bb9c");
int req0872bd48(CHBProxy *self, int a, const int *p) __asm__("FUN_0872bd48");

int req0872bd48(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg0872bd48(self, 2);
    char *body = msg + 56;
    *(int *)(body + 16) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0872c314(CHBProxy *self, int kind) __asm__("FUN_0872bb9c");
int req0872c314(CHBProxy *self, int a, const int *p) __asm__("FUN_0872c314");

int req0872c314(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000012, ++self->m_16, a);
    char *msg = newMsg0872c314(self, 31);
    char *body = msg + 56;
    *(int *)(body + 16) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08737d6c(CHBProxy *self, int kind) __asm__("FUN_08737c34");
int assign08737d6c(void *dst, const void *src) __asm__("FUN_080641d0");
int req08737d6c(CHBProxy *self, int a, const void *p) __asm__("FUN_08737d6c");

int req08737d6c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg08737d6c(self, 1);
    assign08737d6c(msg + 80, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08737dd0(CHBProxy *self, int kind) __asm__("FUN_08737c34");
int assign08737dd0(void *dst, const void *src) __asm__("FUN_080641d0");
int req08737dd0(CHBProxy *self, int a, const void *p) __asm__("FUN_08737dd0");

int req08737dd0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg08737dd0(self, 4);
    assign08737dd0(msg + 84, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg089bdd40(CHBProxy *self, int kind) __asm__("FUN_089bdcf0");
int assign089bdd40(void *dst, const void *src) __asm__("FUN_080641d0");
int req089bdd40(CHBProxy *self, int a, const void *p) __asm__("FUN_089bdd40");

int req089bdd40(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg089bdd40(self, 0);
    assign089bdd40(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg089ee540(CHBProxy *self, int kind) __asm__("FUN_089ee4f0");
int assign089ee540(void *dst, const void *src) __asm__("FUN_080641d0");
int req089ee540(CHBProxy *self, int a, const void *p) __asm__("FUN_089ee540");

int req089ee540(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg089ee540(self, 0);
    assign089ee540(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08d2bda0(CHBProxy *self, int kind) __asm__("FUN_08d2aea4");
int assign08d2bda0(void *dst, const void *src) __asm__("FUN_08d30b2a");
int req08d2bda0(CHBProxy *self, int a, const void *p) __asm__("FUN_08d2bda0");

int req08d2bda0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000a, ++self->m_16, a);
    char *msg = newMsg08d2bda0(self, 61);
    assign08d2bda0(msg + 68, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08d5f4d8(CHBProxy *self, int kind) __asm__("FUN_08d5f12c");
int assign08d5f4d8(void *dst, const void *src) __asm__("FUN_080d6bd4");
int req08d5f4d8(CHBProxy *self, int a, const void *p) __asm__("FUN_08d5f4d8");

int req08d5f4d8(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08d5f4d8(self, 3);
    assign08d5f4d8(msg + 108, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08d5f53c(CHBProxy *self, int kind) __asm__("FUN_08d5f12c");
int assign08d5f53c(void *dst, const void *src) __asm__("FUN_080ed91c");
int req08d5f53c(CHBProxy *self, int a, const void *p) __asm__("FUN_08d5f53c");

int req08d5f53c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg08d5f53c(self, 2);
    assign08d5f53c(msg + 72, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08da4a74(CHBProxy *self, int kind) __asm__("FUN_08da4970");
int assign08da4a74(void *dst, const void *src) __asm__("FUN_0810d90c");
int req08da4a74(CHBProxy *self, int a, const void *p) __asm__("FUN_08da4a74");

int req08da4a74(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg08da4a74(self, 0);
    assign08da4a74(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08dcca18(CHBProxy *self, int kind) __asm__("FUN_08dcc5f8");
int assign08dcca18(void *dst, const void *src) __asm__("FUN_080d6bd4");
int req08dcca18(CHBProxy *self, int a, const void *p) __asm__("FUN_08dcca18");

int req08dcca18(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg08dcca18(self, 18);
    assign08dcca18(msg + 244, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08dcd05c(CHBProxy *self, int kind) __asm__("FUN_08dcc5f8");
int assign08dcd05c(void *dst, const void *src) __asm__("FUN_0817dc8c");
int req08dcd05c(CHBProxy *self, int a, const void *p) __asm__("FUN_08dcd05c");

int req08dcd05c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg08dcd05c(self, 19);
    assign08dcd05c(msg + 260, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08de7d2c(CHBProxy *self, int kind) __asm__("FUN_08de7c5c");
int assign08de7d2c(void *dst, const void *src) __asm__("FUN_080641d0");
int req08de7d2c(CHBProxy *self, int a, const void *p) __asm__("FUN_08de7d2c");

int req08de7d2c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08de7d2c(self, 1);
    assign08de7d2c(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08deed04(CHBProxy *self, int kind) __asm__("FUN_08deecb4");
int assign08deed04(void *dst, const void *src) __asm__("FUN_08063558");
int req08deed04(CHBProxy *self, int a, const void *p) __asm__("FUN_08deed04");

int req08deed04(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg08deed04(self, 0);
    assign08deed04(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f5a424(CHBProxy *self, int kind) __asm__("FUN_08f5a3d4");
int req08f5a424(CHBProxy *self, int a, const int *p) __asm__("FUN_08f5a424");

int req08f5a424(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg08f5a424(self, 3);
    char *body = msg + 56;
    *(int *)(body + 12) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f5f4b8(CHBProxy *self, int kind) __asm__("FUN_08f5f284");
int assign08f5f4b8(void *dst, const void *src) __asm__("FUN_08316610");
int req08f5f4b8(CHBProxy *self, int a, const void *p) __asm__("FUN_08f5f4b8");

int req08f5f4b8(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg08f5f4b8(self, 7);
    assign08f5f4b8(msg + 96, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f5f760(CHBProxy *self, int kind) __asm__("FUN_08f5f284");
int req08f5f760(CHBProxy *self, int a, const int *p) __asm__("FUN_08f5f760");

int req08f5f760(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg08f5f760(self, 11);
    char *body = msg + 56;
    *(int *)(body + 44) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f5f7b8(CHBProxy *self, int kind) __asm__("FUN_08f5f284");
int assign08f5f7b8(void *dst, const void *src) __asm__("FUN_08315a20");
int req08f5f7b8(CHBProxy *self, int a, const void *p) __asm__("FUN_08f5f7b8");

int req08f5f7b8(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg08f5f7b8(self, 12);
    assign08f5f7b8(msg + 92, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f5f81c(CHBProxy *self, int kind) __asm__("FUN_08f5f284");
int assign08f5f81c(void *dst, const void *src) __asm__("FUN_08315a20");
int req08f5f81c(CHBProxy *self, int a, const void *p) __asm__("FUN_08f5f81c");

int req08f5f81c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08f5f81c(self, 13);
    assign08f5f81c(msg + 92, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f5f8c8(CHBProxy *self, int kind) __asm__("FUN_08f5f284");
int assign08f5f8c8(void *dst, const void *src) __asm__("FUN_08315a20");
int req08f5f8c8(CHBProxy *self, int a, const void *p) __asm__("FUN_08f5f8c8");

int req08f5f8c8(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg08f5f8c8(self, 15);
    assign08f5f8c8(msg + 92, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f5f92c(CHBProxy *self, int kind) __asm__("FUN_08f5f284");
int assign08f5f92c(void *dst, const void *src) __asm__("FUN_08315a20");
int req08f5f92c(CHBProxy *self, int a, const void *p) __asm__("FUN_08f5f92c");

int req08f5f92c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08f5f92c(self, 16);
    assign08f5f92c(msg + 92, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f64948(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
int assign08f64948(void *dst, const void *src) __asm__("FUN_080641d0");
int req08f64948(CHBProxy *self, int a, const void *p) __asm__("FUN_08f64948");

int req08f64948(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg08f64948(self, 26);
    assign08f64948(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fae3c0(CHBProxy *self, int kind) __asm__("FUN_08fae2cc");
int req08fae3c0(CHBProxy *self, int a, const int *p) __asm__("FUN_08fae3c0");

int req08fae3c0(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08fae3c0(self, 3);
    char *body = msg + 56;
    *(int *)(body + 12) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fb2ba8(CHBProxy *self, int kind) __asm__("FUN_08fb29ac");
int assign08fb2ba8(void *dst, const void *src) __asm__("FUN_08f6e78c");
int req08fb2ba8(CHBProxy *self, int a, const void *p) __asm__("FUN_08fb2ba8");

int req08fb2ba8(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000009, ++self->m_16, a);
    char *msg = newMsg08fb2ba8(self, 17);
    assign08fb2ba8(msg + 88, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fb32a0(CHBProxy *self, int kind) __asm__("FUN_08fb29ac");
int assign08fb32a0(void *dst, const void *src) __asm__("FUN_08f6e78c");
int req08fb32a0(CHBProxy *self, int a, const void *p) __asm__("FUN_08fb32a0");

int req08fb32a0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000f, ++self->m_16, a);
    char *msg = newMsg08fb32a0(self, 22);
    assign08fb32a0(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fd2a20(CHBProxy *self, int kind) __asm__("FUN_08fd2768");
int assign08fd2a20(void *dst, const void *src) __asm__("FUN_080641d0");
int req08fd2a20(CHBProxy *self, int a, const void *p) __asm__("FUN_08fd2a20");

int req08fd2a20(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000007, ++self->m_16, a);
    char *msg = newMsg08fd2a20(self, 7);
    assign08fd2a20(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fde50c(CHBProxy *self, int kind) __asm__("FUN_08fde104");
int assign08fde50c(void *dst, const void *src) __asm__("FUN_0832d5f8");
int req08fde50c(CHBProxy *self, int a, const void *p) __asm__("FUN_08fde50c");

int req08fde50c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg08fde50c(self, 2);
    assign08fde50c(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fe036c(CHBProxy *self, int kind) __asm__("FUN_08fdfd98");
int assign08fe036c(void *dst, const void *src) __asm__("FUN_084d11dc");
int req08fe036c(CHBProxy *self, int a, const void *p) __asm__("FUN_08fe036c");

int req08fe036c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg08fe036c(self, 6);
    assign08fe036c(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fe03d0(CHBProxy *self, int kind) __asm__("FUN_08fdfd98");
int assign08fe03d0(void *dst, const void *src) __asm__("FUN_084d11dc");
int req08fe03d0(CHBProxy *self, int a, const void *p) __asm__("FUN_08fe03d0");

int req08fe03d0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg08fe03d0(self, 0);
    assign08fe03d0(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fe0434(CHBProxy *self, int kind) __asm__("FUN_08fdfd98");
int assign08fe0434(void *dst, const void *src) __asm__("FUN_084d11dc");
int req08fe0434(CHBProxy *self, int a, const void *p) __asm__("FUN_08fe0434");

int req08fe0434(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg08fe0434(self, 5);
    assign08fe0434(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fe3400(CHBProxy *self, int kind) __asm__("FUN_08fe2f74");
int assign08fe3400(void *dst, const void *src) __asm__("FUN_08086194");
int req08fe3400(CHBProxy *self, int a, const void *p) __asm__("FUN_08fe3400");

int req08fe3400(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg08fe3400(self, 1);
    assign08fe3400(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09081d08(CHBProxy *self, int kind) __asm__("FUN_09081cb8");
int assign09081d08(void *dst, const void *src) __asm__("FUN_080641d0");
int req09081d08(CHBProxy *self, int a, const void *p) __asm__("FUN_09081d08");

int req09081d08(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg09081d08(self, 3);
    assign09081d08(msg + 56, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09126024(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign09126024(void *dst, const void *src) __asm__("FUN_080641d0");
int req09126024(CHBProxy *self, int a, const void *p) __asm__("FUN_09126024");

int req09126024(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000012, ++self->m_16, a);
    char *msg = newMsg09126024(self, 23);
    assign09126024(msg + 484, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0912608c(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign0912608c(void *dst, const void *src) __asm__("FUN_080641d0");
int req0912608c(CHBProxy *self, int a, const void *p) __asm__("FUN_0912608c");

int req0912608c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000013, ++self->m_16, a);
    char *msg = newMsg0912608c(self, 24);
    assign0912608c(msg + 488, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09126534(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign09126534(void *dst, const void *src) __asm__("FUN_080d6bd4");
int req09126534(CHBProxy *self, int a, const void *p) __asm__("FUN_09126534");

int req09126534(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000009, ++self->m_16, a);
    char *msg = newMsg09126534(self, 11);
    assign09126534(msg + 424, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0912659c(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign0912659c(void *dst, const void *src) __asm__("FUN_0887d848");
int req0912659c(CHBProxy *self, int a, const void *p) __asm__("FUN_0912659c");

int req0912659c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000015, ++self->m_16, a);
    char *msg = newMsg0912659c(self, 27);
    assign0912659c(msg + 444, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09126604(CHBProxy *self, int kind) __asm__("FUN_091258a8");
int assign09126604(void *dst, const void *src) __asm__("FUN_0887d848");
int req09126604(CHBProxy *self, int a, const void *p) __asm__("FUN_09126604");

int req09126604(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x8000000b, ++self->m_16, a);
    char *msg = newMsg09126604(self, 13);
    assign09126604(msg + 444, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09135f70(CHBProxy *self, int kind) __asm__("FUN_09135e74");
int assign09135f70(void *dst, const void *src) __asm__("FUN_080641d0");
int req09135f70(CHBProxy *self, int a, const void *p) __asm__("FUN_09135f70");

int req09135f70(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg09135f70(self, 8);
    assign09135f70(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0913604c(CHBProxy *self, int kind) __asm__("FUN_09135e74");
int assign0913604c(void *dst, const void *src) __asm__("FUN_080641d0");
int req0913604c(CHBProxy *self, int a, const void *p) __asm__("FUN_0913604c");

int req0913604c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg0913604c(self, 2);
    assign0913604c(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091361e8(CHBProxy *self, int kind) __asm__("FUN_09135e74");
int assign091361e8(void *dst, const void *src) __asm__("FUN_080641d0");
int req091361e8(CHBProxy *self, int a, const void *p) __asm__("FUN_091361e8");

int req091361e8(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000003, ++self->m_16, a);
    char *msg = newMsg091361e8(self, 1);
    assign091361e8(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09136290(CHBProxy *self, int kind) __asm__("FUN_09135e74");
int req09136290(CHBProxy *self, int a, const int *p) __asm__("FUN_09136290");

int req09136290(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg09136290(self, 10);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09139ab0(CHBProxy *self, int kind) __asm__("FUN_09139858");
int req09139ab0(CHBProxy *self, int a, const int *p) __asm__("FUN_09139ab0");

int req09139ab0(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg09139ab0(self, 7);
    char *body = msg + 56;
    *(int *)(body + 16) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09177b50(CHBProxy *self, int kind) __asm__("FUN_091779b8");
int req09177b50(CHBProxy *self, int a, const int *p) __asm__("FUN_09177b50");

int req09177b50(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg09177b50(self, 10);
    char *body = msg + 56;
    *(int *)(body + 24) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09177c28(CHBProxy *self, int kind) __asm__("FUN_091779b8");
int req09177c28(CHBProxy *self, int a, const int *p) __asm__("FUN_09177c28");

int req09177c28(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg09177c28(self, 12);
    char *body = msg + 56;
    *(int *)(body + 28) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg09177dd4(CHBProxy *self, int kind) __asm__("FUN_091779b8");
int req09177dd4(CHBProxy *self, int a, const int *p) __asm__("FUN_09177dd4");

int req09177dd4(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg09177dd4(self, 16);
    char *body = msg + 56;
    *(int *)(body + 36) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0917b5fc(CHBProxy *self, int kind) __asm__("FUN_0917b488");
int req0917b5fc(CHBProxy *self, int a, const int *p) __asm__("FUN_0917b5fc");

int req0917b5fc(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg0917b5fc(self, 5);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0917b830(CHBProxy *self, int kind) __asm__("FUN_0917b488");
int req0917b830(CHBProxy *self, int a, const int *p) __asm__("FUN_0917b830");

int req0917b830(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg0917b830(self, 14);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0917b8cc(CHBProxy *self, int kind) __asm__("FUN_0917b488");
int req0917b8cc(CHBProxy *self, int a, const int *p) __asm__("FUN_0917b8cc");

int req0917b8cc(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg0917b8cc(self, 15);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0917b968(CHBProxy *self, int kind) __asm__("FUN_0917b488");
int req0917b968(CHBProxy *self, int a, const int *p) __asm__("FUN_0917b968");

int req0917b968(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000007, ++self->m_16, a);
    char *msg = newMsg0917b968(self, 16);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0917ba04(CHBProxy *self, int kind) __asm__("FUN_0917b488");
int req0917ba04(CHBProxy *self, int a, const int *p) __asm__("FUN_0917ba04");

int req0917ba04(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg0917ba04(self, 17);
    char *body = msg + 56;
    *(int *)(body + 40) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091a03b0(CHBProxy *self, int kind) __asm__("FUN_091a0278");
int assign091a03b0(void *dst, const void *src) __asm__("FUN_080641d0");
int req091a03b0(CHBProxy *self, int a, const void *p) __asm__("FUN_091a03b0");

int req091a03b0(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg091a03b0(self, 1);
    assign091a03b0(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091a045c(CHBProxy *self, int kind) __asm__("FUN_091a0278");
int assign091a045c(void *dst, const void *src) __asm__("FUN_080641d0");
int req091a045c(CHBProxy *self, int a, const void *p) __asm__("FUN_091a045c");

int req091a045c(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000006, ++self->m_16, a);
    char *msg = newMsg091a045c(self, 4);
    assign091a045c(msg + 64, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091a0818(CHBProxy *self, int kind) __asm__("FUN_091a0278");
int assign091a0818(void *dst, const void *src) __asm__("FUN_080d6bd4");
int req091a0818(CHBProxy *self, int a, const void *p) __asm__("FUN_091a0818");

int req091a0818(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg091a0818(self, 6);
    assign091a0818(msg + 68, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091b0348(CHBProxy *self, int kind) __asm__("FUN_091b02b4");
int assign091b0348(void *dst, const void *src) __asm__("FUN_080641d0");
int req091b0348(CHBProxy *self, int a, const void *p) __asm__("FUN_091b0348");

int req091b0348(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg091b0348(self, 1);
    assign091b0348(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091c4980(CHBProxy *self, int kind) __asm__("FUN_091c480c");
int assign091c4980(void *dst, const void *src) __asm__("FUN_080641d0");
int req091c4980(CHBProxy *self, int a, const void *p) __asm__("FUN_091c4980");

int req091c4980(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000000, ++self->m_16, a);
    char *msg = newMsg091c4980(self, 2);
    assign091c4980(msg + 80, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091c4a7c(CHBProxy *self, int kind) __asm__("FUN_091c480c");
int req091c4a7c(CHBProxy *self, int a, const int *p) __asm__("FUN_091c4a7c");

int req091c4a7c(CHBProxy *self, int a, const int *p)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg091c4a7c(self, 9);
    char *body = msg + 120;
    *(int *)(body + 4) = *p;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0922dbe8(CHBProxy *self, int kind) __asm__("FUN_0922d6ec");
int assign0922dbe8(void *dst, const void *src) __asm__("FUN_080b1208");
int req0922dbe8(CHBProxy *self, int a, const void *p) __asm__("FUN_0922dbe8");

int req0922dbe8(CHBProxy *self, int a, const void *p)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg0922dbe8(self, 1);
    assign0922dbe8(msg + 60, p);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0846fa94(CHBProxy *self, int kind) __asm__("FUN_0846f988");
int assign0846fa94_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req0846fa94(CHBProxy *self, int a, const int * p1, const void * p2) __asm__("FUN_0846fa94");

int req0846fa94(CHBProxy *self, int a, const int * p1, const void * p2)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg0846fa94(self, 17);
    char *body0 = msg + 56;
    *(int *)(body0 + 12) = *p1;
    assign0846fa94_80641d0(msg + 72, p2);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084c892c(CHBProxy *self, int kind) __asm__("FUN_084c8880");
int assign084c892c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req084c892c(CHBProxy *self, int a, const int * p1, const void * p2) __asm__("FUN_084c892c");

int req084c892c(CHBProxy *self, int a, const int * p1, const void * p2)
{
    proxyTrack(self, 0x80000035, ++self->m_16, a);
    char *msg = newMsg084c892c(self, 53);
    char *body0 = msg + 56;
    *(int *)(body0 + 8) = *p1;
    assign084c892c_80641d0(msg + 80, p2);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084d7e48(CHBProxy *self, int kind) __asm__("FUN_084d79dc");
int assign084d7e48_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req084d7e48(CHBProxy *self, int a, const int * p1, const void * p2) __asm__("FUN_084d7e48");

int req084d7e48(CHBProxy *self, int a, const int * p1, const void * p2)
{
    proxyTrack(self, 0x80000011, ++self->m_16, a);
    char *msg = newMsg084d7e48(self, 14);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    assign084d7e48_80641d0(msg + 108, p2);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084d8958(CHBProxy *self, int kind) __asm__("FUN_084d79dc");
int assign084d8958_84d8804(void *dst, const void *src) __asm__("FUN_084d8804");
int req084d8958(CHBProxy *self, int a, const int * p1, const void * p2) __asm__("FUN_084d8958");

int req084d8958(CHBProxy *self, int a, const int * p1, const void * p2)
{
    proxyTrack(self, 0x8000000b, ++self->m_16, a);
    char *msg = newMsg084d8958(self, 11);
    char *body0 = msg + 56;
    *(int *)(body0 + 24) = *p1;
    assign084d8958_84d8804(msg + 84, p2);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08dcfbe4(CHBProxy *self, int kind) __asm__("FUN_08dcfb90");
int assign08dcfbe4_834498c(void *dst, const void *src) __asm__("FUN_0834498c");
int req08dcfbe4(CHBProxy *self, int a, const void * p1, int p2) __asm__("FUN_08dcfbe4");

int req08dcfbe4(CHBProxy *self, int a, const void * p1, int p2)
{
    proxyTrack(self, 0x80000007, ++self->m_16, a);
    char *msg = newMsg08dcfbe4(self, 14);
    assign08dcfbe4_834498c(msg + 56, p1);
    char *body0 = msg + 56;
    *(int *)(body0 + 32) = p2;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08f5f5f8(CHBProxy *self, int kind) __asm__("FUN_08f5f284");
int assign08f5f5f8_8316610(void *dst, const void *src) __asm__("FUN_08316610");
int assign08f5f5f8_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req08f5f5f8(CHBProxy *self, int a, const void * p1, const void * p2) __asm__("FUN_08f5f5f8");

int req08f5f5f8(CHBProxy *self, int a, const void * p1, const void * p2)
{
    proxyTrack(self, 0x80000002, ++self->m_16, a);
    char *msg = newMsg08f5f5f8(self, 4);
    assign08f5f5f8_8316610(msg + 96, p1);
    assign08f5f5f8_80641d0(msg + 112, p2);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg08fd29ac(CHBProxy *self, int kind) __asm__("FUN_08fd2768");
int assign08fd29ac_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req08fd29ac(CHBProxy *self, int a, const void * p1, const int * p2) __asm__("FUN_08fd29ac");

int req08fd29ac(CHBProxy *self, int a, const void * p1, const int * p2)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg08fd29ac(self, 3);
    assign08fd29ac_80641d0(msg + 56, p1);
    char *body0 = msg + 56;
    *(int *)(body0 + 20) = *p2;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg090853c4(CHBProxy *self, int kind) __asm__("FUN_09085048");
int assign090853c4_80d6bd4(void *dst, const void *src) __asm__("FUN_080d6bd4");
int assign090853c4_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req090853c4(CHBProxy *self, int a, const void * p1, const void * p2) __asm__("FUN_090853c4");

int req090853c4(CHBProxy *self, int a, const void * p1, const void * p2)
{
    proxyTrack(self, 0x80000005, ++self->m_16, a);
    char *msg = newMsg090853c4(self, 5);
    assign090853c4_80d6bd4(msg + 80, p1);
    assign090853c4_80641d0(msg + 96, p2);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg0908543c(CHBProxy *self, int kind) __asm__("FUN_09085048");
int assign0908543c_80d6bd4(void *dst, const void *src) __asm__("FUN_080d6bd4");
int assign0908543c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req0908543c(CHBProxy *self, int a, const void * p1, const void * p2) __asm__("FUN_0908543c");

int req0908543c(CHBProxy *self, int a, const void * p1, const void * p2)
{
    proxyTrack(self, 0x80000004, ++self->m_16, a);
    char *msg = newMsg0908543c(self, 4);
    assign0908543c_80d6bd4(msg + 80, p1);
    assign0908543c_80641d0(msg + 96, p2);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg091c869c(CHBProxy *self, int kind) __asm__("FUN_091c8324");
int assign091c869c_832d5f8(void *dst, const void *src) __asm__("FUN_0832d5f8");
int assign091c869c_80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
int req091c869c(CHBProxy *self, int a, const void * p1, const void * p2) __asm__("FUN_091c869c");

int req091c869c(CHBProxy *self, int a, const void * p1, const void * p2)
{
    proxyTrack(self, 0x80000001, ++self->m_16, a);
    char *msg = newMsg091c869c(self, 0);
    assign091c869c_832d5f8(msg + 56, p1);
    assign091c869c_80641d0(msg + 72, p2);
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}

char *newMsg084ceca0(CHBProxy *self, int kind) __asm__("FUN_084cebc0");
int req084ceca0(CHBProxy *self, int a, int b, const int *c, const int *d) __asm__("FUN_084ceca0");

int req084ceca0(CHBProxy *self, int a, int b, const int *c, const int *d)
{
    proxyTrack(self, 0x80000008, ++self->m_16, a);
    char *msg = newMsg084ceca0(self, 7);
    char *body = msg + 56;
    *(int *)(body + 20) = b;
    *(int *)(body + 24) = *c;
    *(int *)(body + 28) = *d;
    *(int *)(msg + 52) = self->m_16;
    proxySend(self, msg);
    return self->m_16;
}
