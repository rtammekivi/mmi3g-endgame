/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-strict-aliasing -fno-rerun-cse-after-loop */

int printf(const char *fmt, ...);
int sscanf(const char *s, const char *fmt, ...);
void *malloc(unsigned int size);
void *memcpy(void *d, const void *s, unsigned int n);
void *memset(void *p, int c, unsigned int n);
char *strcat(char *d, const char *s);
unsigned int strlen(const char *s);
int strcmp(const char *a, const char *b);
int getopt(int argc, char **argv, const char *opts);
int sigemptyset(void *set);
int sigaddset(void *set, int signo);
int SignalProcmask(int pid, int tid, int how, const void *set, void *old);
void (*signal(int signo, void (*handler)(int)))(int);
int setvbuf(void *f, char *buf, int mode, unsigned int size);
void *dispatch_create(void);
void iofunc_func_init(unsigned int nconnect, void *connect, unsigned int nio, void *io);
void iofunc_attr_init(void *attr, int mode, void *dattr, void *info);
int resmgr_attach(void *dpp, void *attr, const char *path, int type, int flags, const void *connect, const void *io,
                  void *handle);
void *dispatch_context_alloc(void *dpp);
void *dispatch_block(void *ctp);
int dispatch_handler(void *ctp);

typedef struct Attr {
    void *mount;
    char m4[60];
    struct {
        char m0[24];
        int device;
        int id;
    } prj;
} Attr;

typedef struct IoFuncs {
    int nfuncs;
    void *read;
    void *write;
    void *close_ocb;
    void *stat;
    void *notify;
    void *devctl;
    void *unblock;
} IoFuncs;

typedef struct Options {
    unsigned char verbose;
    int port;
    int wait;
    int bufsize;
    char mode;
    char foreground;
    int interval;
} Options;

extern Options options __asm__("d_0805004c");
extern char progname[] __asm__("d_08051a60");
extern unsigned int deviceCount __asm__("d_08051b3c");
extern char **devices __asm__("d_08051b38");
extern Attr **attrs __asm__("d_08051a5c");
extern int resmgrId __asm__("d_08051a7c");
extern void *dispatch __asm__("d_08051b14");
extern void *context __asm__("d_08051aec");
extern int stopped __asm__("d_08050048");
extern char resmgrAttr[32] __asm__("d_08051b18");
extern char connectFuncs[] __asm__("d_08051af0");
extern IoFuncs ioFuncs __asm__("d_08051a80");
extern char mountFuncs[] __asm__("d_08050018");
extern int optind;
extern char *optarg;
extern char _Stdout[];

int addDevice(const char *name) __asm__("FUN_08042fa4");
void showVersion(void) __asm__("FUN_08044140");
void onSignal(int signo) __asm__("FUN_08043ccc");
void setProgname(char **argv) __asm__("FUN_0804366c");
void countVerbose(int argc, char **argv) __asm__("FUN_08043698");
void startServer(Options *o) __asm__("FUN_08044018");
void runServer(void) __asm__("FUN_08044210");
void stopServer(void) __asm__("FUN_08044268");
void ioRead(void) __asm__("FUN_08042e04");
void ioWrite(void) __asm__("FUN_080433fc");
void ioUnblock(void) __asm__("FUN_08042ed4");
void ioDevctl(void) __asm__("FUN_08042f20");
int parseOptions(int argc, char **argv) __asm__("FUN_080436f8");

void countVerbose(int argc, char **argv)
{
    int c;
    options.verbose = 0;
    while (optind < argc) {
        while ((c = getopt(argc, argv, "D:vp:w:b:m:Vfc:")) != -1) {
            if (c == 'v')
                options.verbose++;
        }
    }
    optind = 1;
}

