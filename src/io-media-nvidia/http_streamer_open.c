/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: printf=0x0804503c pthread_create=0x08045090 getenv=0x08045198 memcpy=0x0804524c calloc=0x08045510 strstr=0x080456cc strncmp=0x0804572c pthread_cond_init=0x0804581c sscanf=0x08045864 strdup=0x080458d0 memset=0x08045954 connect=0x080459fc send=0x08045abc sprintf=0x08045aec strnicmp=0x08045b70 socket=0x08045b88 gethostbyname=0x08045be8 htons=0x08045c30 pthread_mutex_destroy=0x08045c3c atoi=0x08045ca8 pthread_cond_destroy=0x08045cb4 pthread_mutex_init=0x08045d14 strlen=0x08045d20 strchr=0x08045d50 TimerTimeout=0x08045dd4 close=0x08045e10 free=0x08045e64 */
struct stream {
    char *name;
    const void *ops;
    void *ctrl;
    void *handle;
};

struct http_h {
    int fd;
    char *hdr;
    int pos;
    int size;
    int buflen;
    char *buf;
    int tid;
    int mutex[2];
    int cond[2];
    int eof;
    int full;
    int wpos;
    int rpos;
    int ringsize;
    char *ring;
};

struct hostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};

struct sockaddr_in {
    unsigned char sin_len;
    unsigned char sin_family;
    unsigned short sin_port;
    unsigned sin_addr;
    char sin_zero[8];
};

int printf(const char *f, ...);
int pthread_create(int *tid, void *attr, void *(*fn)(void *), void *arg);
char *getenv(const char *n);
void *memcpy(void *d, const void *s, unsigned n);
void *calloc(unsigned n, unsigned size);
char *strstr(const char *s, const char *n);
int strncmp(const char *a, const char *b, unsigned n);
int pthread_cond_init(void *c, void *a);
int sscanf(const char *s, const char *f, ...);
char *strdup(const char *s);
void *memset(void *d, int c, unsigned n);
int connect(int fd, void *addr, int len);
int send(int fd, const void *buf, int len, int flags);
int sprintf(char *d, const char *f, ...);
int strnicmp(const char *a, const char *b, unsigned n);
int socket(int d, int t, int p);
struct hostent *gethostbyname(const char *n);
unsigned short htons(unsigned short v);
int pthread_mutex_destroy(void *m);
int atoi(const char *s);
int pthread_cond_destroy(void *c);
int pthread_mutex_init(void *m, void *a);
unsigned strlen(const char *s);
char *strchr(const char *s, int c);
int TimerTimeout(int id, int flags, void *notify, unsigned long long *ntime, unsigned long long *otime);
int close(int fd);
void free(void *p);

int FUN_0808c220(char *buf, int len, int fd) __asm__("FUN_0808c220");
int FUN_0808c2c0(const char *url, char *host, char *path, int *portp) __asm__("FUN_0808c2c0");
void *FUN_0808c460(void *) __asm__("FUN_0808c460");

extern const char s_rb[] __asm__("s_082a3550");
extern const char s_dslash[] __asm__("s_082a3540");
extern const char s_bsize[] __asm__("s_082a3554");
extern const char s_bsize_fmt[] __asm__("s_082a355c");
extern const char s_mmedia_proxy[] __asm__("s_082a3580");
extern const char s_http_proxy[] __asm__("s_082a3594");
extern const char s_proxy[] __asm__("s_082a35a0");
extern const char s_site_fmt[] __asm__("s_082a35a8");
extern const char s_proxy_fmt[] __asm__("s_082a35c8");
extern const char s_resolve[] __asm__("s_082a35e8");
extern const char s_timeout[] __asm__("s_082a35fc");
extern const char s_http[] __asm__("s_082a3618");
extern const char s_get_proxy[] __asm__("s_082a3620");
extern const char s_get[] __asm__("s_082a367c");
extern const char s_str[] __asm__("s_082a36d0");
extern const char s_line[] __asm__("s_082a36dc");
extern const char s_clen[] __asm__("s_082a36ec");
extern const char s_clen_fmt[] __asm__("s_082a3700");
extern const char s_rdlen[] __asm__("s_082a3714");
extern const char s_location[] __asm__("s_082a3724");
extern const char s_reqok[] __asm__("s_082a3730");
extern const char http_ops[] __asm__("d_082c4954");

struct stream *FUN_0808c660(const char *url, const char *mode)
{
    char site[256];
    char path[256];
    char psite[256];
    struct sockaddr_in addr;
    char line[0x800];
    int port;
    int pport;
    unsigned long long t;
    int clen;
    char *hdr;
    int bsize;
    int i;
    int hlen;
    int ok;
    int redir;
    int skip;
    const char *proxy;
    const char *r;
    struct hostent *he;
    int fd;
    int n;
    char *p;
    struct stream *st;
    struct http_h *h;

