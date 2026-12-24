/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 strncmp=0x0804b0cc */
typedef struct {
    char m_name[3];
    unsigned char m_severity;
} STaskSeverity;

extern const STaskSeverity g_firstTask[] __asm__("d_09a1e168");
extern const STaskSeverity g_lastTask[] __asm__("d_09a1e1dc");

unsigned strlen(const char *text);
int strncmp(const char *first, const char *second, unsigned size);

int getTaskSeverity(const char *name) __asm__("FUN_09389220");

int getTaskSeverity(const char *name)
{
    const STaskSeverity *first;
    const STaskSeverity *last;
    if (!name || (first = g_firstTask, last = g_lastTask, strlen(name) > 3))
        return -1;
    for (;;) {
        const STaskSeverity *middle = first + (last - first) / 2;
        int order = strncmp(name, middle->m_name, 3);
        if (order == 0)
            return middle->m_severity;
        if (order < 0) {
            if (first == middle)
                return -1;
            last = middle - 1;
        } else {
            if (last == middle)
                return -1;
            first = middle + 1;
        }
    }
}
