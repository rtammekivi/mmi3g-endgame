#include "qnx.h"

#ifdef __USAGE
test-dev-nvram - Puts the DDR-RAM into self-refresh mode, does tests to
                 proof memory consistency.
                 Attention: Self-refresh can only be activated if all DMA
                 operations are finished and no bus master is accessing the
                 DDR RAM via PCI. Thus, the PCI will be reset and all DMA
                 transfers will be stopped before. If self-refresh is to be
                 activated, all interrupts will be disabled and this process
                 waits in an endless loop (waiting for the controller to be
                 switched off).
                 The system _hangs_ when activating self-refresh!!

test-dev-nvram [-s] [-d device [-w]] [-t [-o offset -l length]]

Options:
 -s          activate self-refresh mode (system will hang!!)
 -t          carry out tests:
               if -s is set, the given area is filled with a test pattern
               if -s is not set, the given area's contents is checked
 -d device   test only this device

Examples:
Puts the DDR-RAM into self-refresh:
   test-dev-nvram -s
Fills the NVRAM area with a test pattern and puts the DDR-RAM into
self-refresh:
   test-dev-nvram -s -t
Checks the NVRAM area for containing the previously written test pattern:
   test-dev-nvram -t
#endif

#define NVRAM_PATH "/dev/nvram"
#define DCMD_NVRAM_SELFREFRESH 0x0501
#define DCMD_NVRAM_GET_SELFREFRESH 0x40040502
#define PATTERN_SEED 0xaffecafe

static const char info[256] =
    "NAME=test-dev-nvram\0"
    "DATE=2006/08/07_14-56-16_UTC\0"
    "HOST=OEKAP81W\0"
    "USER=JFelleisen\0"
    "PLABEL=PL_qnx_test-dev-nvram_06321A\0"
    "QNX_VERSION=632\0"
    "QNX_LABEL=RL_qnx_os_632_PSP2b_06311A\0"
    "GCC_VERSION=3.4.4\0"
    "CPU=sh";

static const char *info_get(const char *key)
{
    size_t len;
    const char *p;
    const char *end;

    if (key == NULL)
        return NULL;
    len = strlen(key);
    p = info;
    end = p + sizeof(info);
    while (p < end && *p) {
        if (strncmp(p, key, len) == 0 && p[len] == '=')
            return p + len + 1;
        p += strlen(p) + 1;
    }
    return NULL;
}

static char *info_version(char *buf, size_t size)
{
    const char *plabel = info_get("PLABEL");
    const char *date = info_get("DATE");
    const char *user = info_get("USER");
    const char *host = info_get("HOST");

    if (plabel)
        snprintf(buf, size, "%s, built %s", plabel, date ? date : "?");
    else
        snprintf(buf, size, "[DATE=%s USER=%s HOST=%s]", date ? date : "(null)", user ? user : "(null)",
                 host ? host : "(null)");
    return buf;
}

struct shm {
    char *name;
    int size;
    struct shm *next;
};

static struct shm *shm_list;

static struct {
    int selfrefresh;
    int test;
    unsigned int offset;
    unsigned int length;
    int reserved;
    char *device;
    int write;
} opts;

static unsigned int next_pattern(unsigned int x);

static void *map_area(unsigned int offset, unsigned int length)
{
    return mmap(0, length, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_PHYS | MAP_SHARED, NOFD, offset);
}

static void get_nvram_area(void)
{
    char *strings;
    struct asinfo_entry *as;
    int num;
    char name[100];

    strings = SYSPAGE_ENTRY(strings)->data;
    as = SYSPAGE_ENTRY(asinfo);
    opts.length = 0;
    for (num = _syspage_ptr->asinfo.entry_size / sizeof(*as); num; num--) {
        strcpy(name, strings + as->name);
        if (strcmp(name, "nvram") == 0) {
            opts.offset = as->start;
            opts.length = as->end - as->start + 1;
            break;
        }
        as++;
    }
}

