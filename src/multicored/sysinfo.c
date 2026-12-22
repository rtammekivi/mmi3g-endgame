#include <alloca.h>
#include <devctl.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/procfs.h>
#include <sys/stat.h>
#include <sys/syspage.h>
#include <time.h>
#include <unistd.h>
#include "mc_log.h"

typedef struct cpu_clocks {
    unsigned long long times[3];
    unsigned long long free_mem;
    int idle0;
    int idle1;
    int self;
    int f2c;
    unsigned long long total_mem;
} cpu_clocks_t;

extern unsigned long long sys_start_time __asm__("d_080603f8");
extern int proc_fd __asm__("d_08060520");
extern unsigned long long sys_pages __asm__("d_08060528");
extern unsigned long long sys_clock_times[3] __asm__("d_08060530");
extern unsigned long long sys_free_kb __asm__("d_08060548");
extern int sys_clock_ids[3] __asm__("d_08060550");
extern unsigned long long sys_total_mem __asm__("d_08060560");
extern struct stat64 proc_stat __asm__("d_0805fdd0");

unsigned long long mc_time_ns(void) __asm__("FUN_080465c0");
unsigned long long sysinfo_total_mem(void) __asm__("FUN_0804cd40");
int sysinfo_print_cpu(void) __asm__("FUN_0804ce00");
void sysinfo_init(void) __asm__("FUN_0804d140");
int sysinfo_update_free(void) __asm__("FUN_0804d220");

unsigned long long sysinfo_total_mem(void)
{
    char *strings = SYSPAGE_ENTRY(strings)->data;
    struct asinfo_entry *as = SYSPAGE_ENTRY(asinfo);
    unsigned long long total = 0;
    unsigned int i;

    for (i = _syspage_ptr->asinfo.entry_size / sizeof(*as); i != 0; i--) {
        if (strcmp(strings + as->name, "ram") == 0)
            total += as->end - as->start + 1;
        as++;
    }
    return total;
}

int sysinfo_print_cpu(void)
{
    procfs_sysinfo info;
    char text[0x100];
    procfs_sysinfo *sys;
    struct cpuinfo_entry *cpu;
    int len = 0;
    int i;

    if (devctl(proc_fd, DCMD_PROC_SYSINFO, &info, 50, NULL) != 0) {
        MC_DEBUG(0, 0x10, "DCMD_PROC_SYSINFO failed");
        return -1;
    }
    i = info.total_size;
    sys = alloca(i);
    if (sys == NULL) {
        MC_DEBUG(0, 0x10, "alloaca in get_cpu_info()");
        return -1;
    }
    if (devctl(proc_fd, DCMD_PROC_SYSINFO, sys, i, NULL) != 0) {
        MC_DEBUG(0, 0x10, "DCMD_PROC_SYSINFO (2) failed");
        return -1;
    }
    len += snprintf(text, sizeof(text), "MACHINE:");
    switch (sys->type) {
    case SYSPAGE_X86:
        len += snprintf(text + len, sizeof(text) - len, "X86");
        break;
    case SYSPAGE_PPC:
        len += snprintf(text + len, sizeof(text) - len, "PPC");
        break;
    case SYSPAGE_MIPS:
        len += snprintf(text + len, sizeof(text) - len, "MIPS");
        break;
    case SYSPAGE_ARM:
        len += snprintf(text + len, sizeof(text) - len, "ARM");
        break;
    case SYSPAGE_SH:
        len += snprintf(text + len, sizeof(text) - len, "SH");
        break;
    default:
        len += snprintf(text + len, sizeof(text) - len, "???");
        break;
    }
    len += snprintf(text + len, sizeof(text) - len, "(%d), total MEM %lld, ", sys->num_cpu, sys_total_mem);
    cpu = (struct cpuinfo_entry *)((char *)sys + sys->cpuinfo.entry_off);
    for (i = 0; i < sys->num_cpu; cpu++) {
        i++;
        len += snprintf(text + len, sizeof(text) - len, "%d: %u %s %dMHz", i, cpu->cpu,
                        (char *)sys + sys->strings.entry_off + cpu->name, cpu->speed);
        if (cpu->flags & CPU_FLAG_FPU)
            len += snprintf(text + len, sizeof(text) - len, ", FPU");
    }
    snprintf(text + len, sizeof(text) - len, "\n");
    mc_print(0, text);
    return 0;
}

void sysinfo_init(void)
{
    sys_start_time = mc_time_ns();
    sys_clock_ids[0] = ClockId_r(1, 0);
    sys_clock_ids[1] = ClockId_r(1, 1);
    sys_clock_ids[2] = ClockId_r(getpid(), 0);
    ClockTime_r(sys_clock_ids[0], NULL, &sys_clock_times[0]);
    ClockTime_r(sys_clock_ids[1], NULL, &sys_clock_times[1]);
    ClockTime_r(sys_clock_ids[2], NULL, &sys_clock_times[2]);
    proc_fd = open("/proc", O_RDONLY);
    sys_free_kb = 0;
    sys_total_mem = sysinfo_total_mem();
    sysinfo_print_cpu();
    sys_pages = sys_total_mem / 0x19000;
}

int sysinfo_update_free(void)
{
    if (proc_fd >= 0 && fstat64(proc_fd, &proc_stat) < 0)
        return -1;
    sys_free_kb = proc_stat.st_size / 1024;
    return 0;
}