int parseOptions(int argc, char **argv)
{
    char path[60];
    int c;
    int n;
    memcpy(path, "/dev/mv2trace/", 15);
    while (optind < argc) {
        while ((c = getopt(argc, argv, "D:vp:w:b:m:Vfc:")) != -1) {
            switch (c) {
            case 'V':
                showVersion();
                return 1;
            case 'D':
                strcat(path, optarg);
                if (strlen(path) > 59)
                    return 1;
                if (addDevice(path) == 1)
                    return 1;
                memcpy(path, "/dev/mv2trace/", 15);
                break;
            case 'p': {
                int port = 0;
                n = sscanf(optarg, "%d", &port);
                if ((port > 0) & (n == 1))
                    options.port = port;
                else if (options.verbose)
                    printf("%s: Invalid port number '%s', using default\n", progname, optarg);
                break;
            }
            case 'w': {
                int wait = 0;
                n = sscanf(optarg, "%d", &wait);
                if ((wait >= 0) & (n == 1))
                    options.wait = wait;
                else if (options.verbose)
                    printf("%s: Invalid wait delay '%s', using default\n", progname, optarg);
                break;
            }
            case 'b': {
                int bufsize = 0;
                n = sscanf(optarg, "%d", &bufsize);
                if ((bufsize >= 0) & (n == 1))
                    options.bufsize = bufsize;
                else if (options.verbose)
                    printf("%s: Invalid buffer size '%s', using default\n", progname, optarg);
                break;
            }
            case 'c': {
                int interval = 0;
                n = sscanf(optarg, "%d", &interval);
                if ((interval >= 0) & (n == 1))
                    options.interval = interval;
                else if (options.verbose)
                    printf("%s: Invalid process info transmission interval '%s', option is disabled\n", progname,
                           optarg);
                break;
            }
            case 'm':
                if (strcmp("multicored", optarg) == 0)
                    options.mode = 'm';
                else if (strcmp("socket", optarg) == 0)
                    options.mode = 's';
                else if (options.verbose)
                    printf("%s: Invalid -m option '%s', using default\n", progname, optarg);
                break;
            case 'f':
                options.foreground = 0;
                break;
            }
        }
    }
    return 0;
}

int main(int argc, char **argv) __asm__("FUN_08043970");

int main(int argc, char **argv)
{
    int set[2];
    options.verbose = 1;
    deviceCount = 1;
    sigemptyset(set);
    sigaddset(set, 15);
    SignalProcmask(0, 0, 1, set, 0);
    signal(15, onSignal);
    setProgname(argv);
    setvbuf(_Stdout, 0, 1, 0);
    countVerbose(argc, argv);
    if (options.verbose > 2)
        showVersion();
    devices = malloc(deviceCount * 4);
    if (devices == 0) {
        if (options.verbose)
            printf("%s: Error malloc() Init Device [] %s\n", progname, "/dev/mv2trace/register");
        return 1;
    }
    if ((devices[deviceCount - 1] = malloc(23)) == 0) {
        if (options.verbose)
            printf("%s: Error malloc() Init Device [][] %s\n", progname, "/dev/mv2trace/register");
        return 1;
    }
    memcpy(devices[deviceCount - 1], "/dev/mv2trace/register", 23);
    dispatch = dispatch_create();
    if (dispatch == 0) {
        if (options.verbose)
            printf("%s: Can't create the dispatch sruct\n", progname);
        return 1;
    }
    memset(resmgrAttr, 0, sizeof(resmgrAttr));
    iofunc_func_init(8, connectFuncs, 26, &ioFuncs);
    ioFuncs.read = ioRead;
    ioFuncs.write = ioWrite;
    ioFuncs.unblock = ioUnblock;
    ioFuncs.devctl = ioDevctl;
    attrs = malloc(deviceCount * 4);
    if (attrs == 0) {
        if (options.verbose)
            printf("%s: Error malloc() Init PrjSpecAttrs [] \n", progname);
        return 1;
    }
    if ((attrs[deviceCount - 1] = malloc(sizeof(Attr))) == 0) {
        if (options.verbose)
            printf("%s: Error malloc() Init PrjSpecAttrs [][] \n", progname);
        return 1;
    }
    if (options.verbose > 2)
        printf("%s: attaching init pathname %s\n", progname, "/dev/mv2trace/register");
    iofunc_attr_init(attrs[deviceCount - 1], 0x21b6, 0, 0);
    attrs[deviceCount - 1]->mount = mountFuncs;
    attrs[deviceCount - 1]->prj.device = deviceCount - 1;
    resmgrId = resmgr_attach(dispatch, resmgrAttr, "/dev/mv2trace/register", 0, 0, connectFuncs, &ioFuncs,
                             attrs[deviceCount - 1]);
    if (resmgrId == -1) {
        if (options.verbose)
            printf("%s: Can't attach pathname %s\n", progname, "/dev/mv2trace/register");
        return 1;
    }
    if (parseOptions(argc, argv) == 1)
        return 1;
    if (options.verbose > 2)
        printf("%s: Bufsize %d\n", progname, options.bufsize);
    startServer(&options);
    runServer();
    if (options.verbose > 2)
        printf("%s: entering dispatch loop\n", progname);
    context = dispatch_context_alloc(dispatch);
    while (stopped == 0) {
        context = dispatch_block(context);
        if (context == 0) {
            if (options.verbose)
                printf("%s: dispatch_block failed\n", progname);
            return 1;
        }
        dispatch_handler(context);
    }
    stopServer();
    return 0;
}
