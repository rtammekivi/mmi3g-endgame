#include "cmdline.h"

#define NHISTORY 256

static const char prompt[] = "> ";

static struct {
    char buf[1024];
    char *history[NHISTORY];
    unsigned hidx;
    unsigned hcount;
    unsigned len;
    unsigned pos;
    unsigned locks;
    struct termios saved;
    char shown;
    char reading;
    char initialized;
    int prefix_end;
    int suffix_end;
    unsigned char npending;
    unsigned char pendpos;
    unsigned char pending[8];
    unsigned char vdisable;
} inputline;

static int ccend(int i)
{
    int n;

    for (n = 1; n != 4 && inputline.saved.c_cc[i] != inputline.vdisable; n++)
        i++;
    return i;
}

void line_begin(void)
{
    struct termios t;
    long vdisable;

    if (inputline.initialized || tcgetattr(0, &inputline.saved) == 0) {
        t = inputline.saved;
        t.c_lflag &= ~(ICANON | ECHO | ECHOE | ECHOK | ECHONL);
        t.c_oflag |= OPOST | ONLCR;
        tcsetattr(0, TCSADRAIN, &t);
        vdisable = fpathconf(0, _PC_VDISABLE);
        inputline.vdisable = vdisable = vdisable == -1 ? 0 : vdisable;
        inputline.prefix_end = ccend(VPREFIX);
        inputline.suffix_end = ccend(VSUFFIX);
        inputline.initialized = 1;
    }
}

void line_end(void)
{
    if (inputline.initialized)
        tcsetattr(0, TCSADRAIN, &inputline.saved);
}

static void repeat(char c, unsigned n)
{
    for (; n != 0; n--)
        putchar_unlocked(c);
}

static void goback(void)
{
    repeat('\b', inputline.len - inputline.pos);
}

static void hide(void)
{
    if (inputline.shown) {
        repeat('\b', inputline.pos + 2);
        repeat(' ', inputline.len + 2);
        repeat('\b', inputline.len + 2);
        inputline.shown = 0;
    }
}

static void show(void)
{
    if (!inputline.shown) {
        printf("%s%s", prompt, inputline.buf);
        goback();
        inputline.shown = 1;
    }
}

static void lockit(void)
{
    flockfile(stdout);
    if (++inputline.locks > 10) {
        puts("It seams we have a line_lock() leak!");
        exit(1);
    }
}

static void unlockit(void)
{
    inputline.locks--;
    funlockfile(stdout);
}

void line_lock(void)
{
    lockit();
    hide();
}

void line_unlock(void)
{
    if (inputline.reading)
        show();
    fflush(stdout);
    unlockit();
}

static int multiunlock(void)
{
    int n = inputline.locks;
    int i = n;

    inputline.locks = 0;
    do
        funlockfile(stdout);
    while (--i);
    return n;
}

static void multilock(int n)
{
    int i;

    if (n != 0) {
        i = n;
        do
            flockfile(stdout);
        while (--i);
        inputline.locks += n;
    }
}

static void insertchar(char c)
{
    char *p, t;

    if (inputline.len == sizeof inputline.buf - 1) {
        putchar('\a');
    } else {
        p = inputline.buf + inputline.pos;
        do {
            t = *p;
            putchar_unlocked(c);
            *p++ = c;
            c = t;
        } while (c != '\0');
        *p = '\0';
        inputline.len++;
        inputline.pos++;
        goback();
    }
}

static void deletechars(int n)
{
    char *p, *q, c;
    unsigned m;

    if (n < 0) {
        m = -n;
        if (m > inputline.pos)
            m = inputline.pos;
        inputline.pos -= n = m;
        repeat('\b', n);
    } else if (n > (int)(m = inputline.len - inputline.pos)) {
        n = m;
    }
    p = inputline.buf + inputline.pos;
    q = p + n;
    while ((c = *q++) != '\0') {
        putchar_unlocked(c);
        *p++ = c;
    }
    *p = '\0';
    repeat(' ', n);
    goback();
    inputline.len -= n;
}

static void movecursor(int n)
{
    if (n < 0) {
        n = -n;
        if (n > inputline.pos)
            n = inputline.pos;
        inputline.pos -= n;
        repeat('\b', n);
    } else {
        while (n != 0 && inputline.pos != inputline.len) {
            putchar_unlocked(inputline.buf[inputline.pos++]);
            n--;
        }
    }
}

static void setstring(const char *s)
{
    size_t n = strlen(s);

    memcpy(inputline.buf, s, n + 1);
    repeat('\b', inputline.pos);
    fputs(s, stdout);
    if (inputline.len > n) {
        unsigned k = inputline.len - n;

        repeat(' ', k);
        repeat('\b', k);
    }
    inputline.len = inputline.pos = n;
}

static int readkey(void)
{
    static const int keys[] = { VERASE, VKILL, VEOL, VEOF };
    int c, c2, j;
    unsigned i, k;

    c = getchar();
    if (c != EOF && c != inputline.vdisable) {
        if (c == inputline.saved.c_cc[VPREFIX]) {
            for (j = VPREFIX + 1; j != inputline.prefix_end; j++) {
                if ((c2 = getchar()) == EOF)
                    return c;
                inputline.pending[inputline.npending++] = c2;
                if (c2 != inputline.saved.c_cc[j])
                    return c;
            }
            if ((c2 = getchar()) != EOF && c2 != inputline.vdisable) {
                inputline.pending[inputline.npending++] = c2;
                for (i = VLEFT; i < NCCS; i++) {
                    if (c2 == inputline.saved.c_cc[i]) {
                        for (j = VSUFFIX; j != inputline.suffix_end; j++) {
                            if ((c2 = getchar()) == EOF)
                                return c;
                            inputline.pending[inputline.npending++] = c2;
                            if (c2 != inputline.saved.c_cc[j])
                                return c;
                        }
                        inputline.npending = 0;
                        return i | 0x8000;
                    }
                }
            }
        } else {
            for (k = 0; k < sizeof keys / sizeof keys[0]; k++) {
                if (c == inputline.saved.c_cc[keys[k]]) {
                    c = keys[k] | 0x8000;
                    return c;
                }
            }
        }
    }
    return c;
}

