/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znwj=0x080550a0 _ZN12List08053438C1Ev=0x08052f2c _ZN11Key0805f98cC1EPKc=0x080507d4 _ZN11Key0805f98cD1Ev=0x08050870 */
extern "C" {
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, unsigned int n);
unsigned int strlen(const char *s);
int MsgReceive(int chid, void *msg, int bytes, void *info);
int *__get_errno_ptr();
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

extern const char file0804ca98[] __asm__("s_08076804");
int compare0804ca98(void *self, const char *const *a, const char *const *b) __asm__("FUN_0804ca98");
int compare0804ca98(void *self, const char *const *a, const char *const *b)
{
    int r;
    if (*a && *b) {
        r = strcmp(*a, *b);
    } else {
        hbAssertFailed(199, file0804ca98);
        if ((unsigned int)*a > (unsigned int)*b)
            r = -1;
        else
            r = (unsigned int)*b > (unsigned int)*a;
    }
    return r;
}

extern const char file0805275c[] __asm__("s_08076e68");
struct Entry0805275c {
    int m_0;
};
struct Map0805275c {
    char m_0[12];
    char m_ready;
};
struct Pos0805275c {
    short m_bucket;
    Entry0805275c *m_entry;
};
int find0805275c(Map0805275c *map, int key, Entry0805275c **entry, Pos0805275c *pos) __asm__("FUN_08052648");
void lookup0805275c(Map0805275c *map, int key, int *value) __asm__("FUN_0805275c");
void lookup0805275c(Map0805275c *map, int key, int *value)
{
    *value = 0;
    if (map->m_ready != 1) {
        hbAssertFailed(114, file0805275c);
        return;
    }
    Pos0805275c pos;
    pos.m_entry = 0;
    pos.m_bucket = 0;
    if (find0805275c(map, key, &pos.m_entry, &pos))
        *value = pos.m_entry->m_0;
}

struct List08053438 {
    List08053438();
    void append(const int &v) __asm__("FUN_0804ba38");
    char m_0[16];
};
struct Owner08053438 {
    char m_0[12];
    List08053438 *m_list;
    void add(unsigned int v) __asm__("FUN_08053438");
};
void Owner08053438::add(unsigned int v)
{
    if (!m_list)
        m_list = new List08053438;
    m_list->append(v);
}

int receive08057508(const int *chid, void *msg, int bytes) __asm__("FUN_08057508");
int receive08057508(const int *chid, void *msg, int bytes)
{
    int r;
    for (;;) {
        r = MsgReceive(*chid, msg, bytes, 0);
        if (r == 0)
            continue;
        if (r != -1)
            break;
        if (*__get_errno_ptr() != 4)
            break;
    }
    return r;
}

int prefixCompare0805f918(void *self, const char *const *a, const char *b) __asm__("FUN_0805f918");
int prefixCompare0805f918(void *self, const char *const *a, const char *b)
{
    int la = strlen(*a);
    int lb = strlen(b);
    const char *s = *a;
    int r = strncmp(s, b, la < lb ? la : lb);
    if ((r == 0) & (lb > la))
        r = 1;
    return -r;
}

struct Table08059174 {
    int m_count;
};
extern Table08059174 table08059174 __asm__("d_080806f0");
int find08059174(Table08059174 *t, int *key) __asm__("FUN_08059110");
int *at08059174(Table08059174 *t, int index) __asm__("FUN_08058fa8");
int value08059174(int *key) __asm__("FUN_08059174");
int value08059174(int *key)
{
    int r = 0;
    if (*key != -1) {
        if (table08059174.m_count != 0) {
            int i = find08059174(&table08059174, key);
            if (i != -1)
                r = at08059174(&table08059174, i)[1];
            else
                *key = i;
        } else {
            *key = -1;
        }
    }
    return r;
}

struct Key0805f98c {
    Key0805f98c(const char *name);
    ~Key0805f98c();
    const char *m_name;
    int m_4;
    int m_8;
};
struct Compare0805f98c {
    int operator()(const char *const *a, const Key0805f98c &b) __asm__("FUN_0805f974");
};
struct Names0805f98c {
    const char *const **m_data;
    int m_count;
    int contains(int i, const char *name) __asm__("FUN_0805f98c");
};
int Names0805f98c::contains(int i, const char *name)
{
    if (i >= 0 && i < m_count) {
        Key0805f98c key(name);
        Compare0805f98c cmp;
        return cmp(m_data[i], key) == 0;
    }
    return 0;
}
