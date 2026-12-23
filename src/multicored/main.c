#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "buffer_ocb.h"
#include "conn.h"
#include "file_watch.h"
#include "inode_pool.h"
#include "mc_log.h"
#include "starter.h"

typedef struct sloop {
    int f0[82];
    unsigned int (*timeout)(mc_config_t *config, unsigned int now);
} sloop_t;

extern sloop_t *main_loop __asm__("d_0806006c");
extern int mc_console_std __asm__("d_08060054");
extern pthread_mutex_t buffer_ocb_mutex __asm__("d_08060680");
extern inode_pool_t *inode_pool __asm__("d_08060688");
extern pthread_t sloop_thread __asm__("d_080606bc");
extern int mc_no_process_info __asm__("d_08060368");
extern pthread_t process_thread __asm__("d_080602a4");
extern unsigned short mc_config_flags __asm__("d_08060294");
extern int signal_last __asm__("d_080603d0");

sloop_t *sloop_init(sloop_t *loop, unsigned char max) __asm__("FUN_080560e0");
unsigned int cb_check_timeout(mc_config_t *config, unsigned int now) __asm__("FUN_0804b1e0");
mc_config_t *resmgr_ctl_init(mc_config_t *ctl, sloop_t *loop) __asm__("FUN_08053d60");
void *sources_init(unsigned int count) __asm__("FUN_08045bc0");
void parse_options(int argc, char **argv) __asm__("FUN_0804bf20");
int console_init(void) __asm__("FUN_08058460");
int console_input(const char *data) __asm__("FUN_08058600");
void console_tty_init(void) __asm__("FUN_0804b6e0");
void signals_init(void) __asm__("FUN_0804b9e0");
int signals_unblock(void) __asm__("FUN_0804bb00");
int conn_open_sockets(mc_config_t *config) __asm__("FUN_0804b360");
int resmgr_start(pthread_t *thread, pthread_attr_t *attr) __asm__("FUN_08053e60");
void resmgr_shutdown(void) __asm__("FUN_08053ee0");
void *sender_loop(void *arg) __asm__("FUN_08043a40");
void *slog_thread(void *arg) __asm__("FUN_08055320");
int console_run_file(const char *path) __asm__("FUN_08058720");
int log_thread_start(void) __asm__("FUN_08042c80");
void sysinfo_init(void) __asm__("FUN_0804d140");
void *process_loop(void *arg) __asm__("FUN_0804d2c0");
int sources_dump(void) __asm__("FUN_08046500");
int sloop_start(sloop_t *loop, int threaded) __asm__("FUN_08057580");

int main(int argc, char **argv) __asm__("FUN_08046900");

int main(int argc, char **argv)
{
    pthread_t resmgr_thread;
    pthread_attr_t resmgr_attr;
    pthread_attr_t slog_attr;
    pthread_attr_t sender_attr;
    pthread_attr_t process_attr;
    sloop_t *loop;
    int i = 0;
    int ret;

    mc_log_init(1, 1);
    loop = sloop_init(NULL, 10);
    if (loop == NULL) {
        mc_print(0, "unable to initialize loop, exit ...\n");
        exit(-1);
    }
    loop->timeout = cb_check_timeout;
    main_loop = loop;
    resmgr_ctl_init(&mc_config, loop);
    sources_init(3);
    parse_options(argc, argv);
    console_init();
    mc_config.conns[0]->multicons->channels['I'].handler = console_input;
    mc_console_std = 1;
    starter_ctl_init(&starters);
    file_watch_init();
    console_tty_init();
    signals_init();
    conn_open_sockets(&mc_config);
    pthread_mutex_init(&buffer_ocb_mutex, NULL);
    buffer_ocbs = NULL;
    inode_pool = inode_pool_init(NULL, 0x40);
    sloop_thread = pthread_self();
    if (pthread_attr_init(&resmgr_attr) != 0) {
        mc_print(0, "can't initialize resmgr, exit ...\n");
        return -1;
    }
    if (pthread_attr_init(&slog_attr) != 0) {
        mc_print(0, "can't initialize slog thread attribute, exit ...\n");
        return -1;
    }
    if (pthread_attr_init(&sender_attr) == 0) {
        pthread_attr_setdetachstate(&sender_attr, PTHREAD_CREATE_DETACHED);
        pthread_attr_setinheritsched(&sender_attr, PTHREAD_EXPLICIT_SCHED);
    }
    if (pthread_attr_init(&process_attr) == 0) {
        pthread_attr_setdetachstate(&process_attr, PTHREAD_CREATE_DETACHED);
        pthread_attr_setinheritsched(&process_attr, PTHREAD_EXPLICIT_SCHED);
    }
    if (resmgr_start(&resmgr_thread, &resmgr_attr) < 0) {
        mc_print(0, "can't initialize resmgr, exit in 3 secs ...\n");
        delay(3000);
        return -1;
    }
    if (pthread_create(&mc_config.send_thread, &sender_attr, sender_loop, &mc_config) != 0) {
        mc_print(0, "can't start senderThread, %s\n", strerror(errno));
        resmgr_shutdown();
        return -1;
    }
    ret = pthread_create((pthread_t *)&mc_config.f2c[1], &slog_attr, slog_thread, &mc_config);
    if (ret != 0) {
        mc_print(0, "last signal %d\n", signal_last);
        mc_print(0, "can't start SysinfoThread, %s\n", strerror(ret));
        return -1;
    }
    if (console_run_file("/etc/dnid.rc") < 0) {
        mc_features ^= 4;
        MC_DEBUG(1, 0x10000, "no startup file, starting minimal services\n");
    } else {
        starter_sort();
        if (mc_no_process_info != 0)
            starter_dump();
    }
    log_thread_start();
    if (loop == NULL) {
        mc_print(0, "sloop init failed, exit..\n");
        resmgr_shutdown();
        return -1;
    }
    for (i = 0; mc_config.conns[0]->desc->f4 < 0; ) {
        MC_DEBUG(1, 1, "waiting for id\n");
        delay(4);
        i++;
        if (i > 63)
            break;
    }
    if (signals_unblock() == -1) {
        resmgr_shutdown();
        exit(-1);
    }
    sysinfo_init();
    if (i <= 63) {
        i = 1;
        if (mc_features & 7) {
            for (;; i++) {
                if ((ret = pthread_create(&process_thread, &process_attr, process_loop, NULL)) == 0)
                    break;
                mc_print(0, "can't start process thread (%d try, ret %d), %s\n", i, ret, strerror(ret));
                if (ret == EINTR)
                    continue;
                resmgr_shutdown();
                if (mc_config_flags & 2)
                    delay(10);
                return -1;
            }
        }
        sources_dump();
        sloop_start(loop, 0);
        resmgr_shutdown();
        while (mc_config_flags & 2)
            delay(10);
        mc_print(0, "ended ...\n");
        return 0;
    }
    mc_print(0, "resource manager not attached, giving up.\n    EXIT\n");
    return -1;
}
