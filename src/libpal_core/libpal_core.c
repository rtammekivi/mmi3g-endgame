#include "pal.h"
#include <mqueue.h>
#include <sys/neutrino.h>
#include <sys/select.h>
#include <sys/trace.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <termios.h>

#define QUEUE_MAGIC 0x0a0110a0
#define PAL_SIGNAL 57

typedef struct {
    int magic;
    mqd_t mq;
    int errType;
    int errCode;
} Queue;

typedef struct {
    const char *text;
    int code;
} QueueError;

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...);
char *StarRec_PAL_strchr(const char *s, int c);
void *StarRec_PAL_memset(void *ptr, int value, unsigned int size);

static QueueError queueErrors[] = {
    { "No error", 0 },
    { "Internal Error in Pal Module", 1 },
    { "The Queue does not exist", 2 },
    { "The Queue handle is not valid", 3 },
    { "One Parameter is not correct", 4 },
    { "Out of memory", 5 },
};

static int queueSpare[2] = { 0, 0 };
static int threadErrNo[256];

void internStarRec_PAL_assert(int condition)
{
}

int StarRec_PAL_kbhit(void)
{
    fd_set rfds;
    struct timeval tv;
    sigset_t set;
    fd_set *none;
    struct timeval *ptv;

    FD_ZERO(&rfds);
    FD_SET(0, &rfds);
    ptv = &tv;
    memset(ptv, 0, sizeof(*ptv));
    none = NULL;
    sigemptyset(&set);
    sigaddset(&set, PAL_SIGNAL);
    errno = 0;
    do {
        TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SIGWAITINFO, NULL, NULL, NULL);
    } while (SignalWaitinfo(&set, NULL) != -1 || errno != ETIMEDOUT);
    if (select(1, &rfds, NULL, none, ptv) == 1)
        return 1;
    return 0;
}

int StarRec_PAL_getch(void)
{
    int c;

    c = getchar();
    return c;
}

int StarRec_PAL_GetEndianess(void)
{
    return 0;
}

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size)
{
    return calloc(count, size);
}

void *internStarRec_PAL_malloc(unsigned int size)
{
    return malloc(size);
}

void *internStarRec_PAL_realloc(void *ptr, unsigned int size)
{
    return realloc(ptr, size);
}

void internStarRec_PAL_free(void *ptr)
{
    if (ptr != NULL)
        free(ptr);
}

static int isValidQueue(Queue *q)
{
    if (q == NULL)
        return -1;
    return q->magic == QUEUE_MAGIC ? 0 : -1;
}

static int queueOpen(Queue **handle, int existing, const char *name, unsigned int mode, long maxmsg, long msgsize)
{
    struct mq_attr attr;
    mqd_t mq;
    int ret = 0;
    int flags = 0;
    int err;

    if (handle == NULL || name == NULL) {
        ret = 4;
    } else {
        err = -1;
        switch (mode) {
        case 0:
            err = 0;
            flags = O_RDONLY;
            break;
        case 1:
            err = 0;
            flags = O_WRONLY;
            break;
        case 2:
            err = 0;
            flags = O_RDWR;
            break;
        }
        if (err != 0) {
            *handle = NULL;
            ret = 4;
        } else {
            if (existing == 0) {
                attr.mq_maxmsg = maxmsg;
                attr.mq_msgsize = msgsize;
                attr.mq_flags = 0;
                mq = mq_open(name, flags | O_CREAT | O_EXCL, 0777, &attr);
            } else {
                mq = mq_open(name, flags, 0777, NULL);
            }
            if (mq == -1) {
                *handle = NULL;
                ret = 1;
            } else {
                *handle = internStarRec_PAL_calloc(1, sizeof(Queue));
                if (*handle == NULL) {
                    ret = 5;
                } else {
                    (*handle)->mq = mq;
                    (*handle)->magic = QUEUE_MAGIC;
                    (*handle)->errType = 0;
                    (*handle)->errCode = 0;
                }
            }
        }
    }
    return ret;
}

static int queueAttr(Queue *q, long *value, unsigned int which)
{
    struct mq_attr attr;
    int ret = 0;

    if (isValidQueue(q) == -1) {
        ret = 3;
    } else if (value == NULL || q->mq == 0) {
        ret = 4;
        q->errType = 0;
        q->errCode = ret;
    } else if (mq_getattr(q->mq, &attr) == -1) {
        *value = 0;
        ret = 1;
        q->errType = ret;
        q->errCode = errno;
    } else {
        switch (which) {
        case 0:
            *value = attr.mq_msgsize;
            break;
        case 1:
            *value = attr.mq_maxmsg;
            break;
        case 2:
            *value = attr.mq_curmsgs;
            break;
        default:
            *value = 0;
            break;
        }
        ret = 0;
        q->errType = ret;
        q->errCode = ret;
    }
    return ret;
}

int starRec_PAL_PosixQueuesInitImplementation(void)
{
    return 0;
}

int starRec_PAL_PosixQueuesCreate(Queue **handle, const char *name, int mode, long maxmsg, long msgsize)
{
    return queueOpen(handle, 0, name, mode, maxmsg, msgsize);
}

int starRec_PAL_PosixQueuesOpen(Queue **handle, const char *name, int mode)
{
    return queueOpen(handle, 1, name, mode, 0, 0);
}

int starRec_PAL_PosixQueuesGetCurrentMessageNumber(Queue *q, long *value)
{
    return queueAttr(q, value, 2);
}

int starRec_PAL_PosixQueuesGetMaxMessageSize(Queue *q, long *value)
{
    return queueAttr(q, value, 0);
}

int starRec_PAL_PosixQueuesGetMaxQueueLength(Queue *q, long *value)
{
    return queueAttr(q, value, 1);
}

int starRec_PAL_PosixQueuesClose(Queue **handle)
{
    int ret = 0;

    if (handle == NULL || isValidQueue(*handle) == -1) {
        ret = 3;
    } else {
        if (mq_close((*handle)->mq) == -1)
            ret = 1;
        internStarRec_PAL_free(*handle);
        *handle = NULL;
    }
    return ret;
}

int starRec_PAL_PosixQueuesDestroy(const char *name)
{
    int ret = 0;

    if (mq_unlink(name) == -1 && errno != ENOENT)
        ret = 1;
    return ret;
}

int starRec_PAL_PosixQueuesGetLastError(Queue *q, char *buf, unsigned int size)
{
    QueueError *e;
    int i;

    if (q != NULL) {
        if (q->errType == 0) {
            i = 0;
            e = &queueErrors[i];
            while (e != NULL) {
                if (e->code == q->errCode) {
                    if (size < (unsigned int)StarRec_PAL_strlen(e->text)) {
                        StarRec_PAL_strcpy(buf, e->text);
                    } else {
                        StarRec_PAL_strncpy(buf, e->text, size - 1);
                        buf[size - 1] = '\0';
                    }
                    e = NULL;
                } else {
                    i++;
                    e = &queueErrors[i];
                }
            }
            return 0;
        }
        if (size < (unsigned int)StarRec_PAL_strlen(strerror(q->errCode))) {
            StarRec_PAL_strcpy(buf, strerror(q->errCode));
            return 0;
        }
        StarRec_PAL_strncpy(buf, strerror(q->errCode), size - 1);
        buf[size - 1] = '\0';
    }
    return 0;
}

int starRec_PAL_PosixQueuesSend(Queue *q, unsigned int prio, const char *msg, unsigned int len)
{
    int ret = 3;

    if (isValidQueue(q) != -1) {
        ret = mq_send(q->mq, msg, len, prio);
        if (ret == -1) {
            ret = 1;
            q->errType = ret;
            q->errCode = errno;
        } else {
            ret = 0;
            q->errType = ret;
            q->errCode = ret;
        }
    }
    return ret;
}