static int getkey(void)
{
    int c, n;

    if (inputline.npending != 0) {
        c = inputline.pending[inputline.pendpos];
        if (++inputline.pendpos == inputline.npending) {
            inputline.npending = 0;
            inputline.pendpos = 0;
        }
    } else {
        n = multiunlock();
        c = readkey();
        multilock(n);
    }
    return c;
}

static char *add_history_line(const char *line, size_t len)
{
    char *p;

    if ((p = realloc(inputline.history[inputline.hidx], len + 1)) != NULL) {
        inputline.history[inputline.hidx] = strcpy(p, line);
        if (inputline.hcount != NHISTORY)
            inputline.hcount++;
        inputline.hidx = (inputline.hidx - 1) % NHISTORY;
    }
    return p;
}

char *line_read(void (*complete)(struct completion *))
{
    unsigned hpos = 0;
    unsigned pos, n;
    char *ret;
    int key;

    lockit();
    if (inputline.reading) {
        unlockit();
        return NULL;
    }
    inputline.reading = 1;
    inputline.len = 0;
    inputline.pos = 0;
    inputline.buf[0] = '\0';
    for (;;) {
        show();
        fflush(stdout);
        key = getkey();
        show();
        if (key == (VEOF | 0x8000)) {
            if (inputline.len == 0)
                key = EOF;
            else
                key = inputline.saved.c_cc[VEOF];
        }
        switch (key) {
        case EOF:
        case '\n':
        case '\r':
        case VEOL | 0x8000:
            if (inputline.len == 0 && key == EOF) {
                puts("<EOF>\r");
                ret = NULL;
            } else {
                puts(inputline.buf + inputline.pos);
                putchar_unlocked('\r');
                ret = inputline.buf;
                add_history_line(inputline.buf, inputline.len);
            }
            inputline.shown = inputline.reading = 0;
            unlockit();
            return ret;
        case '\t':
            if (complete != NULL) {
                struct completion c = { inputline.buf, inputline.pos };

                complete(&c);
                pos = c.pos;
                if (pos > inputline.len || c.ndelete > inputline.len - pos)
                    break;
                if (c.ninsert > sizeof inputline.buf - 1 - pos)
                    c.ninsert = sizeof inputline.buf - 1 - pos;
                movecursor(pos - inputline.pos);
                while (c.ndelete != 0 && c.ninsert != 0) {
                    putchar_unlocked(inputline.buf[pos++] = *c.insert++);
                    c.ndelete--;
                    c.ninsert--;
                }
                if (c.ninsert == 0) {
                    inputline.pos = pos;
                    deletechars(c.ndelete);
                } else {
                    n = inputline.len - pos;
                    inputline.len += c.ninsert;
                    memmove(inputline.buf + pos + c.ninsert, inputline.buf + pos, n + 1);
                    do
                        putchar_unlocked(inputline.buf[pos++] = *c.insert++);
                    while (--c.ninsert);
                    fputs(inputline.buf + pos, stdout);
                    repeat('\b', n);
                    inputline.pos = pos;
                }
            }
            break;
        case '\b':
        case VERASE | 0x8000:
            deletechars(-1);
            break;
        case 4:
        case VDEL | 0x8000:
            deletechars(1);
            break;
        case 2:
        case VLEFT | 0x8000:
            movecursor(-1);
            break;
        case 6:
        case VRIGHT | 0x8000:
            movecursor(1);
            break;
        case 1:
        case VHOME | 0x8000:
            movecursor(-inputline.pos);
            break;
        case 5:
        case VEND | 0x8000:
            movecursor(inputline.len - inputline.pos);
            break;
        case 21:
        case VKILL | 0x8000:
            setstring("");
            break;
        case 14:
        case VDOWN | 0x8000:
            if (hpos > 1) {
                setstring(inputline.history[(inputline.hidx + --hpos) % NHISTORY]);
            }
            break;
        case 16:
        case VUP | 0x8000:
            if (hpos != inputline.hcount) {
                setstring(inputline.history[(inputline.hidx + ++hpos) % NHISTORY]);
            }
            break;
        default:
            if (key <= 0xff && isprint(key))
                insertchar(key);
            break;
        }
    }
}

int line_readhistory(const char *path)
{
    char buf[1024];
    FILE *fp;
    char *p;
    size_t len;
    int n = 0;

    if ((fp = fopen(path, "r")) == NULL) {
        if (errno != ENOENT)
            n = -1;
    } else {
        while (fgets(buf, sizeof buf, fp) != NULL) {
            if ((p = strchr(buf, '\n')) != NULL) {
                len = p - buf;
                *p = '\0';
            } else {
                len = strlen(buf);
            }
            add_history_line(buf, len);
            n++;
        }
    }
    return n;
}

int line_savehistory(const char *path)
{
    FILE *fp;
    unsigned i, idx;

    if ((fp = fopen(path, "w")) != NULL) {
        for (i = 0, idx = inputline.hidx + inputline.hcount; i < inputline.hcount; i++) {
            idx %= NHISTORY;
            fprintf(fp, "%s\n", inputline.history[idx]);
            idx += NHISTORY - 1;
        }
        fclose(fp);
    }
    return -1;
}
