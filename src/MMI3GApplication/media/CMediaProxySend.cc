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
