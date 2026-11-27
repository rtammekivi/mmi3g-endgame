/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c malloc=0x08045300 realloc=0x080457d4 strchr=0x08045d50 exit=0x08045c78 strcmp=0x08045a50 optarg=0x083805a8 */
struct reader {
    char pad[0x30];
    int rcvid;
    char pad1[0x3c - 0x34];
    unsigned nbytes;
};

struct obj_queue {
    char mutex[8];
    struct reader *waiting;
    char pad[0x1c - 0xc];
    int users;
    int pending;
};

struct node;

struct opt_key {
    const char *name;
    const char *attr;
};

extern char *optarg;
extern const char msg_no_memory[] __asm__("s_082a1100");
extern const char msg_bad_option[] __asm__("s_082a110c");
extern const char str_one[] __asm__("s_082a1120");
extern const char msg_cant_change[] __asm__("s_082a1124");
extern const char msg_no_setting[] __asm__("s_082a1144");

#define got_signal (*(int *)0x08380800)

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
void *malloc(unsigned n);
void *realloc(void *p, unsigned n);
char *strchr(const char *s, int c);
void exit(int status);
int strcmp(const char *a, const char *b);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
void reader_reply(int rcvid, unsigned nbytes, struct reader *rd, struct obj_queue *q) __asm__("FUN_0807ada0");
void blk_queue_trim(struct obj_queue *q) __asm__("FUN_0807ad40");
struct node *node_find(struct node *n, const char *name, const char *attr, const char *value) __asm__("FUN_08078300");
int node_set_attr(struct node *n, const char *name, const char *value) __asm__("FUN_08077f60");
char *node_get_attr(struct node *n, const char *name) __asm__("FUN_080781c0");

void obj_lock(struct obj_queue *q) __asm__("FUN_0807ba00");
void obj_unlock(struct obj_queue *q) __asm__("FUN_0807ba40");
void out_of_memory(void) __asm__("FUN_0807bac0");
void *xmalloc(unsigned n) __asm__("FUN_0807bb00");
void *xrealloc(void *p, unsigned n) __asm__("FUN_0807bb40");
void on_signal(int signo) __asm__("FUN_0807bb80");
void parse_setting(char c, struct node *root, const struct opt_key *key) __asm__("FUN_0807bba0");

void obj_lock(struct obj_queue *q)
{
    pthread_mutex_lock(q);
    q->users++;
    pthread_mutex_unlock(q);
}

void obj_unlock(struct obj_queue *q)
{
    struct reader *rd;
    int rcvid;

    pthread_mutex_lock(q);
    if (--q->users == 0 && q->pending) {
        q->pending = 0;
        while ((rd = q->waiting) != 0) {
            rcvid = rd->rcvid;
            rd->rcvid = 0;
            reader_reply(rcvid, rd->nbytes, rd, q);
        }
        blk_queue_trim(q);
    }
    pthread_mutex_unlock(q);
}

void out_of_memory(void)
{
    io_log(0, 1, msg_no_memory);
}

void *xmalloc(unsigned n)
{
    void *p = malloc(n);

    if (p == 0)
        out_of_memory();
    return p;
}

void *xrealloc(void *p, unsigned n)
{
    p = realloc(p, n);
    if (p == 0)
        out_of_memory();
    return p;
}

void on_signal(int signo)
{
    got_signal = signo;
}

void parse_setting(char c, struct node *root, const struct opt_key *key)
{
    char *arg = optarg;
    int bad = 0;
    const char *attr = key->attr;
    char *comma;
    char *name;
    char *eq;
    char *value;
    struct node *n;

    if (attr == 0) {
        comma = 0;
        name = arg;
    } else {
        comma = strchr(arg, ',');
        if (comma == 0) {
            io_log(0, 1, msg_bad_option, c, arg);
            exit(1);
        }
        *comma = 0;
        name = comma + 1;
    }
    eq = strchr(name, '=');
    if (eq) {
        *eq = 0;
        value = eq + 1;
    } else
        value = (char *)str_one;
    if (attr && strcmp(attr, name) == 0) {
        io_log(0, 1, msg_cant_change, attr);
        exit(1);
    }
    n = node_find(root, key->name, attr, arg);
    if (n == 0 || node_get_attr(n, name) == 0)
        bad = 1;
    else if (node_set_attr(n, name, value) < 0)
        exit(1);
    if (eq)
        *eq = '=';
    if (comma)
        *comma = ',';
    if (bad) {
        io_log(0, 1, msg_no_setting, c, arg);
        exit(1);
    }
}