int starRec_PAL_PosixQueuesReceive(Queue *q, unsigned int *prio, char *buf, unsigned int len)
{
    struct mq_attr attr;
    unsigned int msgprio;
    int bad;
    int res;
    int ret = 0;

    if (isValidQueue(q) == -1) {
        ret = 3;
    } else {
        res = mq_getattr(q->mq, &attr);
        bad = attr.mq_msgsize != len || buf == NULL;
        if (bad)
            goto fail;
        if (res == -1) {
fail:
            ret = 3;
            q->errType = ret;
            q->errCode = 0;
        } else if (mq_receive(q->mq, buf, len, &msgprio) == -1) {
            ret = 1;
            q->errType = ret;
            q->errCode = errno;
            buf[0] = bad;
        } else {
            if (prio != NULL)
                *prio = msgprio;
            q->errType = ret;
            q->errCode = ret;
        }
    }
    return ret;
}

int starRec_PAL_PosixQueuesDeInitImplementation(void)
{
    return 0;
}

int palSetErrNo(int err)
{
    pthread_t tid = pthread_self();

    if (tid <= 255)
        threadErrNo[tid] = err;
}

static int palSetErrNoFrom(int ret)
{
    int err = 0;

    if (ret < 0) {
        switch (errno) {
        case 0:
            err = 0;
            break;
        case ENOENT:
            err = 2;
            break;
        case EBADF:
            err = 9;
            break;
        case ENOMEM:
            err = 12;
            break;
        case EPIPE:
            err = 32;
            break;
        default:
            err = -1;
            break;
        }
    }
    palSetErrNo(err);
}

int StarRec_PAL_getErrNo(void)
{
    pthread_t tid = pthread_self();
    int err;

    if (tid > 255)
        err = -1;
    else
        err = threadErrNo[tid];
    return err;
}

int StarRec_PAL_open(const char *name, int mode)
{
    int fd;

    if (name == NULL) {
        palSetErrNo(-1);
        fd = -1;
    } else {
        if (mode == 1)
            fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0600);
        else if (mode == 2)
            fd = open(name, O_RDWR | O_CREAT | O_TRUNC, 0600);
        else
            fd = open(name, mode);
        palSetErrNoFrom(fd);
    }
    return fd;
}

int StarRec_PAL_close(int fd)
{
    int ret = close(fd);

    palSetErrNoFrom(ret);
    return ret;
}

int StarRec_PAL_read(int fd, void *buf, unsigned int size)
{
    int ret = read(fd, buf, size);

    palSetErrNoFrom(ret);
    return ret;
}

int StarRec_PAL_write(int fd, const void *buf, unsigned int size)
{
    int ret = write(fd, buf, size);

    palSetErrNoFrom(ret);
    return ret;
}

static int palSelect(int n, fd_set *rfds, fd_set *wfds, fd_set *efds, struct timeval *tv)
{
    sigset_t set;

    sigemptyset(&set);
    sigaddset(&set, PAL_SIGNAL);
    errno = 0;
    do {
        TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SIGWAITINFO, NULL, NULL, NULL);
    } while (SignalWaitinfo(&set, NULL) != -1 || errno != ETIMEDOUT);
    return select(n, rfds, wfds, efds, tv);
}

int StarRec_PAL_select(int n, void *rfds, void *wfds, void *efds, unsigned int timeout)
{
    struct timeval tv;
    int ret = 0;

    if (timeout == 0) {
        ret = palSelect(n, rfds, wfds, efds, NULL);
    } else {
        tv.tv_sec = timeout / 1000;
        tv.tv_usec = timeout % 1000;
        ret = palSelect(n, rfds, wfds, efds, &tv);
    }
    palSetErrNoFrom(ret);
    return ret;
}

int StarRec_PAL_FdSetInit(fd_set **set)
{
    fd_set *p;
    int ret = 0;

    palSetErrNo(0);
    if (set == NULL) {
        palSetErrNo(-1);
        ret = -1;
    } else {
        *set = NULL;
        p = internStarRec_PAL_calloc(1, sizeof(fd_set));
        if (p == NULL) {
            palSetErrNo(-1);
            ret = -1;
        } else {
            *set = p;
        }
    }
    return ret;
}

int StarRec_PAL_FdSetDeInit(fd_set **set)
{
    int ret = 0;

    palSetErrNo(0);
    if (set == NULL) {
        palSetErrNo(-1);
        ret = -1;
    } else if (*set == NULL) {
        palSetErrNo(-1);
        ret = -1;
    } else {
        internStarRec_PAL_free(*set);
        *set = NULL;
    }
    return ret;
}

int StarRec_PAL_fd_set(int fd, fd_set *set)
{
    int ret = 0;

    if (fd < 0) {
        palSetErrNo(-1);
        ret = -1;
    } else if (set == NULL) {
        palSetErrNo(-1);
        ret = -1;
    } else {
        FD_SET(fd, set);
    }
    return ret;
}

int StarRec_PAL_fd_clear(int fd, fd_set *set)
{
    int ret = 0;

    if (fd < 0) {
        palSetErrNo(-1);
        ret = -1;
    } else if (set == NULL) {
        palSetErrNo(-1);
        ret = -1;
    } else {
        FD_CLR(fd, set);
    }
    return ret;
}

int StarRec_PAL_fd_isset(int fd, fd_set *set)
{
    if (fd < 0) {
        palSetErrNo(-1);
        return -1;
    }
    if (set == NULL) {
        palSetErrNo(-1);
        return -1;
    }
    return FD_ISSET(fd, set);
}

int StarRec_PAL_fd_zero(fd_set *set)
{
    int ret = 0;

    if (set == NULL) {
        palSetErrNo(-1);
        ret = -1;
    } else {
        FD_ZERO(set);
    }
    return ret;
}

int StarRec_PAL_tell(int fd)
{
    int ret = tell(fd);

    palSetErrNoFrom(ret);
    return ret;
}

static int seekWhence[] = { SEEK_SET, SEEK_CUR, SEEK_END };

int StarRec_PAL_seek(int fd, long offset, int whence)
{
    int ret = lseek(fd, offset, seekWhence[whence]);

    palSetErrNoFrom(ret);
    return ret;
}

int StarRec_PAL_eof(int fd)
{
    int ret = eof(fd);

    palSetErrNoFrom(ret);
    return ret;
}

int StarRec_PAL_SemaInit(sem_t **sema, int count)
{
    sem_t *s = NULL;

    if (sema == NULL)
        return 2;
    *sema = s;
    s = internStarRec_PAL_calloc(1, sizeof(sem_t));
    if (s == NULL)
        return 9;
    if (sem_init(s, 0, count) != 0) {
        internStarRec_PAL_free(s);
        return 5;
    }
    *sema = s;
    return 0;
}

int StarRec_PAL_SemaWait(sem_t *sema)
{
    if (sema == NULL)
        return 3;
    if (sem_wait(sema) != 0)
        return 6;
    return 0;
}

int StarRec_PAL_SemaTryWait(sem_t *sema)
{
    int ret = 3;

    if (sema != NULL) {
        int rc = sem_trywait(sema);

        ret = 0;
        if (rc != 0) {
            int e = errno;

            ret = 1;
            if (e != EAGAIN)
                ret = 6;
        }
    }
    return ret;
}

