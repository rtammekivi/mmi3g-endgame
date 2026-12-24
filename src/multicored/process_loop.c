#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/neutrino.h>
#include <unistd.h>
#include "conn.h"
#include "mc_log.h"
#include "starter.h"

extern unsigned long long sys_start_time __asm__("d_080603f8");
extern pthread_cond_t log_cond __asm__("d_080604f0");
extern pthread_mutex_t log_mutex __asm__("d_080604f8");
extern unsigned long long sys_clock_now[3] __asm__("d_08060508");
extern unsigned long long sys_pages __asm__("d_08060528");
extern unsigned long long sys_clock_times[3] __asm__("d_08060530");
extern unsigned long long sys_free_kb __asm__("d_08060548");
extern int sys_clock_ids[3] __asm__("d_08060550");
extern unsigned int sloop_signal_time __asm__("d_080606ac");
extern int stdio_checked __asm__("d_0805fe18");
extern const char *exit_names[] __asm__("d_0805fb0c");
extern char *__progname;

unsigned long long mc_time_ns(void) __asm__("FUN_080465c0");
int source_set_thread(pthread_t thread, int source, int limit) __asm__("FUN_080464c0");
int sources_stats(unsigned int now) __asm__("FUN_08046340");
int fill_outbuff(conn_t *conn, const char *data, int size, int channel, int wait, int source) __asm__("FUN_08045f40");
int sysinfo_update_free(void) __asm__("FUN_0804d220");
void *process_loop(void *arg) __asm__("FUN_0804d2c0");

static inline int starter_respawns(starter_t *st)
{
    return (st->flags & 2) && ((st->flags & 0x808004) == 4 || (st->flags & 0x808004) == 0);
}

