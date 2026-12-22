#include <fcntl.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/stat.h>
#include <sys/syspage.h>
#include <time.h>
#include <unistd.h>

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