int StarRec_PAL_SemaSignal(sem_t *sema)
{
    if (sema == NULL)
        return 3;
    if (sem_post(sema) != 0)
        return 7;
    return 0;
}

int StarRec_PAL_SemaDeInit(sem_t **sema)
{
    int ret;

    if (sema == NULL)
        return 2;
    if (*sema == NULL)
        return 3;
    ret = sem_destroy(*sema);
    if (ret != 0) {
        internStarRec_PAL_free(*sema);
        *sema = NULL;
        return 8;
    }
    internStarRec_PAL_free(*sema);
    *sema = (sem_t *)ret;
    return 0;
}

int StarRec_PAL_MutexInit(Mutex **mutex)
{
    pthread_mutexattr_t attr;
    Mutex *m;

    if (mutex == NULL)
        return 2;
    if (pthread_mutexattr_init(&attr) != 0)
        return 9;
    if (pthread_mutexattr_setrecursive(&attr, PTHREAD_RECURSIVE_DISABLE) != 0)
        return 9;
    m = internStarRec_PAL_calloc(1, sizeof(Mutex));
    if (m == NULL)
        return 9;
    if (pthread_mutex_init(&m->mutex, &attr) != 0) {
        internStarRec_PAL_free(m);
        return 4;
    }
    *mutex = m;
    return 0;
}

int StarRec_PAL_MutexInitMemPtr(Mutex **mutex, Mutex *mem, unsigned int size)
{
    pthread_mutexattr_t attr;
    int ret = 0;

    if (mutex == NULL) {
        ret = 2;
    } else if (mem == NULL) {
        ret = 2;
    } else if (size < sizeof(Mutex)) {
        ret = 9;
    } else {
        Mutex *m = mem;

        m->external = 1;
        if (pthread_mutexattr_init(&attr) != 0
            || pthread_mutexattr_setrecursive(&attr, PTHREAD_RECURSIVE_DISABLE) != 0)
            ret = 9;
        else if (pthread_mutex_init(&m->mutex, &attr) != 0)
            ret = 4;
        *mutex = m;
    }
    return ret;
}

int StarRec_PAL_MutexWait(Mutex *mutex)
{
    int ret;

    if (mutex == NULL)
        return 3;
    ret = pthread_mutex_lock(&mutex->mutex);
    if (ret == 0)
        return 0;
    if (ret == EDEADLK)
        return 8;
    return 5;
}

int StarRec_PAL_MutexTryWait(Mutex *mutex)
{
    int ret;

    if (mutex == NULL)
        return 3;
    ret = pthread_mutex_trylock(&mutex->mutex);
    if (ret == 0)
        return 0;
    if (ret == EBUSY)
        return 1;
    return 5;
}

int StarRec_PAL_MutexSignal(Mutex *mutex)
{
    if (mutex == NULL)
        return 3;
    if (pthread_mutex_unlock(&mutex->mutex) != 0)
        return 6;
    return 0;
}

int StarRec_PAL_MutexDeInit(Mutex **mutex)
{
    int ret;

    if (mutex == NULL)
        return 2;
    if (*mutex == NULL)
        return 3;
    ret = pthread_mutex_destroy(&(*mutex)->mutex);
    switch (ret) {
    case EBUSY:
    case EINVAL:
        return 7;
    default:
        if (!(*mutex)->external)
            internStarRec_PAL_free(*mutex);
        *mutex = NULL;
        return 7;
    case 0:
        if (!(*mutex)->external)
            internStarRec_PAL_free(*mutex);
        *mutex = (Mutex *)ret;
        return 0;
    }
}

static int palSelectTimeout(int n, fd_set *rfds, fd_set *wfds, fd_set *efds, struct timeval *tv)
{
    struct sigevent ev;
    sigset_t set;
    uint64_t timeout;

    memset(&ev, 0, sizeof(ev));
    ev.sigev_notify = SIGEV_UNBLOCK;
    sigemptyset(&set);
    sigaddset(&set, PAL_SIGNAL);
    errno = 0;
    do {
        timeout = 1;
        TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SIGWAITINFO, &ev, &timeout, NULL);
    } while (SignalWaitinfo(&set, NULL) != -1 || errno != ETIMEDOUT);
    return select(n, rfds, wfds, efds, tv);
}

int StarRec_PAL_SerialPortOpen(int **handle, int port, unsigned int baud, unsigned int dataBits,
                               unsigned int parity, unsigned int stopBits, unsigned int flow)
{
    char num[12];
    char path[32];
    struct termios tio;
    speed_t speed;
    int *p;
    int fd;
    int ret = 0;

    if (handle == NULL) {
        ret = 1;
    } else if (baud > 15) {
        ret = 2;
    } else if (dataBits > 1) {
        ret = 2;
    } else if (parity > 2) {
        ret = 2;
    } else if (stopBits > 1) {
        ret = 2;
    } else if (flow > 2) {
        ret = 2;
    } else if (StarRec_PAL_sprintf(num, "%i", port + 1) == 0) {
        ret = 2;
    } else {
        StarRec_PAL_strcpy(path, "/dev/serfpga");
        StarRec_PAL_strcat(path, num);
        fd = open(path, O_RDWR | O_NOCTTY);
        if (fd == -1) {
            ret = 6;
        } else {
            switch (baud) {
            case 0: speed = 110; break;
            case 1: speed = 300; break;
            case 2: speed = 600; break;
            case 3: speed = 1200; break;
            case 4: speed = 2400; break;
            case 5: speed = 4800; break;
            case 6: speed = 9600; break;
            case 7: speed = 14400; break;
            case 8: speed = 19200; break;
            case 9: speed = 38400; break;
            case 10: speed = 56000; break;
            case 11: speed = 57600; break;
            case 12: speed = 115200; break;
            case 13: speed = 230400; break;
            case 14: speed = 460800; break;
            case 15: speed = 921600; break;
            }
            if (tcgetattr(fd, &tio) == -1) {
                close(fd);
                ret = 6;
            } else {
                cfsetospeed(&tio, speed);
                cfsetispeed(&tio, speed);
                if (dataBits == 0)
                    tio.c_cflag = (tio.c_cflag & ~CSIZE) | CS7;
                else
                    tio.c_cflag |= CS8;
                if (parity == 0) {
                    tio.c_iflag &= ~INPCK;
                    tio.c_cflag &= ~PARENB;
                } else if (parity == 1) {
                    tio.c_iflag |= INPCK;
                    tio.c_cflag |= PARENB | PARODD;
                } else {
                    tio.c_iflag |= INPCK;
                    tio.c_cflag |= PARENB;
                    tio.c_cflag &= ~PARODD;
                }
                if (stopBits == 0)
                    tio.c_cflag &= ~CSTOPB;
                else
                    tio.c_cflag |= CSTOPB;
                if (flow == 0) {
                    tio.c_iflag &= ~(IXON | IXOFF);
                    tio.c_cflag &= ~(IHFLOW | OHFLOW);
                } else if (flow == 1) {
                    tio.c_iflag |= IXON | IXOFF;
                    tio.c_cflag &= ~(IHFLOW | OHFLOW);
                } else {
                    tio.c_iflag &= ~(IXON | IXOFF);
                    tio.c_cflag |= IHFLOW | OHFLOW;
                }
                tio.c_lflag &= ~(ICANON | ECHO | ECHONL | ISIG | IEXTEN | 0x100);
                tio.c_iflag &= ~(INLCR | IGNCR | ICRNL);
                tio.c_iflag |= IGNBRK;
                if (tcsetattr(fd, TCSANOW, &tio) == -1) {
                    close(fd);
                    ret = 6;
                } else if (tcgetattr(fd, &tio) == -1) {
                    close(fd);
                    ret = 6;
                } else {
                    *handle = NULL;
                    p = internStarRec_PAL_calloc(1, sizeof(int));
                    if (p == NULL) {
                        close(fd);
                        ret = 3;
                    } else {
                        *p = fd;
                        *handle = p;
                    }
                }
            }
        }
    }
    return ret;
}

