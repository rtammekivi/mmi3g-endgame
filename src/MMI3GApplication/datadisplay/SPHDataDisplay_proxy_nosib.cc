/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

struct CHBProxy {
    char m_0[16];
    int m_16;
};

char *newRequest(CHBProxy *self, int kind) __asm__("FUN_09172110");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");
int assignString(void *dst, const void *src) __asm__("FUN_080641d0");

void requestSetTextInList(CHBProxy *self, const void *text, const int *line, int attr) __asm__("FUN_091723e0");
void requestSetCursor(CHBProxy *self, const int *list, int line, int col, int style) __asm__("FUN_09172440");

void requestSetTextInList(CHBProxy *self, const void *text, const int *line, int attr)
{
    char *msg = newRequest(self, 3);
    char *body0 = msg + 56;
    assignString(msg + 96, text);
    *(int *)(body0 + 48) = *line;
    *(int *)(body0 + 52) = attr;
    proxySend(self, msg);
}

void requestSetCursor(CHBProxy *self, const int *list, int line, int col, int style)
{
    char *msg = newRequest(self, 11);
    char *body0 = msg + 56;
    *(int *)(body0 + 48) = *list;
    *(int *)(body0 + 56) = line;
    *(int *)(body0 + 60) = col;
    *(int *)(body0 + 64) = style;
    proxySend(self, msg);
}
