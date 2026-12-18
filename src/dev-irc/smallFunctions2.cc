/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern "C" {
void *memset(void *p, int c, unsigned n);
int iofunc_stat_default(void *ctp, void *ocb);
}
extern int ircTraceLevel __asm__("d_08074d44");
void ircTrace(const char *fmt, ...) __asm__("FUN_08067750");
extern const char s_0806ea88_[] __asm__("s_0806ea88");
extern const char s_0806e6b8_[] __asm__("s_0806e6b8");

int privateMessage() __asm__("FUN_08043d14");
int privateMessage()
{
    if (ircTraceLevel > 3)
        ircTrace(s_0806ea88_);
    return 0;
}

int clearBuffer(int, void *buf, int size) __asm__("FUN_0804316c");
int clearBuffer(int, void *buf, int size)
{
    int a = buf != 0;
    int b = size == 0;
    if ((a | b) && buf != 0)
        memset(buf, 0, size);
    return -1;
}

int statHandler(void *ctp, void *ocb) __asm__("FUN_080435b4");
int statHandler(void *ctp, void *ocb)
{
    int r = iofunc_stat_default(ctp, ocb);
    if (ircTraceLevel > 9)
        ircTrace(s_0806e6b8_, r);
    return r;
}

extern int clientCount __asm__("d_08074d3c");
extern void **clients __asm__("d_08074d34");
void *clientAt(int i) __asm__("FUN_08048f48");
void *clientAt(int i)
{
    if (i >= 0 && i < clientCount)
        return clients[i];
    return 0;
}

int intListIndexOf(void *list, const int *value) __asm__("FUN_08061ca8");
bool intListContains(char *p, int v) __asm__("FUN_08061cd8");
bool intListContains(char *p, int v)
{
    int i = -1;
    if (v) {
        int t = v;
        i = intListIndexOf(p + 4, &t);
    }
    return i != -1;
}

int key080670c8(void *k) __asm__("FUN_080670c8");
int hashFind(void *table, int key) __asm__("FUN_0806bb04");
bool hashContains(void *table, void *k) __asm__("FUN_080670d8");
bool hashContains(void *table, void *k)
{
    return hashFind(table, key080670c8(k)) != 0;
}

struct I08061ca8 { int count; int cap; int *data; };
int indexOf(I08061ca8 *l, const int *v) __asm__("FUN_08061ca8");
int indexOf(I08061ca8 *l, const int *v)
{
    int i = -1;
    if (l->count > 0) {
        i = l->count;
        do {
            if (--i == -1)
                return -1;
        } while (*v != l->data[i]);
    }
    return i;
}