int StarRec_PAL_SerialPortSetBitRate(int *handle, unsigned int baud)
{
    struct termios tio;
    speed_t speed;

    if (handle == NULL)
        return 1;
    if (baud > 15)
        return 2;
    if (tcgetattr(*handle, &tio) == -1)
        return 6;
    switch (baud) {
    case 0: speed = 110; break;
    case 1: speed = 300; break;
    case 2: speed = 600; break;
    case 3: speed = 1200; break;
    case 4: speed = 2400; break;
    case 5: speed = 4800; break;
    case 6: speed = 9600; break;
    case 7: speed = 14400; break;
    case 8: speed = 19200; break;
    case 9: speed = 38400; break;
    case 10: speed = 56000; break;
    case 11: speed = 57600; break;
    case 12: speed = 115200; break;
    case 13: speed = 230400; break;
    case 14: speed = 460800; break;
    case 15: speed = 921600; break;
    }
    cfsetospeed(&tio, speed);
    cfsetispeed(&tio, speed);
    if (tcsetattr(*handle, TCSANOW, &tio) == -1)
        return 6;
    if (tcgetattr(*handle, &tio) == -1)
        return 6;
    if (speed == cfgetispeed(&tio) && speed == cfgetospeed(&tio))
        return 0;
    return 6;
}

int StarRec_PAL_SerialPortRead(int *handle, void *buf, int size, int *nread)
{
    int n;
    int ret = 0;

    if (handle == NULL) {
        ret = 1;
    } else if (buf == NULL) {
        ret = 2;
    } else if (size <= 0) {
        ret = 2;
    } else if (nread == NULL) {
        ret = 2;
    } else {
        n = read(*handle, buf, size);
        *nread = n;
        if (n == -1) {
            *nread = 0;
            if (errno == EINTR)
                ret = 4;
            else
                ret = 6;
        }
    }
    return ret;
}

int StarRec_PAL_SerialPortReadTO(int *handle, void *buf, int size, int *nread, int timeout)
{
    fd_set rfds;
    struct timeval tv;
    int n;

    if (handle == NULL)
        return 1;
    if (buf == NULL)
        return 2;
    if (size <= 0)
        return 2;
    if (nread == NULL)
        return 2;
    memset(&rfds, 0, sizeof(rfds));
    FD_SET(*handle, &rfds);
    tv.tv_sec = timeout / 1000;
    tv.tv_usec = (timeout * 1000) % 1000000;
    if (timeout <= 0)
        n = palSelectTimeout(*handle + 1, &rfds, NULL, NULL, &tv);
    else
        n = select(*handle + 1, &rfds, NULL, NULL, &tv);
    switch (n) {
    case -1:
        *nread = 0;
        return 6;
    case 0:
        *nread = n;
        return 0;
    default:
        if (FD_ISSET(*handle, &rfds)) {
            n = read(*handle, buf, size);
            *nread = n;
            if (n != -1)
                return 0;
            *nread = 0;
            if (errno == EINTR)
                return 4;
            return 6;
        }
        *nread = 0;
        return 0;
    }
}

int StarRec_PAL_SerialPortWrite(int *handle, const void *buf, int size, int *written)
{
    int n;
    int ret = 0;

    if (handle == NULL) {
        ret = 1;
    } else if (buf == NULL) {
        ret = 2;
    } else if (size <= 0) {
        ret = 2;
    } else if (written == NULL) {
        ret = 2;
    } else {
        n = write(*handle, buf, size);
        *written = n;
        if (n == -1)
            ret = 6;
    }
    return ret;
}

int StarRec_PAL_SerialPortClose(int **handle)
{
    int ret;

    if (handle != NULL && *handle != NULL) {
        ret = close(**handle);
        if (ret == 0) {
            internStarRec_PAL_free(*handle);
            *handle = (int *)ret;
        }
    }
    return 0;
}

typedef struct {
    int fd;
    sem_t *sema;
    int client;
    int connected;
    int closed;
} Socket;

static int socketUsers = 0;

int StarRec_PAL_SocketInitImplementation(void)
{
    socketUsers++;
    return 0;
}

int StarRec_PAL_SocketDeInitImplementation(void)
{
    if (socketUsers > 0) {
        socketUsers--;
        return 0;
    }
    return 7;
}

int StarRec_PAL_SocketCreateServer(Socket **handle, unsigned short port)
{
    struct sockaddr_in addr;
    int opt = 1;
    Socket *s;
    int ret = 0;

    if (handle == NULL) {
        ret = 3;
    } else if (socketUsers <= 0) {
        ret = 7;
    } else {
        *handle = NULL;
        s = internStarRec_PAL_calloc(1, sizeof(Socket));
        if (s == NULL || StarRec_PAL_SemaInit(&s->sema, 1) != 0) {
            ret = 9;
        } else {
            signal(SIGPIPE, SIG_IGN);
            s->fd = -1;
            s->client = 0;
            s->connected = 0;
            s->closed = 0;
            s->fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if (s->fd == -1) {
                ret = 9;
            } else if (setsockopt(s->fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) != 0) {
                ret = 9;
            } else {
                StarRec_PAL_memset(&addr, 0, sizeof(addr));
                addr.sin_family = AF_INET;
                addr.sin_addr.s_addr = INADDR_ANY;
                addr.sin_port = htons(port);
                if (bind(s->fd, (struct sockaddr *)&addr, sizeof(addr)) != 0)
                    ret = 9;
            }
        }
        if (ret != 0 && s != NULL) {
            if (s->fd != -1 && close(s->fd) == 0)
                ret = 9;
            if (s->fd != -1 && close(s->fd) == 0)
                ret = 9;
            if (s->sema != NULL && StarRec_PAL_SemaDeInit(&s->sema) != 0)
                ret = 9;
            internStarRec_PAL_free(s);
        } else {
            *handle = s;
        }
    }
    return ret;
}

int StarRec_PAL_SocketAcceptConnection(Socket *server, Socket **handle)
{
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    Socket *s;
    int ret = 0;

    if (server == NULL) {
        ret = 1;
    } else if (handle == NULL) {
        ret = 3;
    } else if (socketUsers <= 0) {
        ret = 7;
    } else if (server->client != 0) {
        ret = 6;
    } else if (listen(server->fd, 5) != 0 || StarRec_PAL_SemaWait(server->sema) != 0) {
        ret = 9;
    } else {
        *handle = NULL;
        s = internStarRec_PAL_calloc(1, sizeof(Socket));
        if (s == NULL) {
            ret = 9;
        } else {
            s->fd = -1;
            s->connected = 0;
            s->fd = accept(server->fd, (struct sockaddr *)&addr, &len);
            if (s->fd == -1) {
                switch (errno) {
                case EAGAIN:
                    ret = 7;
                    break;
                case EBADF:
                    ret = 1;
                    break;
                case 253:
                    ret = 4;
                    break;
                default:
                    ret = 9;
                    break;
                }
            } else if (StarRec_PAL_SemaInit(&s->sema, 1) != 0) {
                ret = 9;
            }
        }
        if (StarRec_PAL_SemaSignal(server->sema) != 0)
            ret = 9;
        if (ret != 0 && s != NULL) {
            if (s->fd != -1 && close(s->fd) != 0)
                ret = 9;
            if (s->sema != NULL && StarRec_PAL_SemaDeInit(&s->sema) != 0)
                ret = 9;
            internStarRec_PAL_free(s);
        } else {
            if (s != NULL)
                s->connected = 1;
            *handle = s;
        }
    }
    return ret;
}

