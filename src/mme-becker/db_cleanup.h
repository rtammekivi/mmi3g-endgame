#include "mmeint.h"
#include <pthread.h>
#include <sys/neutrino.h>
#include <time.h>
#include <signal.h>

int mmpl_connect(void *db, const char *name);
void mmpl_disconnect(void *db);
unsigned prune_delete_chunk(void *db, unsigned max);
extern const char *mmedb;

struct db_cleanup {
    char db[0x57c];
    struct cleanup_thread {
        int pad[3];
        int chid;
        int coid;
        struct sigevent event;
        timer_t timer;
        struct itimerspec itime;
        pthread_t tid;
        int priority;
    } thread;
    int suspended;
    int state;
    char work;
    char complete;
};

extern struct db_cleanup cleanup __asm__("d_08233ca0");
#define cleanup_initialized (*(char *)0x0822bdec)
#define cleanup_priority (*(int *)0x0822bdf0)
#define cleanup_chunk (*(unsigned *)0x0822bdf4)
#define cleanup_delay (*(unsigned *)0x0822bdf8)
#define cleanup_interval (*(unsigned *)0x0822bdfc)

void *cleanup_thread(void *arg) __asm__("FUN_081bbb20");
