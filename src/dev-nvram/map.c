#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/syspage.h>
#include "dev-nvram.h"

#define SOURCE_FILE "d:/JFelleisen/p4/qnx/hb/Dev/dev-nvram/Trunk/src/dev-nvram.c"

#define FATAL_ERRNO(line)                                                                                            \
    do {                                                                                                             \
        TRACE_ERROR("%s (%s:%d)", strerror(errno), SOURCE_FILE, line);                                               \
        exit(1);                                                                                                     \
    } while (0)

static uint64_t nvram_end = 0;
static uint64_t nvram_start = 0;
static int initialized = 0;

static inline void add_path(char *path)
{
    nvram_t *nvram = nvram_list;

    if (path == NULL) {
        TRACE_ERROR("NULL pointer argument given");
        exit(1);
    }
    if (nvram == NULL) {
        if ((nvram = malloc(sizeof(*nvram))) == NULL)
            FATAL_ERRNO(167);
        nvram->path = NULL;
        nvram->next = NULL;
        nvram_list = nvram;
    } else {
        while (nvram->next != NULL)
            nvram = nvram->next;
        if ((nvram->next = malloc(sizeof(*nvram))) == NULL)
            FATAL_ERRNO(179);
        nvram = nvram->next;
        nvram->next = NULL;
    }
    if ((nvram->path = malloc(strlen(path) + 1)) == NULL)
        FATAL_ERRNO(188);
    strcpy(nvram->path, path);
}

int map_nvram(char *name, uint64_t size, int global)
{
    char *strings = SYSPAGE_ENTRY(strings)->data;
    struct asinfo_entry *as = SYSPAGE_ENTRY(asinfo);
    char buf[100];
    uint64_t page;
    unsigned num;
    char *path;
    int fd;
    int flags;
    int ret = -1;

    if (name == NULL) {
        TRACE_ERROR("mapNvram: no name given");
        return -1;
    }
    if (!initialized) {
        initialized = 1;
        nvram_start = 0;
        for (num = _syspage_ptr->asinfo.entry_size / sizeof(*as); num > 0; num--) {
            strcpy(buf, strings + as->name);
            if (strcmp(buf, "nvram") == 0) {
                nvram_start = as->start;
                nvram_end = as->end;
                TRACE_DEBUG("nvram start 0x%llx end 0x%llx", nvram_start, nvram_end);
                break;
            }
            as++;
        }
    }
    if (nvram_start == 0) {
        TRACE_ERROR("'nvram' entry could not be found in syspage");
        return -1;
    }
    page = guard_size;
    if (nvram_start % page != 0)
        nvram_start = nvram_start + page - nvram_start % page;
    if (size % page != 0) {
        size = size + page - size % page;
        TRACE_WARNING("size needs to be a multiple of page size adjust it to %dk", size >> 10);
    }
    path = malloc(strlen(device_dir) + strlen(name) + 2);
    if (path == NULL) {
        TRACE_ERROR("could not allocate memory for pathname '%s'", name);
        free(path);
        return -1;
    }
    sprintf(path, "%s/%s", device_dir, name);
    if (nvram_start + size - 1 > nvram_end) {
        TRACE_ERROR("adding '%s' exceeds nvram area", path);
        free(path);
        return -1;
    }
    if ((fd = shm_open(path, O_RDWR | O_CREAT, 0777)) == -1) {
        TRACE_ERROR("creating the shared memory object '%s': %s", path, strerror(errno));
        free(path);
        return -1;
    }
    TRACE_NOTICE("map '%s' to 0x%llx-0x%llx", path, nvram_start, nvram_start + size - 1);
    flags = global ? SHMCTL_PHYS | SHMCTL_GLOBAL : SHMCTL_PHYS;
    if (shm_ctl(fd, flags, nvram_start, size) == -1) {
        TRACE_ERROR("shm_ctl failed: %s", strerror(errno));
        close(fd);
        free(path);
        return -1;
    }
    nvram_start += size;
    add_path(path);
    free(path);
    return 0;
}

char *area_tokens[] = { "name", "size", "global", NULL };