int StarRec_PAL_SocketCreateClient(Socket **handle)
{
    int opt = 1;
    Socket *s;
    int ret = 0;

    if (handle == NULL) {
        ret = 3;
    } else if (socketUsers <= 0) {
        ret = 7;
    } else {
        *handle = NULL;
        s = internStarRec_PAL_calloc(1, sizeof(Socket));
        if (s == NULL || StarRec_PAL_SemaInit(&s->sema, 1) != 0) {
            ret = 9;
        } else {
            signal(SIGPIPE, SIG_IGN);
            s->client = 1;
            s->connected = 0;
            s->closed = 0;
            s->fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if (s->fd == -1)
                ret = 9;
            else if (setsockopt(s->fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) != 0)
                ret = 9;
        }
        if (ret != 0 && s != NULL) {
            if (s->fd != -1 && close(s->fd) == 0)
                ret = 9;
            if (s->sema != NULL && StarRec_PAL_SemaDeInit(&s->sema) != 0)
                ret = 9;
            internStarRec_PAL_free(s);
        } else {
            *handle = s;
        }
    }
    return ret;
}

int StarRec_PAL_SocketConnect(Socket *s, const char *host, unsigned short port)
{
    struct sockaddr_in addr;
    struct hostent he;
    char buf[256];
    struct hostent *hp = NULL;
    int herr = 0;
    int ret = 0;

    if (s == NULL) {
        ret = 3;
    } else if (host == NULL) {
        ret = 3;
    } else if (socketUsers <= 0) {
        ret = 7;
    } else if (s->client != 1) {
        ret = 6;
    } else if (StarRec_PAL_SemaWait(s->sema) != 0) {
        ret = 9;
    } else {
        addr.sin_addr.s_addr = inet_addr(host);
        if (addr.sin_addr.s_addr == 0) {
            ret = 2;
        } else if (addr.sin_addr.s_addr == INADDR_NONE) {
            hp = gethostbyname_r(host, &he, buf, sizeof(buf), &herr);
            if (hp != NULL)
                StarRec_PAL_memcpy(&addr.sin_addr, hp->h_addr_list[0], hp->h_length);
            else
                ret = 2;
        }
        if (ret == 0) {
            addr.sin_port = htons(port);
            addr.sin_family = AF_INET;
            addr.sin_len = sizeof(addr);
            if (connect(s->fd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
                switch (errno) {
                case EBADF:
                    ret = 1;
                    break;
                case ETIMEDOUT:
                case 248:
                case 249:
                    ret = 8;
                    break;
                case 261:
                    ret = 8;
                    break;
                default:
                    ret = 9;
                    break;
                }
            } else if (s->closed == 1) {
                ret = 4;
            } else {
                s->connected = 1;
            }
        }
        if (StarRec_PAL_SemaSignal(s->sema) != 0)
            ret = 9;
    }
    return ret;
}

int StarRec_PAL_SocketClose(Socket **handle)
{
    int ret = 0;

    if (handle == NULL) {
        ret = 3;
    } else if (*handle == NULL) {
        ret = 1;
    } else if (socketUsers <= 0) {
        ret = 7;
    } else {
        (*handle)->closed = 1;
        if (shutdown((*handle)->fd, SHUT_RDWR) != 0) {
            switch (errno) {
            case 257:
                break;
            case EBADF:
                ret = 1;
                break;
            default:
                ret = 9;
                break;
            }
        }
        if (close((*handle)->fd) != 0) {
            if (errno == EBADF)
                ret = 1;
            else
                ret = 9;
        }
    }
    if (ret != 0 || handle == NULL)
        return ret;
    if (StarRec_PAL_SemaWait((*handle)->sema) != 0 || StarRec_PAL_SemaDeInit(&(*handle)->sema) != 0)
        ret = 9;
    internStarRec_PAL_free(*handle);
    *handle = NULL;
    return ret;
}

int StarRec_PAL_SocketRead(Socket *s, void *buf, int size, int *nread)
{
    int n;
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (buf == NULL) {
        ret = 3;
    } else if (nread == NULL) {
        ret = 3;
    } else if (socketUsers <= 0) {
        ret = 7;
    } else if (s->connected != 1) {
        ret = 8;
    } else {
        n = recv(s->fd, buf, size, 0);
        *nread = n;
        if (n == -1) {
            *nread = 0;
            switch (errno) {
            case EBADF:
            case 238:
                ret = 1;
                break;
            case EPIPE:
            case 257:
                ret = 0;
                break;
            default:
                ret = 9;
                break;
            }
        } else if (n == 0 && s->closed == 1) {
            ret = 5;
        }
    }
    return ret;
}

int StarRec_PAL_SocketWrite(Socket *s, const void *buf, int size, int *written)
{
    int n;
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (buf == NULL) {
        ret = 3;
    } else if (written == NULL) {
        ret = 3;
    } else if (socketUsers <= 0) {
        ret = 7;
    } else if (s->connected != 1) {
        ret = 8;
    } else {
        n = send(s->fd, buf, size, 0);
        *written = n;
        if (n == -1) {
            *written = 0;
            switch (errno) {
            case EBADF:
            case 238:
                ret = 1;
                break;
            case EPIPE:
            case 257:
                ret = 8;
                break;
            default:
                ret = 9;
                break;
            }
        }
    }
    return ret;
}

typedef struct {
    FILE *fp;
    FILE *crc;
    char path[512];
    char crcPath[516];
    char mode[8];
} PalFile;

static PalFile palStdin;
static PalFile palStdout;
static PalFile palStderr;

static int crcFileSum(PalFile *f, unsigned int *crc)
{
    unsigned char buf[256];
    int n;

    if (f == NULL)
        return -1;
    if (f->path == NULL)
        return -1;
    if (crc == NULL)
        return -1;
    f->fp = fopen(f->path, "rb");
    if (f->fp == NULL)
        return -1;
    *crc = 0;
    for (;;) {
        n = fread(buf, 1, sizeof(buf), f->fp);
        if (n == 0)
            break;
        *crc = StarRec_Crc32Update(*crc, buf, n);
    }
    if (fclose(f->fp) != 0)
        return -1;
    return 0;
}

static int crcFileWrite(PalFile *f)
{
    unsigned int crc;

    if (f == NULL)
        return -1;
    if (f->crcPath == NULL)
        return -1;
    f->crc = fopen(f->crcPath, "wb");
    if (f->crc == NULL)
        return -1;
    if (crcFileSum(f, &crc) != 0)
        return -1;
    if (fwrite(&crc, sizeof(crc), 1, f->crc) != 1)
        return -1;
    if (fclose(f->crc) != 0)
        return -1;
    return 0;
}

static __inline__ int crcFileCheck(PalFile *f)
{
    unsigned int stored = 0;
    unsigned int sum = 0;

    if (f->crcPath == NULL)
        return -1;
    f->crc = fopen(f->crcPath, "rb");
    if (f->crc == NULL)
        return 0;
    if (fread(&stored, sizeof(stored), 1, f->crc) != 1)
        return -1;
    if (fclose(f->crc) != 0)
        return -1;
    if (crcFileSum(f, &sum) != 0)
        return -1;
    if (stored != sum)
        return -1;
    return 0;
}

static __inline__ int crcFileCreate(PalFile *f)
{
    if (f == NULL)
        return -1;
    if (f->crcPath == NULL)
        return -1;
    f->crc = fopen(f->crcPath, "wb");
    if (f->crc == NULL)
        return -1;
    fflush(f->crc);
    if (fclose(f->crc) != 0)
        return -1;
    return 0;
}

PalFile *StarRec_PAL_fopen(const char *name, const char *mode)
{
    char m[8];
    int i = 0;
    PalFile *f;
    const char *p;
    char *c;
    char *a;
    char *w;
    char *r;
    char *plus;

    if (name == NULL)
        return NULL;
    if (mode == NULL)
        return NULL;
    if (StarRec_PAL_strlen(name) > 511)
        return NULL;
    if (StarRec_PAL_strlen(mode) > 7)
        return NULL;
    f = internStarRec_PAL_calloc(1, sizeof(PalFile));
    if (f == NULL)
        return NULL;
    if (StarRec_PAL_strcpy(f->path, name) == NULL) {
        internStarRec_PAL_free(f);
        return NULL;
    }
    if (StarRec_PAL_strcpy(f->crcPath, name) == NULL) {
        internStarRec_PAL_free(f);
        return NULL;
    }
    if (StarRec_PAL_strcat(f->crcPath, ".crc") == NULL) {
        internStarRec_PAL_free(f);
        return NULL;
    }
    if (StarRec_PAL_strcpy(f->mode, mode) == NULL) {
        internStarRec_PAL_free(f);
        return NULL;
    }
    c = strchr(mode, 'c');
    a = strchr(mode, 'a');
    w = strchr(mode, 'w');
    r = strchr(mode, 'r');
    plus = strchr(mode, '+');
    if (c != NULL && (r != NULL || a != NULL) && crcFileCheck(f) != 0) {
        internStarRec_PAL_free(f);
        return NULL;
    }
    if (c != NULL && (w != NULL || a != NULL || plus != NULL) && crcFileCreate(f) != 0) {
        internStarRec_PAL_free(f);
        return NULL;
    }
    for (p = mode; *p != '\0'; p++) {
        if (*p != 'c')
            m[i++] = *p;
    }
    m[i] = '\0';
    f->fp = fopen(name, m);
    if (f->fp == NULL) {
        internStarRec_PAL_free(f);
        return NULL;
    }
    return f;
}

int StarRec_PAL_fclose(PalFile *f)
{
    char *c;
    char *a;
    char *w;
    char *plus;

    if (f == NULL)
        return -1;
    if (f->mode == NULL)
        return -1;
    if (f->fp == NULL)
        return -1;
    if (fclose(f->fp) != 0)
        return -1;
    c = strchr(f->mode, 'c');
    a = strchr(f->mode, 'a');
    w = strchr(f->mode, 'w');
    plus = strchr(f->mode, '+');
    if (c != NULL && (w != NULL || a != NULL || plus != NULL) && crcFileWrite(f) != 0)
        return -1;
    internStarRec_PAL_free(f);
    return 0;
}

static int fseekWhence[] = { SEEK_SET, SEEK_CUR, SEEK_END };

int StarRec_PAL_fseek(PalFile *f, long offset, int whence)
{
    if (f == NULL)
        return -1;
    if (f->fp == NULL)
        return -1;
    return fseek(f->fp, offset, fseekWhence[whence]);
}

long StarRec_PAL_ftell(PalFile *f)
{
    if (f == NULL)
        return -1;
    if (f->fp == NULL)
        return -1;
    return ftell(f->fp);
}

size_t StarRec_PAL_fread(void *buf, size_t size, size_t n, PalFile *f)
{
    if (buf == NULL)
        return 0;
    if (f == NULL)
        return 0;
    if (f->fp == NULL)
        return 0;
    return fread(buf, size, n, f->fp);
}

size_t StarRec_PAL_fwrite(const void *buf, size_t size, size_t n, PalFile *f)
{
    if (buf == NULL)
        return 0;
    if (f == NULL)
        return 0;
    if (f->fp == NULL)
        return 0;
    return fwrite(buf, size, n, f->fp);
}

int StarRec_PAL_feof(PalFile *f)
{
    if (f == NULL)
        return 1;
    if (f->fp == NULL)
        return 1;
    return feof(f->fp);
}

int StarRec_PAL_ferror(PalFile *f)
{
    if (f == NULL)
        return 1;
    if (f->fp == NULL)
        return 1;
    return ferror(f->fp);
}

int StarRec_PAL_fgetc(PalFile *f)
{
    int c;

    if (f == NULL)
        return -1;
    if (f->fp == NULL)
        return -1;
    c = fgetc(f->fp);
    if (c == EOF)
        return -1;
    return c;
}

int StarRec_PAL_fputc(int ch, PalFile *f)
{
    int c;

    if (f == NULL)
        return -1;
    if (f->fp == NULL)
        return -1;
    c = fputc(ch, f->fp);
    if (c == EOF)
        return -1;
    return c;
}

char *StarRec_PAL_fgets(char *buf, int size, PalFile *f)
{
    if (buf == NULL)
        return NULL;
    if (f == NULL)
        return NULL;
    if (f->fp == NULL)
        return NULL;
    return fgets(buf, size, f->fp);
}

int StarRec_PAL_fflush(PalFile *f)
{
    int c;

    if (f == NULL)
        return -1;
    if (f->fp == NULL)
        return -1;
    c = fflush(f->fp);
    if (c == EOF)
        return -1;
    return c;
}

int StarRec_PAL_remove(const char *name)
{
    char crc[516];
    int ret = 0;

    if (name == NULL) {
        ret = 1;
    } else if (StarRec_PAL_strlen(name) > 511) {
        ret = 2;
    } else if (StarRec_PAL_strcpy(crc, name) == NULL || StarRec_PAL_strcat(crc, ".crc") == NULL) {
        ret = 5;
    } else if (remove(crc) != 0) {
        switch (errno) {
        case ENOENT:
        case ENXIO:
        case EINVAL:
            ret = 0;
            break;
        case EBUSY:
            ret = 3;
            break;
        default:
            ret = 5;
            break;
        }
    }
    if (ret == 0 && name != NULL && remove(name) != 0) {
        switch (errno) {
        case ENOENT:
        case ENXIO:
        case EINVAL:
            ret = 4;
            break;
        case EBUSY:
            ret = 3;
            break;
        default:
            ret = 5;
            break;
        }
    }
    return ret;
}

int StarRec_PAL_rename(const char *from, const char *to)
{
    char crcFrom[516];
    char crcTo[516];
    int ret = 0;

    if (from == NULL) {
        ret = 1;
    } else if (to == NULL) {
        ret = 1;
    } else if (StarRec_PAL_strlen(from) > 511) {
        ret = 2;
    } else if (StarRec_PAL_strlen(to) > 511) {
        ret = 2;
    } else if (StarRec_PAL_strcpy(crcFrom, from) == NULL) {
        ret = 5;
    } else if (StarRec_PAL_strcat(crcFrom, ".crc") == NULL) {
        ret = 5;
    } else if (StarRec_PAL_strcpy(crcTo, to) == NULL) {
        ret = 5;
    } else if (StarRec_PAL_strcat(crcTo, ".crc") == NULL) {
        ret = 5;
    } else if (rename(crcFrom, crcTo) != 0) {
        switch (errno) {
        case ENOENT:
            ret = 0;
            break;
        case EACCES:
            ret = 3;
            break;
        default:
            ret = 5;
            break;
        }
    }
    if (ret == 0 && from != NULL && to != NULL && rename(from, to) != 0) {
        switch (errno) {
        case ENOENT:
            ret = 4;
            break;
        case EACCES:
            ret = 3;
            break;
        default:
            ret = 5;
            break;
        }
    }
    return ret;
}

int StarRec_PAL_printf(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    return vprintf(fmt, ap);
}

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...)
{
    va_list ap;

    if (buf == NULL)
        return -1;
    va_start(ap, fmt);
    return vsprintf(buf, fmt, ap);
}

