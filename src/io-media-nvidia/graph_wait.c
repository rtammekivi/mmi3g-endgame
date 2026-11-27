/* asmtree-cflags: -gcc=2.95 -O2 */
struct timespec {
    long tv_sec;
    long tv_nsec;
};

int clock_gettime(int clock, struct timespec *ts);
int pthread_cond_timedwait(void *cond, void *mutex, const struct timespec *abstime);

struct graph {
    char pad[0x48];
    char mutex[8];
    char cond[8];
};

void graph_wait(struct graph *g) __asm__("FUN_080839a0");
void graph_wait(struct graph *g)
{
    struct timespec ts;
    unsigned long long ns;

    clock_gettime(0, &ts);
    ns = (long long)ts.tv_nsec + 100000000;
    ts.tv_nsec = ns % 1000000000;
    ts.tv_sec += ns / 1000000000;
    pthread_cond_timedwait(g->cond, g->mutex, &ts);
}
