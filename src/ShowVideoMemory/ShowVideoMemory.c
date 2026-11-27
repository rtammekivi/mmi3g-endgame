#include <gf.h>

int puts(const char *);
int printf(const char *, ...);

int main(int argc, char *argv[])
{
    gf_dev_info_t info;
    gf_dev_meminfo_t meminfo;
    gf_dev_t gdev;

    if (gf_dev_attach(&gdev, GF_DEVICE_INDEX(0), &info) != GF_ERR_OK) {
        puts("gf_dev_attach() failed");
        return 1;
    }
    gf_dev_get_meminfo(gdev, &meminfo);
    printf("Available memory %d from %d\n", meminfo.free_mem, meminfo.total_mem);
    return 0;
}
