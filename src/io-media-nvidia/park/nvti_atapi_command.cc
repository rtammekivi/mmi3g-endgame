/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c open=0x08045d38 strcpy=0x08044fb8 mmap=0x08045438 mem_offset=0x08045a08 getenv=0x08045198 atoi=0x08045ca8 close=0x08045e10 munmap=0x08045108 memcpy=0x0804524c devctlv=0x08045b58 */
extern "C" {
int atexit(void (*f)(void));
void *_Znaj(unsigned int n);
int open(const char *path, int flags, ...);
char *strcpy(char *d, const char *s);
void *mmap(void *addr, unsigned len, int prot, int flags, int fd, long off);
int mem_offset(const void *addr, int fd, unsigned len, long *off, unsigned *contig);
char *getenv(const char *name);
int atoi(const char *s);
int close(int fd);
int munmap(void *addr, unsigned len);
void *memcpy(void *d, const void *s, unsigned n);
int devctlv(int fd, int dcmd, int sparts, int rparts, const void *sv, const void *rv, int *info);
}

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nvti_atapi_trace_tcf(void) __asm__("FUN_0817e080");

static inline nv_trace *nv_trace_get(void)
{
        nv_trace *t = &nv_trace_obj;
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        t->x0 = 1;
        { register int c__ __asm__("r0") = 3; t->level = c__; }
        t->size = 0x2000;
        t->x4 = 0;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        atexit(nvti_atapi_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_atapi_devctl_failed[] __asm__("s_082b798c");
extern const char s_atapi_sense[] __asm__("s_082b79cc");

struct NvtiCamPassThru {
    unsigned long cam_flags;
    unsigned char cam_path_id;
    unsigned char cam_target_id;
    unsigned char cam_target_lun;
    unsigned char cam_status;
    unsigned char cam_scsi_status;
    unsigned char filler1[2];
    unsigned char cam_sense_resid;
    unsigned long cam_resid;
    unsigned long cam_timeout;
    unsigned char cam_sense_len;
    unsigned char cam_cdb_len;
    unsigned short cam_sglist_cnt;
    unsigned long cam_sense_ptr;
    unsigned long cam_data_ptr;
    unsigned long cam_dxfer_len;
    unsigned char cam_cdb[16];
};

struct NvtiIov {
    void *base;
    unsigned len;
};

struct NvtiAtapiQnx {
    void *vt;
    void *rvt;
    int ref;
    int fd;
    char path[0x114 - 16];
    void *mem;
    long mem_phys;
    int x11c;
    int retry_timeout;
    int Open(const char *path) __asm__("FUN_0817c800");
    int Close() __asm__("FUN_0817ca20");
    int Command(const unsigned char *cdb, int cdblen, void *buf, unsigned len, int dir) __asm__("FUN_0817ca80");
    int Reset() __asm__("FUN_0817d160");
    int Check(NvtiCamPassThru *cpt, unsigned char *sense, int *a, int *b, int c) __asm__("FUN_0817d440");
};

int NvtiAtapiQnx::Command(const unsigned char *cdb, int cdblen, void *buf, unsigned len, int dir)
{
    register __typeof__(cdb) cdb__h __asm__("r11") = cdb;
    void *m = mem;
    NvtiCamPassThru cpt = { 0 };
    unsigned char sense[18] = { 0 };
    NvtiIov iov[3];
    __asm__ ("" : "+r" (m));
    int parts;
    int res;

    if (dir == 2)
        { memcpy(m, buf, len); }
    { __typeof__(cpt.cam_sense_len) *pbv0_ = &(cpt.cam_sense_len); *pbv0_ = 18; }
    cpt.cam_timeout = 0;
    cpt.cam_sense_ptr = 52;
    if (dir == 0)
        { cpt.cam_flags = 0xc0; }
    else if (dir == 1)
        { cpt.cam_flags = 0x40; }
    else if (dir == 2)
        { cpt.cam_flags = 0x80; }
    cpt.cam_dxfer_len = len;
    { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
    cpt.cam_cdb_len = cdblen;
    cpt.cam_data_ptr = 70;
    memcpy(cpt.cam_cdb, cdb__h, cdblen);
    iov[0].len = 52;
    { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
    iov[0].base = &cpt;
    iov[1].len = 18;
    iov[1].base = sense;
    iov[2].len = cpt.cam_dxfer_len;
    iov[2].base = m;
    parts = 3;
    __asm__ volatile ("" : : "r" (parts));
    if (cdb__h[0] == 0x28) {
        cpt.cam_data_ptr = mem_phys;
        cpt.cam_flags |= 0x200000;
        parts = 2;
    }
    x11c = 0;
    res = devctlv(fd, 0xc0340c07, parts, parts, iov, iov, 0);
    if (!(res == 0 && cpt.cam_status == 1)) {
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
    int r;
    Check(&cpt, sense, &r, &x11c, 0);
    nv_trace_print(nv_trace_get(), 1, s_atapi_devctl_failed, res, cpt.cam_status);
    nv_trace_print(nv_trace_get(), 1, s_atapi_sense, sense[2] & 15, sense[12], sense[13]);
    if (__builtin_expect(res != 0, 1)) {
        if (Reset() < 0)
            { return 0x8000000b; }
    }
    return 0x8000000b;

}
        if (dir == 1)
            { memcpy(buf, m, len); }
        return 0;

}