static void write_pattern(struct shm *shm)
{
    int fd;
    unsigned int pattern;
    int count;
    unsigned int *p;
    int i = 0;

    while (shm) {
        pattern = PATTERN_SEED + i;
        i++;
        count = shm->size;
        printf("%s: Write %d bytes test pattern @ %s.\n", __progname, shm->size, shm->name);
        fd = shm_open(shm->name, O_RDWR, 0777);
        if (fd == -1) {
            fprintf(stderr, "%s: open failed: %s\n", __progname, strerror(errno));
            exit(1);
        }
        p = mmap(0, shm->size, PROT_WRITE | PROT_NOCACHE, MAP_SHARED, fd, 0);
        if (p == MAP_FAILED) {
            fprintf(stderr, "%s: mmap failed: %s\n", __progname, strerror(errno));
            exit(1);
        }
        while (count > 3) {
            pattern = *p++ = next_pattern(pattern);
            count -= 4;
        }
        close(fd);
        shm = shm->next;
    }
}

static unsigned int next_pattern(unsigned int x)
{
    unsigned int a = x;
    unsigned int b = x >> 21;

    return (x << 1) | ((a ^ b) & 1);
}

static int compare_pattern(struct shm *shm)
{
    int fd;
    int pattern;
    int count;
    unsigned int *p;
    int failed;
    int diffs;
    int ret = 0;
    int i = 0;

    while (shm) {
        pattern = PATTERN_SEED + i;
        i++;
        count = shm->size;
        failed = 0;
        diffs = 0;
        printf("%s: Compare %d bytes test pattern @ %s.\n", __progname, shm->size, shm->name);
        fd = shm_open(shm->name, O_RDONLY, 0777);
        if (fd == -1) {
            fprintf(stderr, "%s: open failed: %s\n", __progname, strerror(errno));
            exit(1);
        }
        p = mmap(0, shm->size, PROT_READ | PROT_NOCACHE, MAP_SHARED, fd, 0);
        if (p == MAP_FAILED) {
            fprintf(stderr, "%s: mmap failed: %s\n", __progname, strerror(errno));
            exit(1);
        }
        while (count > 3) {
            pattern = next_pattern(pattern);
            if (pattern != *p++) {
                diffs++;
                failed = -1;
                ret = -1;
            }
            count -= 4;
        }
        if (failed)
            printf("%s: %d differences found\n", __progname, diffs);
        close(fd);
        shm = shm->next;
    }
    return ret;
}

static int self_refresh(void)
{
    int fd;

    printf("%s: Put DDR-RAM into self-refresh mode\n", __progname);
    fd = open(NVRAM_PATH "/.ctl", O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "%s: could not open %s/.ctl\n", __progname, NVRAM_PATH);
        perror(__progname);
        exit(1);
    }
    if (devctl(fd, DCMD_NVRAM_SELFREFRESH, NULL, 0, NULL)) {
        fprintf(stderr, "%s: could not activate self refresh mode\n", __progname);
        perror(__progname);
        exit(1);
    }
    return 0;
}

static int get_status(void)
{
    int fd;
    int status;

    fd = open(NVRAM_PATH "/.ctl", O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "%s: could not open %s/.ctl\n", __progname, NVRAM_PATH);
        perror(__progname);
        return -1;
    }
    if (devctl(fd, DCMD_NVRAM_GET_SELFREFRESH, &status, sizeof(status), NULL)) {
        fprintf(stderr, "%s: could not get SelfRefresh status\n", __progname);
        return -1;
    }
    printf("%s: SelfRefresh status: SelfRefresh was %s\n", __progname, status ? "probably active" : "inactive");
    close(fd);
    return 0;
}

