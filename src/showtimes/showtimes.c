#ifdef __USAGE
showtimes: This process shows the times needed during startup.

Usage:
   showtimes

#endif

#include <stdio.h>
#include <string.h>
#include <libgen.h>
#include <sys/neutrino.h>
#include <sys/mman.h>
#include <sys/syspage.h>

extern char *__progname;

static const char info[256] =
    "NAME=showtimes\0"
    "DATE=2005/11/28_08-44-29_UTC\0"
    "HOST=OEKAP81W\0"
    "USER=JFelleisen\0"
    "PLABEL=PL_qnx_showtimes_05481A\0"
    "QNX_VERSION=630\0"
    "QNX_LABEL=RL_qnx_os_630SP2_PSP6_EFTDK110_05464A\0"
    "GCC_VERSION=2.95.3\0"
    "CPU=sh";

static const char *info_get(const char *key)
{
    unsigned len;
    const char *p;
    const char *end;

    if (key == 0)
        return 0;
    p = info;
    end = info + sizeof(info);
    len = strlen(key);
    while (p < end && *p) {
        if (strncmp(p, key, len) == 0 && p[len] == '=')
            return p + len + 1;
        p += strlen(p) + 1;
    }
    return 0;
}

static char *info_version(char *buf, unsigned size)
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

static char *progname;

int main(int argc, char *argv[])
{
    char buf[256];
    unsigned long t8 = -(ClockCycles() >> 32);
    unsigned long tpms = (unsigned long)(SYSPAGE_ENTRY(qtime)->cycles_per_sec >> 32) / 1000;
    unsigned long *t;
    char **name = &progname;

    *name = basename(__progname);
    printf("%s: %s\n", progname, info_version(buf, sizeof(buf)));
    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
        fprintf(stderr, "Cannot get I/O privity!\n");
        return 1;
    }
    t = mmap_device_memory(0, 32, PROT_READ | PROT_NOCACHE, 0, 0xe5011fe0ULL);
    if (t == MAP_FAILED) {
        perror("mmap_device_memory failed");
        return 1;
    }
    printf("\nIPL:\n");
    printf("t[0]:%7.3fms - start FPGA config\n", (float)(0 - t[0]) / (float)tpms);
    printf("t[1]:%7.3fms - end   FPGA config\n", (float)(0 - t[1]) / (float)tpms);
    printf("t[2]:%7.3fms - start Image setup\n", (float)(0 - t[2]) / (float)tpms);
    printf("t[3]:%7.3fms - end   Image setup\n", (float)(0 - t[3]) / (float)tpms);
    printf("                 IPL exit\n");
    printf("\nStartup:\n");
    printf("t[4]:%7.3fms - Startup entry\n", (float)(0 - t[4]) / (float)tpms);
    printf("t[5]:%7.3fms - start init_system_private\n", (float)(0 - t[5]) / (float)tpms);
    printf("t[6]:%7.3fms - end   init system private\n", (float)(0 - t[6]) / (float)tpms);
    printf("t[7]:%7.3fms - Startup exit\n", (float)(0 - t[7]) / (float)tpms);
    printf("\nshowtimes:\n");
    printf("t[8]:%7.3fms - Process entry\n", (float)(0 - t8) / (float)tpms);
    printf("\n");
    return 0;
}
