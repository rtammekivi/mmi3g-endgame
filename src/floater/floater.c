typedef struct {
    int _opaque[20];
} FILE;
extern FILE _Stderr;
#define stderr (&_Stderr)

extern int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())
#define EEXIST 17

extern char *optarg;

#define O_RDWR 0x2
#define O_CREAT 0x100
#define O_EXCL 0x400
#define SHMCTL_ANON 0x1

int fprintf(FILE *fp, const char *format, ...);
int getopt(int argc, char *const argv[], const char *optstring);
int atoi(const char *s);
void exit(int status);
int shm_open(const char *name, int oflag, int mode);
int shm_ctl(int fd, int flags, unsigned long long paddr, unsigned long long size);

int main(int argc, char *argv[])
{
    int fd;
    int size = 0x0ec82e00;
    int flags;
    int mode;
    char c;
    char *name = "/dev/shmem/floater";

    while (1) {
        if ((c = getopt(argc, argv, "s:f:")) == -1) {
            break;
        }
        switch (c) {
        case 's':
            size = atoi(optarg) << 20;
            break;
        }
    }
    fd = shm_open(name, O_RDWR | O_CREAT | O_EXCL, 0666);
    if (fd == -1) {
        if (errno == EEXIST) {
            fd = shm_open(name, O_RDWR, 0666);
        } else {
            fprintf(stderr, "Failed to opencreate shared object %d\n", errno);
            exit(1);
        }
    } else if (shm_ctl(fd, SHMCTL_ANON, 0, size) == -1) {
        fprintf(stderr, "Failed to grow the shared object  %d\n", errno);
        exit(1);
    }
    return 0;
}