    he = 0;
    hdr = 0;
    bsize = 0;
    t = 2000000000;
    if (strncmp(mode, s_rb, 2) || !url || !strstr(url, s_dslash))
        return 0;
    r = strstr(mode, s_bsize);
    if (r) {
        bsize = atoi(r + 6);
        printf(s_bsize_fmt, bsize);
    }
    proxy = getenv(s_mmedia_proxy);
    if (!proxy)
        proxy = getenv(s_http_proxy);
    r = strstr(mode, s_proxy);
    if (r)
        proxy = r + 6;
    if (FUN_0808c2c0(url, site, path, &port))
        return 0;
    printf(s_site_fmt, site, path, port);
    if (proxy) {
        if (FUN_0808c2c0(proxy, psite, 0, &pport))
            proxy = 0;
        else {
            printf(s_proxy_fmt, psite, pport);
            he = gethostbyname(psite);
            addr.sin_port = htons(pport);
            if (!he || !he->h_addr_list[0])
                proxy = 0;
            else
                bsize = bsize < 0x1000 ? 0x1000 : bsize;
        }
    }
    if (!proxy) {
        he = gethostbyname(site);
        addr.sin_port = htons(port);
    }
    if (!he || !he->h_addr_list[0]) {
        printf(s_resolve, site);
        return 0;
    }
    addr.sin_family = 2;
    addr.sin_addr = *(unsigned *)he->h_addr_list[0];
    fd = socket(2, 1, 6);
    if (fd < 0)
        return 0;
    TimerTimeout(0, 80, 0, &t, 0);
    if (connect(fd, &addr, 16) < 0) {
        printf(s_timeout);
        close(fd);
        return 0;
    }
    if (proxy) {
        if (!strnicmp(url, s_http, 7))
            url += 7;
        sprintf(line, s_get_proxy, url, site);
    } else
        sprintf(line, s_get, path, site);
    printf(s_str, line);
    TimerTimeout(0, 80, 0, &t, 0);
    if (send(fd, line, strlen(line), 0) > 0) {
        hlen = 0;
        skip = 0;
        ok = 0;
        redir = 0;
        clen = 0;
        hdr = calloc(1, 0x1000);
        if (!hdr) {
            close(fd);
            return 0;
        }
        for (i = 0; i < 100; i++) {
            memset(line, 0, 0x800);
            n = 2;
            if (FUN_0808c220(line, 2, fd) <= 0)
                continue;
            memcpy(hdr + hlen, line, 2);
            hlen += 2;
            while (line[n - 2] != '\r' && line[n - 1] != '\n') {
                FUN_0808c220(line + n++, 1, fd);
                hdr[hlen++] = line[n - 1];
            }
            line[n - 2] = line[n - 1] = line[n] = 0;
            printf(s_line, line, strlen(line));
            if (!skip && (p = strchr(line, ' ')) != 0) {
                switch (p[1]) {
                case '3':
                    redir = 1;
                    break;
                case '2':
                    ok = 1;
                    break;
                }
            }
            if (n == 2)
                break;
            if (!strncmp(line, s_clen, 16)) {
                sscanf(line, s_clen_fmt, &clen);
                printf(s_rdlen, clen);
            }
            if (!strncmp(line, s_location, 9) && redir) {
                free(hdr);
                close(fd);
                return FUN_0808c660(line + 10, mode);
            }
        }
        if (!ok || i == 100) {
            printf(s_reqok, ok, i);
            free(hdr);
            close(fd);
            return 0;
        }
    }
    st = calloc(1, 16);
    if (!st) {
        close(fd);
        return 0;
    }
    h = calloc(1, 68);
    if (!h) {
        free(st);
        close(fd);
        return 0;
    }
    if (pthread_mutex_init(h->mutex, 0)) {
        free(h);
        free(st);
        close(fd);
        return 0;
    }
    if (pthread_cond_init(h->cond, 0)) {
        pthread_mutex_destroy(h->mutex);
        free(h);
        free(st);
        close(fd);
        return 0;
    }
    h->fd = fd;
    h->size = clen;
    h->hdr = hdr;
    h->ringsize = bsize;
    if (bsize) {
        h->ring = calloc(1, bsize);
        if (!h->ring) {
            pthread_cond_destroy(h->cond);
            pthread_mutex_destroy(h->mutex);
            free(h);
            free(st);
            close(fd);
            return 0;
        }
    }
    st->handle = h;
    st->name = strdup(url);
    if (!st->name) {
        free(h->ring);
        free(h);
        free(st);
        close(fd);
        return 0;
    }
    st->ops = http_ops;
    if (h->ringsize)
        pthread_create(&h->tid, 0, FUN_0808c460, h);
    return st;
}
