/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <fcntl.h>
#include <pthread.h>
#include <sys/select.h>
#include <unistd.h>

enum { WAIT_SEC = 2 };

static int ready;
static int pfd[2];
static pthread_mutex_t mu;
static int waiting;

void avctp_idleInit(void)
{
    int fl;

    if (ready)
        return;
    if (pipe(pfd) != 0)
        return;
    fl = fcntl(pfd[0], F_GETFL, 0);
    if (fl >= 0)
        fcntl(pfd[0], F_SETFL, fl | O_NONBLOCK);
    fl = fcntl(pfd[1], F_GETFL, 0);
    if (fl >= 0)
        fcntl(pfd[1], F_SETFL, fl | O_NONBLOCK);
    pthread_mutex_init(&mu, 0);
    ready = 1;
}

int avctp_idleSignal(void)
{
    unsigned char b = 1;
    int woke = 0;

    if (!ready)
        return 0;
    pthread_mutex_lock(&mu);
    if (waiting) {
        waiting = 0;
        woke = 1;
    }
    pthread_mutex_unlock(&mu);
    if (woke)
        write(pfd[1], &b, 1);
    return woke;
}

void avctp_idleWait(void)
{
    fd_set rfds;
    struct timeval tv;
    unsigned char b[16];

    if (!ready)
        return;
    pthread_mutex_lock(&mu);
    while (read(pfd[0], b, sizeof(b)) > 0)
        ;
    waiting = 1;
    pthread_mutex_unlock(&mu);
    FD_ZERO(&rfds);
    FD_SET(pfd[0], &rfds);
    tv.tv_sec = WAIT_SEC;
    tv.tv_usec = 0;
    select(pfd[0] + 1, &rfds, 0, 0, &tv);
    pthread_mutex_lock(&mu);
    waiting = 0;
    while (read(pfd[0], b, sizeof(b)) > 0)
        ;
    pthread_mutex_unlock(&mu);
}
