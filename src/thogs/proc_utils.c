/* cflags: -Os -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: getFreeMem=0x08042e5c getTotalMem=0x08042f10 get_name_for_pid=0x08042fa8 get_pid_for_name=0x08043098 crc32=0x080431cc proc_info=0x08043204 num_pages=0x08043244 get_mapinfo=0x08043284 get_so_info=0x08043324 so_string=0x08043524 print_so_fd=0x080435f0 print_so=0x08043704 backtrace_fd=0x08043720 backtrace=0x08043ad4 get_num_threads=0x08043b00 get_tls_name=0x08043c14 get_thread_name=0x08043d74 get_thread_names=0x08043e54 err=0x08047380 in_backtrace=0x08047384 map=0x08047388 crc_table=0x08046dc8 errtable=0x08046da8 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <ctype.h>
#include <dirent.h>
#include <devctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/neutrino.h>
#include <sys/procfs.h>
#include <sys/syspage.h>
#include <sys/storage.h>
#include "proc_utils.h"

#define SO_FLAGS 0x400561

extern void *__malloc(size_t size);
extern void __free(void *ptr);

static unsigned crc_table[256] = {
    0x00000000, 0x77073096, 0xee0e612c, 0x990951ba, 0x076dc419, 0x706af48f,
    0xe963a535, 0x9e6495a3, 0x0edb8832, 0x79dcb8a4, 0xe0d5e91e, 0x97d2d988,
    0x09b64c2b, 0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
    0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7,
    0x136c9856, 0x646ba8c0, 0xfd62f97a, 0x8a65c9ec, 0x14015c4f, 0x63066cd9,
    0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
    0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c,
    0xdbbbc9d6, 0xacbcf940, 0x32d86ce3, 0x45df5c75, 0xdcd60dcf, 0xabd13d59,
    0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
    0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924,
    0x2f6f7c87, 0x58684c11, 0xc1611dab, 0xb6662d3d, 0x76dc4190, 0x01db7106,
    0x98d220bc, 0xefd5102a, 0x71b18589, 0x06b6b51f, 0x9fbfe4a5, 0xe8b8d433,
    0x7807c9a2, 0x0f00f934, 0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x086d3d2d,
    0x91646c97, 0xe6635c01, 0x6b6b51f4, 0x1c6c6162, 0x856530d8, 0xf262004e,
    0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
    0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65,
    0x4db26158, 0x3ab551ce, 0xa3bc0074, 0xd4bb30e2, 0x4adfa541, 0x3dd895d7,
    0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
    0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa,
    0xbe0b1010, 0xc90c2086, 0x5768b525, 0x206f85b3, 0xb966d409, 0xce61e49f,
    0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
    0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x03b6e20c, 0x74b1d29a,
    0xead54739, 0x9dd277af, 0x04db2615, 0x73dc1683, 0xe3630b12, 0x94643b84,
    0x0d6d6a3e, 0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0x0a00ae27, 0x7d079eb1,
    0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb,
    0x196c3671, 0x6e6b06e7, 0xfed41b76, 0x89d32be0, 0x10da7a5a, 0x67dd4acc,
    0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
    0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b,
    0xd80d2bda, 0xaf0a1b4c, 0x36034af6, 0x41047a60, 0xdf60efc3, 0xa867df55,
    0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
    0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28,
    0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7, 0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d,
    0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x026d930a, 0x9c0906a9, 0xeb0e363f,
    0x72076785, 0x05005713, 0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0x0cb61b38,
    0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7, 0x0bdbdf21, 0x86d3d2d4, 0xf1d4e242,
    0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
    0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69,
    0x616bffd3, 0x166ccf45, 0xa00ae278, 0xd70dd2ee, 0x4e048354, 0x3903b3c2,
    0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
    0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9,
    0xbdbdf21c, 0xcabac28a, 0x53b39330, 0x24b4a3a6, 0xbad03605, 0xcdd70693,
    0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
    0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d,
};

static char *errtable[] = {
    "no error",
    "Error in opening procfs for pid",
    "Can't get mem for so info via __malloc",
    "Can't get page map informations",
    "Can't get mem for map info via __malloc",
    "Can't get num of pages for process",
    "Can't get process info",
    NULL
};

static int err;
static volatile int in_backtrace;
static struct {
    procfs_debuginfo info;
    char buff[_POSIX_PATH_MAX];
} map;

int getFreeMem(void)
{
    struct stat st;
    char path[32];
    int fd;
    int rc;
    int ret = -1;

    strcpy(path, "/proc");
    if ((fd = open(path, O_RDONLY)) == -1) {
        printf("[getFreeMem] couldn't open %s: %s\n", path, strerror(errno));
    } else {
        rc = fstat(fd, &st);
        close(fd);
        if (rc == -1)
            printf("[getFreeMem] couldn't get stat info for %s: %s\n", path, strerror(errno));
        else
            ret = st.st_size;
    }
    return ret;
}

uint64_t getTotalMem(void)
{
    uint64_t total = 0;
    char *str = SYSPAGE_ENTRY(strings)->data;
    struct asinfo_entry *as = SYSPAGE_ENTRY(asinfo);
    int num;

    for (num = (unsigned short)(_syspage_ptr->asinfo.entry_size / sizeof(*as)); num != 0; num--) {
        if (strcmp(&str[as->name], "ram") == 0)
            total += as->end - as->start + 1;
        as++;
    }
    return total;
}

char *get_name_for_pid(pid_t pid, int verbose)
{
    char path[256];
    char *name = NULL;
    int fd;

    if (verbose > 0)
        printf("get_name_for_pid - %7d", pid);
    sprintf(path, "/proc/%d/as", pid);
    if ((fd = open(path, O_RDONLY)) != -1) {
        if (devctl(fd, DCMD_PROC_MAPDEBUG_BASE, &map, sizeof(map), 0) != EOK) {
            map.info.vaddr = 0;
            strcpy(map.info.path, "not_available");
            if (pid == 1)
                strcpy(map.info.path, "procnto");
        } else {
            name = map.info.path;
            if (verbose > 0)
                printf(" - %s", name);
        }
        close(fd);
    }
    if (verbose > 0)
        printf("\n");
    return name;
}

int get_pid_for_name(char *name, int verbose)
{
    DIR *dir;
    struct dirent *ent;
    int pid = -1;
    int found = 0;
    char *pname;
    char *base;

    if (verbose > 0)
        printf("get_pid_for_name - %s\n", name);
    if ((dir = opendir("/proc")) == NULL) {
        fprintf(stderr, "sigkill:  couldn't open /proc, errno %d\n", errno);
        perror(NULL);
        return -1;
    }
    while (!found && (ent = readdir(dir)) != NULL) {
        if (isdigit(ent->d_name[0])) {
            pid = atoi(ent->d_name);
            pname = get_name_for_pid(pid, verbose);
            if (pname != NULL && name != NULL) {
                base = strrchr(pname, '/');
                if (base != NULL)
                    base++;
                else
                    base = pname;
                if (strcmp(name, base) == 0) {
                    found = 1;
                    if (verbose > 1)
                        printf("get_pid_for_name - found pid %d for %s\n", pid, name);
                } else {
                    pid = -1;
                }
            }
        } else {
            pid = -1;
        }
    }
    closedir(dir);
    if (verbose > 0)
        printf("get_pid_for_name - rc = %d\n", pid);
    return pid;
}

unsigned crc32(const char *buf, unsigned len)
{
    unsigned crc = 0xffffffff;

    if (buf != NULL)
        for (; len != 0; len--)
            crc = crc_table[(*buf++ ^ crc) & 0xff] ^ (crc >> 8);
    return ~crc;
}

int proc_info(int fd, procfs_info *info)
{
    int ret = 0;

    if (devctl(fd, DCMD_PROC_INFO, info, sizeof(*info), 0) != EOK) {
        err = 6;
        ret = -1;
    }
    return ret;
}

int num_pages(int fd, int *num)
{
    int ret = 0;

    *num = 0;
    if (devctl(fd, DCMD_PROC_PAGEDATA, NULL, 0, num) != EOK) {
        err = 5;
        ret = -1;
    }
    return ret;
}

int get_mapinfo(int fd, int *num, procfs_mapinfo **maps)
{
    int n = 0;
    int ret = 0;
    int size;
    procfs_mapinfo *p;

    if (num_pages(fd, &n) == 0) {
        size = n * sizeof(*p);
        if ((p = __malloc(size)) == NULL) {
            err = 4;
            ret = -1;
        } else if (devctl(fd, DCMD_PROC_PAGEDATA, p, size, &n) != EOK) {
            __free(p);
            err = 3;
            ret = -1;
        } else {
            *num = n;
            *maps = p;
        }
    } else {
        ret = -1;
    }
    return ret;
}

int get_so_info(pid_t pid, int *num, struct so_entry **list)
{
    int ret = 0;
    procfs_info info;
    struct {
        procfs_debuginfo info;
        char buff[_POSIX_PATH_MAX];
    } dbg;
    char path[512];
    int nmaps = 0;
    procfs_mapinfo *maps = NULL;
    struct so_entry *so;
    char *name;
    int fd;
    int i;
    int count;

    *num = 0;
    *list = NULL;
    sprintf(path, "/proc/%d/as", pid);
    if ((fd = open(path, O_RDONLY)) != -1) {
        if (proc_info(fd, &info) != 0)
            return -1;
        if (get_mapinfo(fd, &nmaps, &maps) != 0)
            return -1;
        count = 0;
        for (i = 0; i < nmaps; i++)
            if ((maps[i].flags & SO_FLAGS) == SO_FLAGS)
                count++;
        if ((so = __malloc(count * sizeof(*so))) == NULL) {
            err = 2;
            count = 0;
            ret = -1;
        } else {
            count = 0;
            for (i = 0; i < nmaps; i++) {
                if ((maps[i].flags & SO_FLAGS) == SO_FLAGS) {
                    dbg.info.vaddr = maps[i].vaddr;
                    dbg.info.path[0] = '\0';
                    name = dbg.info.path;
                    if (info.base_address < maps[i].vaddr || info.base_address > maps[i].vaddr + maps[i].size) {
                        if (devctl(fd, DCMD_PROC_MAPDEBUG, &dbg, sizeof(dbg), 0) == EOK) {
                            so[count].vaddr = maps[i].vaddr;
                            strncpy(so[count++].name, name, 256);
                        }
                    }
                }
            }
        }
        __free(maps);
        *num = count;
        *list = so;
        close(fd);
    } else {
        err = 1;
        ret = -1;
    }
    return ret;
}

int so_string(pid_t pid, char *buf, unsigned size)
{
    char tmp[12];
    int n;
    struct so_entry *list = NULL;
    int i;

    *buf = 0;
    if (get_so_info(pid, &n, &list) == 0) {
        for (i = 0; i < n; i++) {
            if (strlen(buf) + strlen(list[i].name) + 14 > size) {
                *buf = 0;
                return 0;
            }
            strcat(buf, list[i].name);
            strcat(buf, " 0x");
            strcat(buf, itoa((int)list[i].vaddr, tmp, 16));
            strcat(buf, "\n");
        }
        __free(list);
    }
    return 1;
}

void print_so_fd(int fd, char *name, pid_t pid)
{
    char buf[256];
    int n;
    struct so_entry *list = NULL;
    int i;

    sprintf(buf, "%s pid %d has the following shared object mappings\n", name, pid);
    write(fd, buf, strlen(buf));
    if (get_so_info(pid, &n, &list) == 0) {
        for (i = 0; i < n; i++) {
            sprintf(buf, "   @%8x %s\n", (int)list[i].vaddr, list[i].name);
            write(fd, buf, strlen(buf));
        }
        __free(list);
    } else {
        sprintf(buf, "mod errno %d, %s\nsys errno %d, %s\n", err, errtable[err], errno, strerror(errno));
        write(fd, buf, strlen(buf));
    }
}

void print_so(char *name, pid_t pid)
{
    print_so_fd(1, name, pid);
}

int backtrace_fd(int fd, unsigned func, unsigned ret, int skip, struct bt_info *info, unsigned stack)
{
    char buf[256];
    char tmp[12];
    char line[84];
    unsigned sp = (unsigned)&sp;
    unsigned end;
    unsigned p;
    unsigned start;
    unsigned crc;
    unsigned len;

    __asm__ __volatile__("mov r15,%0" : "=r"(sp));
    if (stack != 0) {
        sp = stack;
    } else {
        if (skip == 0)
            skip = 4;
        sp += skip;
    }
    if (in_backtrace) {
        sprintf(buf, "[backtrace] FATAL - double fault in TID(%d) %s: PID(%d) at %p\n", pthread_self(),
                get_name_for_pid(getpid(), 0), getpid(), (void *)stack);
        write(fd, buf, strlen(buf));
    } else {
        ThreadCtl(_NTO_TCTL_THREADS_HOLD, 0);
        in_backtrace = 1;
        sprintf(buf, "\n[backtrace] INFO - BT in TID(%d) from %s: PID(%d)\n", pthread_self(),
                get_name_for_pid(getpid(), 0), getpid());
        write(fd, buf, strlen(buf));
        strcpy(buf, "data below is the actual callstack V2.3\n");
        write(fd, buf, strlen(buf));
        strcpy(buf, "usable for analysis with proper project MAP file\n\n");
        write(fd, buf, strlen(buf));
        end = (unsigned)__tls();
        for (p = sp; p < end; p += 4) {
            unsigned d = *(unsigned *)p - func;

            if ((ret != 0 && *(unsigned *)p == ret) || d < 100) {
                sp = p;
                break;
            }
        }
        if (p != sp) {
            strcpy(buf, "[backtrace] FATAL - caller function not found on stack!!!\n");
            write(fd, buf, strlen(buf));
        }
        p = sp;
        crc = crc32((char *)p, end - p);
        if (info != NULL) {
            sprintf(buf, "*!B%p,%p,%x,%p,%x,%x*_B\n\r", (void *)p, info->addr, info->id, info->data, info->code,
                    crc);
            write(fd, buf, strlen(buf));
        } else {
            sprintf(buf, "*!B%p,%x,%x,%x,%x,%x*_B\n\r", (void *)p, func, -1, -1, -1, crc);
            write(fd, buf, strlen(buf));
        }
        strcpy(line, "*!C");
        write(fd, line, strlen(line));
        line[0] = 0;
        start = sp;
        do {
            unsigned max = 70;

            if (line[0] == 0) {
                sprintf(tmp, "%08x:", sp);
                strcat(line, tmp);
            }
            sprintf(tmp, "%08x,", *(unsigned *)sp);
            len = strlen(line) + strlen(tmp);
            if (max >= len) {
                strcat(line, tmp);
                sp += 4;
                if (sp < end)
                    continue;
            }
            line[strlen(line) - 1] = 0;
            sprintf(tmp, ":%08x", crc32((char *)start, sp - start));
            strcat(line, tmp);
            sprintf(buf, "\n%s", line);
            write(fd, buf, strlen(buf));
            start = sp;
            line[0] = 0;
        } while (sp < end);
        strcpy(buf, "\n*_C\n");
        write(fd, buf, strlen(buf));
        ThreadCtl(_NTO_TCTL_THREADS_CONT, 0);
        print_so_fd(fd, get_name_for_pid(getpid(), 0), getpid());
    }
    if (info != NULL && info->fatal > 0)
        return 0;
    return 1;
}

int backtrace(unsigned func, unsigned ret, int skip, struct bt_info *info, unsigned stack)
{
    backtrace_fd(1, func, ret, skip, info, stack);
}

int get_num_threads(pid_t pid, int *last)
{
    char path[256];
    procfs_status status;
    procfs_info info;
    int fd;
    int num = 0;
    int i = 0;

    sprintf(path, "/proc/%d/as", pid);
    if ((fd = open(path, O_RDONLY)) == -1) {
        perror("open");
        return 0;
    }
    if (devctl(fd, DCMD_PROC_INFO, &info, sizeof(info), 0) == EOK)
        num = info.num_threads;
    if (num > 500) {
        printf("toolkit::_tbox_get_number_of_threads(): thread_number>500 (%d)! IGNORE PROCESS\n", num);
        *last = 0;
        close(fd);
        return 0;
    }
    status.tid = num;
    while (i <= num) {
        if (devctl(fd, DCMD_PROC_TIDSTATUS, &status, sizeof(status), 0) != EOK)
            break;
        i++;
        status.tid++;
    }
    if (i > num) {
        *last = 0;
        num = 0;
    } else {
        *last = status.tid - 1;
    }
    close(fd);
    return num;
}

char *get_tls_name(int fd, procfs_status *status)
{
    struct _thread_local_storage tls;
    char name[256];
    int found = 0;
    const int len = 4;
    void **keys;
    char *ret;
    int n;
    int i;
    int j;

    {
        char magic[len];

        if (((unsigned char *)status)[59] == 0) {
            return strdup("state 'DEAD'");
        } else {
            lseek(fd, status->tls, SEEK_SET);
            read(fd, &tls, sizeof(tls));
            if (tls.numkeys != 0) {
                keys = malloc(tls.numkeys * sizeof(*keys));
                lseek(fd, (off_t)tls.keydata, SEEK_SET);
                read(fd, keys, tls.numkeys * sizeof(*keys));
                for (i = 0; i < tls.numkeys; i++) {
                    lseek(fd, (off_t)keys[i], SEEK_SET);
                    read(fd, magic, len);
                    if (memcmp(magic, "TLS ", len) == 0) {
                        lseek(fd, (off_t)keys[i] + 4, SEEK_SET);
                        n = read(fd, name, sizeof(name) - 1);
                        for (j = 0; j < n; j++)
                            if (!isprint(name[j]) && name[j] != 0)
                                name[j] = 0;
                        name[strlen(name)] = 0;
                        found = 1;
                    }
                    break;
                }
                free(keys);
            }
            if (found)
                ret = strdup(name);
            else
                ret = strdup("no name");
        }
    }
    return ret;
}

char *get_thread_name(pid_t pid, int tid)
{
    char path[256];
    procfs_status status;
    int fd;
    char *name = NULL;

    sprintf(path, "/proc/%d/as", pid);
    if ((fd = open(path, O_RDONLY)) == -1) {
        perror("open");
        name = strdup("not existing pid");
    } else {
        status.tid = tid;
        if (devctl(fd, DCMD_PROC_TIDSTATUS, &status, sizeof(status), 0) == EOK) {
            if (status.tid == tid)
                name = get_tls_name(fd, &status);
            else
                name = strdup("nonexistent");
        }
        if (name == NULL)
            name = strdup("no name");
        close(fd);
    }
    return name;
}

int get_thread_names(pid_t pid, char **names, int max)
{
    char path[256];
    procfs_status status;
    int fd;
    int tid = 0;

    status.pid = pid;
    status.tid = tid;
    sprintf(path, "/proc/%d/as", pid);
    if ((fd = open(path, O_RDONLY)) == -1) {
        perror("open");
        return 0;
    }
    for (status.tid = 1;; status.tid++) {
        tid = status.tid;
        if (devctl(fd, DCMD_PROC_TIDSTATUS, &status, sizeof(status), 0) != EOK)
            break;
        for (; tid < status.tid; tid++)
            names[tid - 1] = strdup("nonexistent");
        if (status.tid <= max)
            names[status.tid - 1] = get_tls_name(fd, &status);
    }
    status.tid--;
    close(fd);
    return status.tid;
}
