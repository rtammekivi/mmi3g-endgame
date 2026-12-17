struct nv_file {
    unsigned mode;
    int handle;
};

enum { CLOCK_MONOTONIC = 2, READ_MS = 200, TIMEOUT_SEND = 1 << 4, TIMEOUT_REPLY = 1 << 6, EINTR = 4, ETIMEDOUT = 260 };

int TimerTimeout(int id, int flags, void *notify, unsigned long long *ntime, unsigned long long *otime);
int read(int fd, void *buf, unsigned n);
int *__get_errno_ptr(void);

int nv_bt_read_some(void *fp, void *buf, unsigned size)
{
    struct nv_file *f = fp;
    unsigned long long t = READ_MS * 1000000ULL;
    int n, e;

    TimerTimeout(CLOCK_MONOTONIC, TIMEOUT_SEND | TIMEOUT_REPLY, 0, &t, 0);
    n = read(f->handle, buf, size);
    if (n >= 0)
        return n;
    e = *__get_errno_ptr();
    return e == EINTR || e == ETIMEDOUT ? -1 : 0;
}

int nv_bt_read(void *fp, void *buf, unsigned size, unsigned *got)
{
    int n;

    *got = 0;
    while (*got < size) {
        n = nv_bt_read_some(fp, (char *)buf + *got, size - *got);
        if (n <= 0)
            return n < 0;
        *got += n;
    }
    return 0;
}
