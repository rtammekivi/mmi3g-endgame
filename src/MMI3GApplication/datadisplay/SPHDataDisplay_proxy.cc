/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

char *newRequest(CHBProxy *self, int kind) __asm__("FUN_09172110");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
int assignString(void *dst, const void *src) __asm__("FUN_080641d0");

void requestSetStateLine(CHBProxy *self, const void *text, const int *icon) __asm__("FUN_09172348");

void requestSetStateLine(CHBProxy *self, const void *text, const int *icon)
{
    char *msg = newRequest(self, 5);
    char *body0 = msg + 56;
    assignString(msg + 96, text);
    *(int *)(body0 + 44) = *icon;
    proxySend(self, msg);
}
