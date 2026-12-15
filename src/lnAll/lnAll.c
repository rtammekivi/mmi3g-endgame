int printf(const char *format, ...);
char *strerror(int errnum);
int strncmp(const char *s1, const char *s2, unsigned n);
int pathmgr_symlink(const char *path, const char *symlink);
extern int *__get_errno_ptr(void) __attribute__((__const__));
#define errno (*__get_errno_ptr())

struct link {
    char *path;
    char *target;
};

int main(int argc, char **argv)
{
    int i;
    struct link *links = 0;
    struct link bbt[] = {
        { "/HBpersistence/sss/general", "/mnt/sss/general" },
        { "/HBpersistence/sss/tts", "/mnt/sss/tts" },
        { "/HBpersistence/sss/recog", "/mnt/sss/recog" },
        { "/tmp", "/dev/shmem/sss" },
        { "/database/SDS", "/dev/shmem/sss/SDS" },
        { "/dev/ipc/ch5", "/dev/ipc/ioc/ch5" },
        { "/HBpersistence", "/addr_ul" },
        { "/HBpersistence", "/addr_ka" },
        { "", "" },
    };
    struct link bnav[] = {
        { "/HBpersistence/sss/general", "/mnt/sss/general" },
        { "/HBpersistence/sss/tts", "/mnt/sss/tts" },
        { "/HBpersistence/sss/recog", "/mnt/sss/recog" },
        { "/tmp", "/dev/shmem/sss" },
        { "/SDS", "/dev/shmem/sss/SDS" },
        { "/dev/ipc/ch5", "/dev/ipc/ioc/ch5" },
        { "/HBpersistence", "/addr_ul" },
        { "/HBpersistence", "/addr_ka" },
        { "/HBpersistence/navi/flash", "/flash" },
        { "/HBpersistence/navi/nobss", "/nobss" },
        { "/HBpersistence/navi/db", "/database" },
        { "/mnt/efs-extended/map", "/database/map" },
        { "", "" },
    };
    struct link b[] = {
        { "/dev/ipc/ch5", "/dev/ipc/ioc/ch5" },
        { "/HBpersistence", "/addr_ul" },
        { "/HBpersistence", "/addr_ka" },
        { "", "" },
    };
    struct link hnav[] = {
        { "/mnt/efs-extended/sss/general", "/mnt/sss/general" },
        { "/tmp", "/dev/shmem/sss" },
        { "/SDS", "/dev/shmem/sss/SDS" },
        { "/dev/ipc/ch5", "/dev/ipc/ioc/ch5" },
        { "/HBpersistence", "/addr_ul" },
        { "/HBpersistence", "/addr_ka" },
        { "/HBpersistence/navi/flash", "/flash" },
        { "/HBpersistence/navi/nobss", "/nobss" },
        { "/HBpersistence/navi/db", "/database" },
        { "/mnt/nav/map", "/database/map" },
        { "", "" },
    };
    int status;

    links = hnav;
    if (argc > 1) {
        if (strncmp(argv[1], "BBT", 3) == 0) {
            links = bbt;
        } else if (strncmp(argv[1], "BNav", 4) == 0) {
            links = bnav;
        } else if (strncmp(argv[1], "B", 1) == 0) {
            links = b;
        } else if (strncmp(argv[1], "HNav", 4) == 0) {
            links = hnav;
        }
    }
    for (i = 0; *links[i].path != '\0'; i++) {
        if (pathmgr_symlink(links[i].path, links[i].target) == -1) {
            status = errno;
            printf("cannot link %s %s status %s\n", links[i].path, links[i].target, strerror(status));
        }
    }
    return 0;
}
