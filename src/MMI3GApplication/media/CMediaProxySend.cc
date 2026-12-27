/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */
struct CHBProxy;
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
char *newMsg08f6455c(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
int assign080641d0(void *dst, const void *src) __asm__("FUN_080641d0");
void send08f6455c(CHBProxy *self, int a, int b, int c, int d, const int e, const void *const s, const int &f, int g) __asm__("FUN_08f6455c");

struct Body08f6455c {
    char m_pad0[12];
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
};

void send08f6455c(CHBProxy *self, int a, int b, int c, int d, const int e, const void *const s, const int &f, int g)
{
    char *msg = newMsg08f6455c(self, 18);
    char *sub = msg + 56;
    Body08f6455c *body = (Body08f6455c *)(msg + 120);
    body->m_20 = d;
    body->m_24 = e;
    body->m_14 = a;
    body->m_18 = b;
    body->m_1c = c;
    assign080641d0(sub + 104, s);
    body->m_2c = f;
    body->m_c = g;
    proxySend(self, msg);
}

char *newMsg08f646d0(CHBProxy *self, int kind) __asm__("FUN_08f6401c");
void send08f646d0(CHBProxy *self, const int &first, int a, int b, const int c, const int d) __asm__("FUN_08f646d0");

struct Values08f646d0 {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
};

struct Body08f646d0 {
    char m_pad0[76];
    int m_4c;
    char m_pad50[44];
    Values08f646d0 m_7c;
};

void send08f646d0(CHBProxy *self, const int &first, int a, int b, const int c, const int d)
{
    char *msg = newMsg08f646d0(self, 20);
    Body08f646d0 *body = (Body08f646d0 *)(msg + 56);
    body->m_7c.m_0 = first;
    body->m_7c.m_4 = a;
    body->m_7c.m_8 = b;
    body->m_7c.m_c = c;
    body->m_4c = d;
    proxySend(self, msg);
}
