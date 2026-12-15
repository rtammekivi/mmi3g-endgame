#define NULL ((void *)0)

typedef unsigned int size_t;
typedef struct {
    int _opaque[20];
} FILE;
extern FILE _Stderr;
#define stderr (&_Stderr)

extern char *optarg;
extern int optind;
extern char **environ;

#define P_OVERLAY 2

int printf(const char *format, ...);
int fprintf(FILE *fp, const char *format, ...);
FILE *fopen(const char *path, const char *mode);
char *fgets(char *s, int n, FILE *fp);
char *getenv(const char *name);
void *malloc(size_t size);
void *calloc(size_t n, size_t size);
void *memset(void *s, int c, size_t n);
void *memcpy(void *d, const void *s, size_t n);
size_t strlen(const char *s);
char *strcat(char *d, const char *s);
char *strncpy(char *d, const char *s, size_t n);
char *strtok(char *s, const char *sep);
char *strdup(const char *s);
int strcmp(const char *a, const char *b);
int getopt(int argc, char *const argv[], const char *optstring);
int spawnvpe(int mode, const char *file, char *const argv[], char *const envp[]);

int verbose;

static int options(int argc, char *argv[])
{
    int c;

    while ((c = getopt(argc, argv, "v")) != -1) {
        switch (c) {
        case 'v':
            verbose = 1;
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
    fprintf(stderr, "Usage: %s [options] command [arg...]\n", argv[0]);
    return -1;
}

char *read_config(char *components)
{
    char line[256];
    char name[256];
    FILE *fp;

    memset(line, 0, sizeof(line));
    memset(name, 0, sizeof(name));
    fp = fopen(getenv("COMPONENTS_CONFIG"), "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (line[0] != '#') {
                if (line[strlen(line) - 2] == '\r') {
                    strncpy(name, line, strlen(line) - 2);
                } else if (line[strlen(line) - 1] == '\n') {
                    strncpy(name, line, strlen(line) - 1);
                } else {
                    strncpy(name, line, strlen(line));
                }
                strcat(components, name);
                strcat(components, ";");
                strncpy(name, " ", sizeof(name));
            }
            strncpy(line, " ", sizeof(line));
        }
    }
    return components;
}

char **copy_args(int argc, char *argv[])
{
    int i;
    char *arg;
    char **args;

    args = calloc(argc + 1, sizeof(char *));
    for (i = 0; i < argc; i++) {
        arg = malloc(strlen(argv[i]) + 1);
        memcpy(arg, argv[i], strlen(argv[i]));
        args[i] = arg;
    }
    return args;
}

int main(int argc, char *argv[])
{
    char components[10000];
    char **args;
    char *name;
    int n;

    memset(components, 0, sizeof(components));
    if ((n = options(argc, argv)) < 0) {
        return 1;
    }
    args = copy_args(argc - n, &argv[n]);
    if (verbose == 1) {
        printf("check component load of \"%s\" ...\n", args[0]);
    }
    read_config(components);
    name = strtok(strdup(components), ";");
    while (name != NULL) {
        if (strcmp(name, args[0]) == 0) {
            printf("component \"%s\" not loaded\n", args[0]);
            return 0;
        }
        name = strtok(NULL, ";");
    }
    if (verbose == 1) {
        printf("starting component \"%s\"...\n", args[0]);
    }
    if (spawnvpe(P_OVERLAY, args[0], args, environ) == -1) {
        fprintf(stderr, "error: component %s not found and not loaded!\n", args[0]);
    }
    return 0;
}