void *process_loop(void *arg)
{
    char buf[0x200];
    struct sched_param param;
    int n;
    int count = 0;
    unsigned int now = mc_time_ms();
    starter_t *st;
    unsigned long long time;
    double elapsed;
    double self;
    double idle;
    double load;
    conn_t *conn;
    unsigned int when;
    unsigned int next;

    n = count;
    conn = mc_config.conns[0];
    pthread_getschedparam(mc_config.f2c[0], &n, &param);
    param.sched_priority += 2;
    pthread_setschedparam(mc_config.f2c[0], 1, &param);
    source_set_thread(pthread_self(), 2, 0x200);
    pthread_mutex_lock(&log_mutex);
    mc_signals |= 0x6000;
    for (;;) {
        n = pthread_cond_wait(&log_cond, &log_mutex);
        if (n != 0) {
            mc_print(0, "process_list_check %s\n", strerror(n));
            delay(100);
            continue;
        }
        if (stdio_checked == 0) {
            if (fcntl(0, F_GETFL, count) < 0)
                mc_print(0, "fcntl stdin:%s\n", strerror(errno));
            if (fcntl(1, F_GETFL, count) < 0)
                mc_print(0, "fcntl stdout:%s\n", strerror(errno));
            if (fcntl(2, F_GETFL, count) < 0)
                mc_print(0, "fcntl stderr:%s\n", strerror(errno));
            stdio_checked++;
        }
        st = starters.first;
        now = mc_time_ms();
        count = 0;
        ClockTime_r(sys_clock_ids[0], NULL, &sys_clock_now[0]);
        ClockTime_r(sys_clock_ids[1], NULL, &sys_clock_now[1]);
        ClockTime_r(sys_clock_ids[2], NULL, &sys_clock_now[2]);
        time = mc_time_ns();
        mc_timestamp(buf, &n);
        if ((mc_features & 1) && sysinfo_update_free() == 0)
            n += snprintf(buf + n, sizeof(buf) - n, "\t%d%%\tmem used\n\t\t", 100 - (int)(sys_free_kb / sys_pages));
        elapsed = time - sys_start_time;
        self = 100.0 * (sys_clock_now[2] - sys_clock_times[2]) / elapsed;
        idle = 100.0 * (sys_clock_now[1] - sys_clock_times[1]) / elapsed;
        load = (sys_clock_now[0] - sys_clock_times[0]) * 100.0 / elapsed;
        n += snprintf(buf + n, sizeof(buf) - n, "\t% 6.2f%%\tCPU\n\t\t\t% 6.2f%%\tproc\n\t\t\t% 6.2f%%\t%s\n",
                      100.0 - idle, load - idle, self, __progname);
        sys_clock_times[0] = sys_clock_now[0];
        sys_clock_times[1] = sys_clock_now[1];
        sys_clock_times[2] = sys_clock_now[2];
        sys_start_time = time;
        if (mc_signals & 0x8000) {
            MC_DEBUG(2, 0x10, "someone died\n");
            mc_signals ^= 0x8000;
        }
        if (mc_signals & 0x1000) {
            mc_signals ^= 0x1000;
            MC_DEBUG(2, 0x10, "resmgr attach/detach event\n");
        }
        if (mc_signals & 0x2000) {
            mc_signals ^= 0x2000;
            for (; st != NULL; st = st->next) {
                if (st->exit_code != 0 || st->exit_status != 0) {
                    switch (st->exit_code) {
                    case 1:
                        if (st->flags & 0x100)
                            st->flags ^= 0x100;
                        if (st->exit_status != 0)
                            st->flags |= 0x8000;
                        st->flags |= 0x800;
                        break;
                    case 2:
                        if (st->flags & 0x100)
                            st->flags ^= 0x100;
                        st->flags |= 0x4800;
                        break;
                    case 3:
                        if (st->flags & 0x100)
                            st->flags ^= 0x100;
                        st->flags |= 0x8800;
                        break;
                    }
                    if (st->flags & 0x800) {
                        if (st->flags & 0x10) {
                            elapsed = st->exit_time - st->launch_time;
                            load = (st->cpu_time - st->start_cpu_time) * 100.0 / elapsed;
                            n += snprintf(buf + n, sizeof(buf) - n, "\t\t\t% 6.2f%%\t%s\n", load, st->argv[0]);
                            st->start_cpu_time = 0;
                            st->launch_time = 0;
                        }
                        mc_print(0, "%s pid %08d %s, status %d\n", st->argv[0], st->pid, exit_names[st->exit_code],
                                 st->exit_status);
                        if (starter_respawns(st)) {
                            when = now;
                            if (st->f30 != 0) {
                                when += st->f30;
                                st->start_time = when;
                            } else {
                                st->start_time = now;
                            }
                            count++;
                            next = starters.next_start;
                            if (next < now)
                                starters.next_start = when;
                            else if (when < next)
                                starters.next_start = when;
                        }
                    }
                    st->exit_code = 0;
                    st->exit_status = 0;
                } else if ((st->flags & 0x110) == 0x110) {
                    ClockTime_r(st->clock_id, NULL, &st->cpu_time);
                    time = mc_time_ns();
                    elapsed = time - st->launch_time;
                    load = (st->cpu_time - st->start_cpu_time) * 100.0 / elapsed;
                    n += snprintf(buf + n, sizeof(buf) - n, "\t\t\t% 6.2f%%\t%s\n", load, st->argv[0]);
                    st->start_cpu_time = st->cpu_time;
                    st->launch_time = time;
                }
            }
            if (count != 0) {
                mc_signals |= 0x4000;
                continue;
            }
        }
        if (n > 0) {
            MC_DEBUG(2, 0x4000, " - proc_list_check\n");
            fill_outbuff(conn, buf, n, conn->fcc[5], 1, 2);
        }
        if ((mc_signals & 0x4000) && starters.next_start <= now) {
            if (starter_start_pending() == 0)
                mc_signals ^= 0x4000;
        }
        sloop_signal_time = time / 1000000;
        sources_stats(sloop_signal_time);
    }
}
