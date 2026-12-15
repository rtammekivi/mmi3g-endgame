#define NULL ((void *)0)

typedef unsigned int size_t;
typedef struct {
    int _opaque[20];
} FILE;
extern FILE _Stderr;
#define stderr (&_Stderr)

extern int optind;

int printf(const char *format, ...);
int fprintf(FILE *fp, const char *format, ...);
void perror(const char *s);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *fp);
char *fgets(char *s, int n, FILE *fp);
void *memset(void *s, int c, size_t n);
void *memcpy(void *d, const void *s, size_t n);
size_t strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
char *strncpy(char *d, const char *s, size_t n);
char *strtok(char *s, const char *sep);
int getopt(int argc, char *const argv[], const char *optstring);
void exit(int status);
int pathmgr_symlink(const char *path, const char *symlink);
int pathmgr_unlink(const char *path);

struct {
    int m;
    int v;
    int r;
    int s;
} opts;

int options(int argc, char *argv[])
{
    int c;

    while ((c = getopt(argc, argv, "s:m;v;r")) != -1) {
        printf("%c\n", c);
        switch (c) {
        case 'v':
            opts.v = 1;
            break;
        case 'r':
            opts.r = 1;
            break;
        case 's':
            opts.s = 1;
            break;
        case 'm':
            opts.m = 1;
            break;
        case '?':
        default:
            goto usage;
        }
    }
    if (optind < argc || optind == argc) {
        return optind;
    }
usage:
    fprintf(stderr, "\r%s [-v] [-r] [-s <sync interface name>] [-m <targetserver mountpoint>] <cfg-file>\n", argv[0]);
    return -1;
}

char *build_path(char *dir, char *name)
{
    int len;
    char path[256];

    __builtin_memset(path, 0, 255);
    len = strlen(dir);
    if (dir[len - 1] != '/' && name[0] != '/') {
        dir = strcat(dir, "/");
        return strcat(dir, name);
    } else if (dir[len - 1] == '/' && name[0] == '/') {
        strncpy(path, dir, len - 1);
        return strcat(path, name);
    }
    return strcat(dir, name);
}

int main(int argc, char *argv[])
{
    int mode = 0;
    int unused1 = 0;
    int unused2 = 0;
    FILE *fp = NULL;
    int unused3 = 0;
    char line[256];
    char *tok;
    char name[256];
    char target[256];
    char link[256];
    char dest[256];
    char extra[256];
    char mount[256];
    char sync[256];
    char base[256];
    char **args;
    int unused4;

    __builtin_memset(line, 0, sizeof(line));
    tok = NULL;
    __builtin_memset(name, 0, sizeof(name));
    __builtin_memset(target, 0, sizeof(target));
    __builtin_memset(link, 0, sizeof(link));
    __builtin_memset(dest, 0, sizeof(dest));
    __builtin_memset(extra, 0, sizeof(extra));
    __builtin_memset(mount, 0, sizeof(mount));
    __builtin_memset(sync, 0, sizeof(sync));
    __builtin_memset(base, 0, sizeof(base));
    unused4 = 0;
    if (argc < 2 || argc > 7) {
        printf("\rmkprocsymlinks [-v] [-r] [-s <sync interface name>] [-m <targetserver mountpoint>] <cfg-file>\n");
        exit(-1);
    }
    options(argc, argv);
    printf("s: %d\n", opts.s);
    printf("v: %d\n", opts.v);
    printf("r: %d\n", opts.r);
    printf("m: %d\n", opts.m);
    if (opts.r == 1) {
        args = ++argv;
    }
    if (opts.v == 1) {
        args = ++argv;
    }
    if (opts.s == 1) {
        args = ++argv;
        args = ++argv;
        strcpy(sync, "/dev/shmem/");
        strcat(sync, *args);
        printf("%s\n", sync);
    }
    if (opts.m == 1) {
        mode = 2;
        args = ++argv;
        args = ++argv;
        strcpy(mount, *args);
    } else {
        args = argv;
    }
    if (args[1] == NULL) {
        printf("\rmkprocsymlinks [-v] [-r] [-s <sync interface name>] [-m <targetserver mountpoint>] <cfg-file>\n");
        exit(-1);
    }
    printf("mkprocsymlinks 0.10, reading %s\n", args[1]);
    fp = fopen(args[1], "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (strlen(line) != 1) {
                tok = strtok(line, ",");
                strcpy(name, tok);
                tok = strtok(NULL, ",");
                strcpy(target, tok);
                tok = strtok(NULL, ",");
                if (tok[strlen(tok) - 2] == '\r') {
                    strncpy(link, tok, strlen(tok) - 2);
                } else if (tok[strlen(tok) - 1] == '\n') {
                    strncpy(link, tok, strlen(tok) - 1);
                } else {
                    strncpy(link, tok, strlen(tok));
                }
                if (opts.m == 1) {
                    strcpy(base, mount);
                    strcpy(dest, build_path(base, target));
                    strncpy(base, " ", sizeof(base));
                } else {
                    strcpy(dest, build_path(name, target));
                }
                if (opts.r == 1) {
                    if (opts.v == 1) {
                        printf("unlink  %s\n", link);
                    }
                    if (pathmgr_unlink(link) == -1) {
                        char msg[255] = "Can't unlink: ";

                        strcat(msg, link);
                        perror(msg);
                    }
                }
                if (opts.v == 1) {
                    printf("pathmgr_symlink  %s - %s\n", dest, link);
                }
                if (pathmgr_symlink(dest, link) == -1) {
                    char msg[255] = "Can't make link: ";

                    strcat(msg, dest);
                    strcat(msg, " --> ");
                    strcat(msg, link);
                    perror(msg);
                }
                strncpy(name, " ", sizeof(name));
                strncpy(target, " ", sizeof(target));
                strncpy(link, " ", sizeof(link));
                strncpy(dest, " ", sizeof(dest));
                strncpy(extra, " ", sizeof(extra));
            }
        }
        fopen(sync, "w");
        printf("done\n");
        fclose(fp);
    } else {
        fprintf(stderr, "\rfile %s not found\n", args[1]);
    }
    exit(0);
}