static int fill_shm_list(const char *device)
{
    DIR *dir;
    struct shm *last;
    struct stat st;
    struct shm *shm;
    struct dirent *ent;

    dir = opendir(NVRAM_PATH);
    shm_list = last = NULL;
    if (!dir)
        return -1;
    for (;;) {
        ent = readdir(dir);
        if (ent == NULL)
            break;
        if (strcmp(ent->d_name, ".ctl") == 0 || strcmp(ent->d_name, ".guard") == 0)
            continue;
        if (device && strcmp(ent->d_name, device))
            continue;
        shm = malloc(sizeof(*shm));
        if (!shm) {
            fprintf(stderr, "%s: %s\n", __progname, __func__);
            perror(__progname);
            exit(1);
        }
        memset(shm, 0, sizeof(*shm));
        if (!last) {
            last = shm_list = shm;
        } else {
            last->next = shm;
            last = last->next;
        }
        last->name = malloc(strlen(ent->d_name) + 12);
        if (!last->name) {
            fprintf(stderr, "%s: %s\n", __progname, __func__);
            perror(__progname);
            exit(1);
        }
        sprintf(last->name, "%s/%s", NVRAM_PATH, ent->d_name);
        if (stat(last->name, &st)) {
            fprintf(stderr, "%s: could not stat %s\n", __progname, last->name);
            perror(__progname);
            exit(1);
        }
        last->size = st.st_size;
    }
    closedir(dir);
    return 0;
}

int main(int argc, char *argv[])
{
    int c;
    struct shm *shm = shm_list;
    int ret;

    if (ThreadCtl(_NTO_TCTL_IO, 0)) {
        fprintf(stderr, "%s: Could not get IO privity\n", __progname);
        return 1;
    }
    memset(&opts, 0, sizeof(opts));
    while ((c = getopt(argc, argv, "sto:l:d:w")) != -1) {
        switch (c) {
        case 's':
            opts.selfrefresh = 1;
            break;
        case 't':
            opts.test = 1;
            break;
        case 'd':
            opts.device = optarg;
            break;
        case 'w':
            opts.write = 1;
            break;
        default:
            fprintf(stderr, "%s: unknown parameter given\n", __progname);
            return 1;
        }
    }
    if (get_status())
        fprintf(stderr, "%s: SelfRefresh status could not be obtained\n", __progname);
    if (fill_shm_list(opts.device)) {
        printf("%s: %s does not exist\n", __progname, NVRAM_PATH);
        perror(__progname);
        return 1;
    }
    printf("%s: found shared memories\n", __progname);
    while (shm) {
        printf("   %s (%d)\n", shm->name, shm->size);
        shm = shm->next;
    }
    if (opts.test) {
        if (!opts.length || !opts.length) {
            get_nvram_area();
            if (!opts.length) {
                fprintf(stderr, "%s: if test is required, offset and length must be given\n", __progname);
                return 1;
            }
        }
        printf("%s: test area start:0x%x size:0x%x\n", __progname, opts.offset, opts.length);
    }
    if (opts.test && opts.selfrefresh) {
        ret = (int)map_area(opts.offset, opts.length);
        if (ret == -1) {
            fprintf(stderr, "%s: mapping of test area failed\n", __progname);
            return 1;
        }
        write_pattern(shm_list);
        self_refresh();
    } else if (opts.test && !opts.selfrefresh && !opts.device) {
        ret = (int)map_area(opts.offset, opts.length);
        if (ret == -1) {
            fprintf(stderr, "%s: mapping of test area failed\n", __progname);
            return 1;
        }
        if (compare_pattern(shm_list)) {
            printf("%s: memory comparision FAILED!\n", __progname);
            return 1;
        }
        printf("%s: memory comparision OK!\n", __progname);
        return 0;
    } else if (opts.selfrefresh && !opts.device) {
        self_refresh();
    } else if (opts.device) {
        if (opts.write) {
            write_pattern(shm_list);
            return 0;
        }
        if (compare_pattern(shm_list)) {
            printf("%s: memory comparision FAILED!\n", __progname);
            return 1;
        }
        printf("%s: memory comparision OK!\n", __progname);
        return 0;
    } else {
        printf("%s: Nothing to be done!!\n", __progname);
    }
    return 0;
}