int StarRec_PAL_fprintf(PalFile *f, const char *fmt, ...)
{
    va_list ap;

    if (f == NULL)
        return -1;
    va_start(ap, fmt);
    return vfprintf(f->fp, fmt, ap);
}

int StarRec_PAL_vsprintf(char *buf, const char *fmt, va_list ap)
{
    if (buf == NULL)
        return -1;
    if (fmt == NULL)
        return -1;
    return vsprintf(buf, fmt, ap);
}

int StarRec_PAL_vfprintf(PalFile *f, const char *fmt, va_list ap)
{
    if (f == NULL)
        return -1;
    if (f->fp == NULL)
        return -1;
    if (fmt == NULL)
        return -1;
    return vfprintf(f->fp, fmt, ap);
}

PalFile *internStarRec_PAL_stdin(void)
{
    palStdin.fp = stdin;
    return &palStdin;
}

PalFile *internStarRec_PAL_stdout(void)
{
    palStdout.fp = stdout;
    return &palStdout;
}

PalFile *internStarRec_PAL_stderr(void)
{
    palStderr.fp = stderr;
    return &palStderr;
}

int StarRec_PAL_sscanf(const char *str, const char *fmt, ...)
{
    va_list ap;
    void *arg[20];
    const char *p;
    int n = 0;
    int i;

    if (str == NULL)
        return -1;
    p = fmt;
    while (p != NULL) {
        p = StarRec_PAL_strchr(p, '%');
        if (p != NULL) {
            n++;
            p++;
        }
    }
    va_start(ap, fmt);
    for (i = 0; i < 20; i++)
        arg[i] = va_arg(ap, void *);
    return sscanf(str, fmt, arg[0], arg[1], arg[2], arg[3], arg[4], arg[5], arg[6], arg[7], arg[8], arg[9],
                  arg[10], arg[11], arg[12], arg[13], arg[14], arg[15], arg[16], arg[17], arg[18], arg[19]);
}

