/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpPattern {
    const char *str;
    int result;
};

struct DialUpGPRSContext {
    int cid;
    char *type;
    char *apn;
    char *addr;
    int dataComp;
    int headComp;
};

struct DialUpProcList;

int DialUp_ProcListContains(struct DialUpProcList *l, const char *name) __asm__("FUN_0816169c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_realloc(void *p, unsigned int n) __asm__("FUN_080488f8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int open(const char *path, int mode, ...) __asm__("FUN_08048f50");
int write(int fd, const void *buf, unsigned int n) __asm__("FUN_08047858");
int close(int fd) __asm__("FUN_08049228");
int DialUp_Expect(int fd, int timeout, struct DialUpPattern *pat, unsigned int patSize, char **buf, unsigned int *len) __asm__("FUN_081618c4");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memmove(void *d, const void *s, unsigned int n) __asm__("FUN_08049340");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");

extern const char fmt_dev[] __asm__("s_08351d6c");
extern const char cmd_cgdcont[] __asm__("s_08351d74");
extern const char str_cgdcont[] __asm__("s_08351d84");
extern struct DialUpPattern dialUp_contextPatterns[2] __asm__("d_08351d90");

static __inline__ void DialUp_MoveContexts(struct DialUpGPRSContext *contexts, const unsigned int *pCount, int distance)
{
    register int t __asm__ ("r1") = distance;
    register int offset __asm__ ("r2");
    unsigned int count;
    unsigned int i;

    __asm__ ("" : "=r" (offset) : "0" (t));
    count = *pCount;
    for (i = 0; i < count; i++) {
        __asm__ ("" : : : "r3");
        __asm__ ("" : : : "r3");
        __asm__ ("" : : : "r3");
        __asm__ ("" : : : "r3");
        contexts[i].apn -= offset;
        contexts[i].addr -= offset;
        contexts[i].type -= offset;
    }
}

int DialUp_GetGPRSContext(const char *device, struct DialUpGPRSContext **pContexts, unsigned int *pCount, struct DialUpProcList *procList) __asm__("FUN_08161f20");

int DialUp_GetGPRSContext(const char *device, struct DialUpGPRSContext **pContexts, unsigned int *pCount, struct DialUpProcList *procList)
{
    char *buf;
    unsigned int len;
    char *path;
    int fd;
    int ret;
    char *p;
    unsigned int total;

    *pContexts = 0;
    *pCount = 0;
    if (DialUp_ProcListContains(procList, device) == 1)
        return 4;
    if ((path = internStarRec_PAL_malloc(StarRec_PAL_strlen(device) + 9)) == 0)
        return 5;
    if (StarRec_PAL_sprintf(path, fmt_dev, device) < 0) {
        internStarRec_PAL_free(path);
        return 5;
    }
    if ((fd = open(path, 2)) == -1) {
        internStarRec_PAL_free(path);
        return 5;
    }
    internStarRec_PAL_free(path);
    if (write(fd, cmd_cgdcont, StarRec_PAL_strlen(cmd_cgdcont)) == -1) {
        close(fd);
        return 5;
    }
    if ((ret = DialUp_Expect(fd, 15, dialUp_contextPatterns, sizeof(dialUp_contextPatterns), &buf, &len)) != 0) {
        close(fd);
        return ret;
    }
    if (close(fd) == -1) {
        internStarRec_PAL_free(buf);
        return 5;
    }
    total = 0;
    p = buf;
    while ((p = StarRec_PAL_strstr(p, str_cgdcont)) != 0) {
        unsigned int pass;
        char *start;
        char *strs;

        pass = 1;
        start = p + StarRec_PAL_strlen(str_cgdcont);
        for (; pass <= 2; pass++) {
            unsigned int field = 0;
            int size = 0;
            int stop = 0;
            char *tok;
            int *num;
            char **str;

            p = start;
            tok = p;
            for (; stop != 1 && p < buf + len; p++) {
                if (*p == ',' || *p == '\n') {
                    int n = p - tok;

                    stop = *p == '\n';
                    if (pass == 2) {
                        switch (field) {
                        case 1:
                            str = &(*pContexts)[*pCount].type;
                            break;
                        case 2:
                            str = &(*pContexts)[*pCount].apn;
                            break;
                        case 3:
                            str = &(*pContexts)[*pCount].addr;
                            break;
                        case 0:
                            num = &(*pContexts)[*pCount].cid;
                            break;
                        case 4:
                            num = &(*pContexts)[*pCount].dataComp;
                            break;
                        case 5:
                            num = &(*pContexts)[*pCount].headComp;
                            break;
                        }
                    }
                    switch (field) {
                    case 1:
                    case 2:
                    case 3:
                        n -= 2;
                        if (n >= 0) {
                            size += n + 1;
                            field++;
                            if (pass == 2) {
                                if (n > 0)
                                    StarRec_PAL_memcpy(strs, tok + 1, n);
                                strs[n] = 0;
                                *str = strs;
                                strs += n + 1;
                            }
                        } else
                            stop = 1;
                        break;
                    case 0:
                    case 4:
                    case 5:
                        if (n > 0) {
                            field++;
                            if (pass == 2) {
                                *p = 0;
                                *num = StarRec_PAL_atoi32(tok);
                            }
                        } else
                            stop = 1;
                        break;
                    default:
                        field++;
                        break;
                    }
                    tok = p + 1;
                }
            }
            if (field > 5) {
                if (pass == 1) {
                    struct DialUpGPRSContext *contexts;
                    char *to;

                    total += size;
                    contexts = internStarRec_PAL_realloc(*pContexts, *pCount * sizeof(struct DialUpGPRSContext) + total + sizeof(struct DialUpGPRSContext));
                    if (contexts != 0) {
                        to = (char *)&contexts[*pCount] + sizeof(struct DialUpGPRSContext);
                        strs = (char *)&(*pContexts)[*pCount];
                        if ((*pCount != 0) & (total != 0)) {
                            StarRec_PAL_memmove(to, strs, total - size);
                            DialUp_MoveContexts(contexts, pCount, strs - to);
                        }
                        strs = to + (total - size);
                        *pContexts = contexts;
                    } else {
                        if (*pContexts != 0)
                            internStarRec_PAL_free(*pContexts);
                        internStarRec_PAL_free(buf);
                        return 5;
                    }
                } else
                    (*pCount)++;
            } else
                pass = 2;
        }
    }
    internStarRec_PAL_free(buf);
    return 0;
}