int StarRec_PAL_createCrcFile(const char *name)
{
    PalFile *f;

    if (name == NULL)
        return -1;
    if (StarRec_PAL_strlen(name) > 511)
        return -1;
    f = internStarRec_PAL_calloc(1, sizeof(PalFile));
    if (f == NULL)
        return -1;
    if (StarRec_PAL_strcpy(f->path, name) == NULL) {
        internStarRec_PAL_free(f);
        return -1;
    }
    if (StarRec_PAL_strcpy(f->crcPath, name) == NULL) {
        internStarRec_PAL_free(f);
        return -1;
    }
    if (StarRec_PAL_strcat(f->crcPath, ".crc") == NULL) {
        internStarRec_PAL_free(f);
        return -1;
    }
    if (crcFileWrite(f) != 0) {
        internStarRec_PAL_free(f);
        return -1;
    }
    internStarRec_PAL_free(f);
    return 0;
}

char *StarRec_PAL_getenv(const char *name)
{
    if (name == NULL)
        return NULL;
    return getenv(name);
}

int StarRec_PAL_atoi32(const char *s)
{
    if (s == NULL)
        return -1;
    return atol(s);
}

double StarRec_PAL_atof(const char *s)
{
    if (s == NULL)
        return 0.0;
    return strtod(s, NULL);
}

int StarRec_PAL_rand(void)
{
    return rand();
}

void StarRec_PAL_srand(unsigned int seed)
{
    srand(seed);
}

int internStarRec_PAL_RandMaxGet(void)
{
    return RAND_MAX;
}

void StarRec_PAL_qsort(void *base, size_t n, size_t size, int (*cmp)(const void *, const void *))
{
    if (base == NULL)
        return;
    if (cmp == NULL)
        return;
    qsort(base, n, size, cmp);
}

char *StarRec_PAL_strcpy(char *dst, const char *src)
{
    if (dst == NULL)
        return NULL;
    if (src == NULL)
        return NULL;
    return strcpy(dst, src);
}

char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size)
{
    if (dst == NULL)
        return NULL;
    if (src == NULL)
        return NULL;
    return strncpy(dst, src, size);
}

char *StarRec_PAL_strcat(char *dst, const char *src)
{
    if (dst == NULL)
        return NULL;
    if (src == NULL)
        return NULL;
    return strcat(dst, src);
}

int StarRec_PAL_strcmp(const char *a, const char *b)
{
    if (a == NULL)
        return 0;
    if (b == NULL)
        return 0;
    return strcmp(a, b);
}

int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int size)
{
    if (a == NULL)
        return 0;
    if (b == NULL)
        return 0;
    return strncmp(a, b, size);
}

unsigned int StarRec_PAL_strlen(const char *text)
{
    if (text == NULL)
        return 0;
    return strlen(text);
}

char *StarRec_PAL_strchr(const char *s, int c)
{
    if (s == NULL)
        return NULL;
    return strchr(s, c);
}

char *StarRec_PAL_strrchr(const char *s, int c)
{
    if (s == NULL)
        return NULL;
    return strrchr(s, c);
}

unsigned int StarRec_PAL_strspn(const char *s, const char *accept)
{
    if (s == NULL)
        return 0;
    if (accept == NULL)
        return 0;
    return strspn(s, accept);
}

unsigned int StarRec_PAL_strcspn(const char *s, const char *reject)
{
    if (s == NULL)
        return 0;
    if (reject == NULL)
        return 0;
    return strcspn(s, reject);
}

char *StarRec_PAL_strstr(const char *s, const char *find)
{
    if (s == NULL)
        return NULL;
    if (find == NULL)
        return NULL;
    return strstr(s, find);
}

char *StarRec_PAL_strncat(char *dst, const char *src, unsigned int size)
{
    if (dst == NULL)
        return NULL;
    if (src == NULL)
        return NULL;
    return strncat(dst, src, size);
}

void *StarRec_PAL_memset(void *ptr, int value, unsigned int size)
{
    if (ptr == NULL)
        return NULL;
    return memset(ptr, value, size);
}

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size)
{
    if (dst == NULL)
        return NULL;
    if (src == NULL)
        return NULL;
    return memcpy(dst, src, size);
}

void *StarRec_PAL_memmove(void *dst, const void *src, unsigned int size)
{
    if (dst == NULL)
        return NULL;
    if (src == NULL)
        return NULL;
    return memmove(dst, src, size);
}

int StarRec_PAL_memcmp(const void *a, const void *b, unsigned int size)
{
    if (a == NULL)
        return 0;
    if (b == NULL)
        return 0;
    return memcmp(a, b, size);
}

static int threadCount = 0;
static pthread_mutex_t *threadMutex = NULL;
static pthread_attr_t *threadAttr = NULL;
static struct sched_param *threadParam = NULL;
static int threadBasePrio = 0;

static __inline__ int threadModuleInit(void)
{
    threadMutex = internStarRec_PAL_calloc(1, sizeof(pthread_mutex_t));
    if (threadMutex == NULL)
        return ENOMEM;
    if (pthread_mutex_init(threadMutex, NULL) != 0)
        return ENOMEM;
    threadAttr = internStarRec_PAL_calloc(1, sizeof(pthread_attr_t));
    if (threadAttr == NULL)
        return ENOMEM;
    if (pthread_attr_init(threadAttr) != 0)
        return ENOMEM;
    if (pthread_attr_setinheritsched(threadAttr, PTHREAD_EXPLICIT_SCHED) != 0)
        return ENOMEM;
    threadParam = internStarRec_PAL_calloc(1, sizeof(struct sched_param));
    if (threadParam == NULL)
        return ENOMEM;
    if (pthread_attr_getschedparam(threadAttr, threadParam) != 0)
        return ENOMEM;
    threadBasePrio = threadParam->sched_priority;
    return 0;
}

int StarRec_PAL_ThreadInit(Thread **thread, const char *name, unsigned int prio)
{
    Thread *t = NULL;

    if (thread == NULL)
        return 2;
    *thread = NULL;
    if (name == NULL)
        return 2;
    if (threadAttr == NULL && threadModuleInit() != 0)
        return 5;
    if (StarRec_PAL_strlen(name) > 128)
        return 2;
    if (prio > 6)
        return 2;
    t = internStarRec_PAL_calloc(1, sizeof(Thread));
    if (t == NULL)
        return 4;
    StarRec_PAL_strcpy(t->name, name);
    t->prio = prio;
    *thread = t;
    if (pthread_mutex_lock(threadMutex) != 0)
        return 8;
    threadCount++;
    if (pthread_mutex_unlock(threadMutex) != 0)
        return 8;
    return 0;
}

int StarRec_PAL_ThreadCreate(Thread *t, void *(*fn)(void *), void *arg)
{
    int hi = threadBasePrio + 13;
    int base = threadBasePrio;
    struct timespec budget = { 0, 4000000 };
    struct timespec period = { 0, 10000000 };

    if (t == NULL)
        return 1;
    if (fn == NULL)
        return 3;
    if (t->tid != 0)
        return 5;
    if (pthread_mutex_lock(threadMutex) != 0)
        return 8;
    if (StarRec_PAL_strcmp("sAmx_DispatchThread", t->name) == 0
        || StarRec_PAL_strcmp("DecoderWbd11_DecoderThread", t->name) == 0
        || StarRec_PAL_strcmp("DecoderANS_DecoderThread", t->name) == 0
        || StarRec_PAL_strcmp("DecoderWav_DecoderThread", t->name) == 0
        || StarRec_PAL_strncmp("prompterThread", t->name, 14) == 0
        || StarRec_PAL_strcmp("saip_SyncThread", t->name) == 0
        || StarRec_PAL_strcmp("SaopCoreThread", t->name) == 0) {
        threadParam->sched_priority = threadBasePrio + 13;
        if (pthread_attr_setschedpolicy(threadAttr, SCHED_FIFO) != 0)
            return 8;
    } else if (StarRec_PAL_strcmp("AudioIn_Thread", t->name) == 0
               || StarRec_PAL_strcmp("AudioOut_Thread", t->name) == 0) {
        threadParam->sched_priority = threadBasePrio + 15;
        if (pthread_attr_setschedpolicy(threadAttr, SCHED_FIFO) != 0)
            return 8;
    } else if (StarRec_PAL_strcmp("timerThread", t->name) == 0) {
        threadParam->sched_priority = threadBasePrio + 12;
        if (pthread_attr_setschedpolicy(threadAttr, SCHED_FIFO) != 0)
            return 8;
    } else if (StarRec_PAL_strcmp("eventThreadExecute", t->name) == 0
               || StarRec_PAL_strcmp("BSS_GAP_WorkerThread", t->name) == 0
               || StarRec_PAL_strcmp("Thread for media out", t->name) == 0
               || StarRec_PAL_strcmp("Thread for SBC decoding", t->name) == 0
               || StarRec_PAL_strcmp("Thread for PCM playing", t->name) == 0) {
        threadParam->sched_priority = threadBasePrio + 5;
        if (pthread_attr_setschedpolicy(threadAttr, SCHED_RR) != 0)
            return 8;
    } else if (StarRec_PAL_strcmp("SpeechService", t->name) == 0) {
        threadParam->sched_priority = threadBasePrio + 2;
    } else if (StarRec_PAL_strcmp("DecoderTTS_DecoderThread", t->name) == 0) {
        if (pthread_attr_setschedpolicy(threadAttr, SCHED_SPORADIC) != 0)
            return 8;
        threadParam->sched_priority = hi;
        threadParam->sched_ss_low_priority = base;
        StarRec_PAL_memcpy(&threadParam->sched_ss_init_budget, &budget, sizeof(budget));
        StarRec_PAL_memcpy(&threadParam->sched_ss_repl_period, &period, sizeof(period));
        threadParam->sched_ss_max_repl = 1000;
    } else {
        threadParam->sched_priority = threadBasePrio + t->prio - 3;
        if (pthread_attr_setschedpolicy(threadAttr, SCHED_RR) != 0)
            return 8;
    }
    if (pthread_attr_setschedparam(threadAttr, threadParam) != 0)
        return 8;
    if (pthread_create(&t->tid, threadAttr, fn, arg) != 0)
        return 5;
    if (t->tid == 0)
        return 5;
    if (pthread_mutex_unlock(threadMutex) != 0)
        return 8;
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 208, t->name);
    return 0;
}

int StarRec_PAL_ThreadWait(Thread *t, void **value)
{
    int ok = 0;

    if (t == NULL)
        return 1;
    if (t->tid == 0)
        return 6;
    if (pthread_join(t->tid, value) == 0)
        ok = 1;
    if (ok != 1)
        return 6;
    t->tid = 0;
    return 0;
}

static __inline__ int threadModuleDeInit(void)
{
    int err;
    int ret;

    err = pthread_attr_destroy(threadAttr);
    if (err != 0)
        return ENOMEM;
    internStarRec_PAL_free(threadAttr);
    threadAttr = (pthread_attr_t *)err;
    internStarRec_PAL_free(threadParam);
    threadParam = (struct sched_param *)err;
    switch (pthread_mutex_destroy(threadMutex)) {
    case 0:
        ret = 0;
        break;
    case EBUSY:
        ret = EBUSY;
        break;
    case EINVAL:
        ret = EINVAL;
        break;
    default:
        ret = ENOMEM;
        break;
    }
    if (ret == 0) {
        internStarRec_PAL_free(threadMutex);
        threadMutex = (pthread_mutex_t *)ret;
    }
    return ret;
}

int StarRec_PAL_ThreadDeInit(Thread **thread)
{
    char name[130];
    Thread *t;

    if (thread == NULL)
        return 1;
    t = *thread;
    if (t == NULL)
        return 1;
    if (t->tid != 0)
        return 7;
    if (t->name != NULL) {
        StarRec_PAL_strncpy(name, t->name, 128);
        name[129] = '\0';
    } else {
        name[0] = '\0';
    }
    internStarRec_PAL_free(t);
    *thread = NULL;
    if (threadAttr != NULL) {
        if (pthread_mutex_lock(threadMutex) != 0)
            return 8;
        threadCount--;
        if (pthread_mutex_unlock(threadMutex) != 0)
            return 8;
        if (threadCount == 0 && threadModuleDeInit() != 0)
            return 7;
    }
    return 0;
}

void StarRec_PAL_msleep(unsigned int ms)
{
    usleep(ms * 1000);
}

void StarRec_PAL_sleep(unsigned int s)
{
    sleep(s);
}

unsigned int StarRec_PAL_getCurrentTime(void)
{
    struct timespec ts;
    unsigned int ret = 0;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0)
        ret = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    return ret;
}
