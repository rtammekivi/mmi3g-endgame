#include "gen.h"
#include "rt.h"
#include <dlfcn.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

#ifdef J2C_HAS_java_util_zip_Inflater
#define HAS_ZLIB 1
#endif
#ifdef J2C_HAS_java_util_zip_Deflater
#define HAS_ZLIB 1
#endif
#ifdef J2C_HAS_java_util_zip_ZipFile
#define HAS_ZLIB 1
#endif
#ifdef J2C_HAS_java_util_zip_CRC32
#define HAS_ZLIB 1
#endif
#ifdef J2C_HAS_java_util_zip_Adler32
#define HAS_ZLIB 1
#endif

#ifdef HAS_ZLIB

typedef struct ZStream {
    unsigned char *next_in;
    unsigned avail_in;
    unsigned long total_in;
    unsigned char *next_out;
    unsigned avail_out;
    unsigned long total_out;
    char *msg;
    void *state;
    void *zalloc;
    void *zfree;
    void *opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
} ZStream;

#define Z_OK 0
#define Z_STREAM_END 1
#define Z_NEED_DICT 2
#define Z_MEM_ERROR (-4)
#define Z_BUF_ERROR (-5)
#define Z_SYNC_FLUSH 2
#define Z_FINISH 4
#define MAX_WBITS 15

static struct {
    unsigned long (*adler32)(unsigned long, const unsigned char *, unsigned);
    unsigned long (*crc32)(unsigned long, const unsigned char *, unsigned);
    int (*inflateInit2_)(ZStream *, int, const char *, int);
    int (*inflate)(ZStream *, int);
    int (*inflateEnd)(ZStream *);
    int (*inflateReset)(ZStream *);
    int (*inflateSetDictionary)(ZStream *, const unsigned char *, unsigned);
    int (*deflateInit2_)(ZStream *, int, int, int, int, int, const char *, int);
    int (*deflate)(ZStream *, int);
    int (*deflateEnd)(ZStream *);
    int (*deflateReset)(ZStream *);
    int (*deflateParams)(ZStream *, int, int);
    int (*deflateSetDictionary)(ZStream *, const unsigned char *, unsigned);
} z;
static pthread_once_t z_once = PTHREAD_ONCE_INIT;

static void z_load(void)
{
    static const char *const names[] = {"libj9zlib23.so", "/j9/bin/libj9zlib23.so", "libz.so.1", "libz.so", 0};
    const char *const *n;
    void *h = dlopen(0, RTLD_NOW);
    if (h && !dlsym(h, "inflate")) h = 0;
    for (n = names; *n && !h; n++) h = dlopen(*n, RTLD_NOW);
    if (!h) j2c_fatal("zlib not found");
#define SYM(x) *(void **)&z.x = dlsym(h, #x)
    SYM(adler32);
    SYM(crc32);
    SYM(inflateInit2_);
    SYM(inflate);
    SYM(inflateEnd);
    SYM(inflateReset);
    SYM(inflateSetDictionary);
    SYM(deflateInit2_);
    SYM(deflate);
    SYM(deflateEnd);
    SYM(deflateReset);
    SYM(deflateParams);
    SYM(deflateSetDictionary);
#undef SYM
    if (!z.inflate || !z.crc32) j2c_fatal("zlib symbols");
}

static void zinit(void) { pthread_once(&z_once, z_load); }

static const unsigned char *bytes(jobj a, jint off) { return (const unsigned char *)J2C_ADATA(a) + off; }

static void throw_oome(J2cThread *t)
{
    jobj e = j2c_new_OutOfMemoryError(t);
    if (e) t->exc = e;
}

static void throw_iae(J2cThread *t)
{
    jobj e = j2c_new_IllegalArgumentException(t);
    if (e) t->exc = e;
}

#ifdef J2C_HAS_java_util_zip_Inflater
static void j2c_throw_dataformat(J2cThread *t, const char *msg)
{
    jobj s = j2c_string_utf8(t, msg), e;
    if (!s) return;
    e = j2c_new_DataFormatException(t, s);
    if (e) t->exc = e;
}
#endif

typedef struct Stream {
    ZStream s;
    unsigned char *in;
} Stream;

#define STREAM(h) ((Stream *)(intptr_t)(h))

static void set_input(J2cThread *t, jlong h, jobj buf, jint off, jint len)
{
    Stream *st = STREAM(h);
    unsigned char *in = realloc(st->in, len ? len : 1);
    if (!in) {
        throw_oome(t);
        return;
    }
    st->in = in;
    memcpy(in, bytes(buf, off), len);
    st->s.next_in = in;
    st->s.avail_in = len;
}

static void free_stream(Stream *st)
{
    free(st->in);
    free(st);
}

#endif

#ifdef J2C_HAS_java_util_zip_Adler32
jlong M_java_util_zip_Adler32__updateImpl___3BIIJ_4J(J2cThread *t, jobj o, jobj b, jint off, jint len, jlong a)
{
    (void)o;
    zinit();
    (void)t;
    return (jlong)z.adler32((unsigned long)a, bytes(b, off), len);
}

jlong M_java_util_zip_Adler32__updateByteImpl__IJ_4J(J2cThread *t, jobj o, jint v, jlong a)
{
    unsigned char c = (unsigned char)v;
    (void)o;
    (void)t;
    zinit();
    return (jlong)z.adler32((unsigned long)a, &c, 1);
}
#endif

#ifdef J2C_HAS_java_util_zip_CRC32
jlong M_java_util_zip_CRC32__updateImpl___3BIIJ_4J(J2cThread *t, jobj o, jobj b, jint off, jint len, jlong c)
{
    (void)o;
    (void)t;
    zinit();
    return (jlong)z.crc32((unsigned long)c, bytes(b, off), len);
}

jlong M_java_util_zip_CRC32__updateByteImpl__BJ_4J(J2cThread *t, jobj o, jint v, jlong c)
{
    unsigned char b = (unsigned char)v;
    (void)o;
    (void)t;
    zinit();
    return (jlong)z.crc32((unsigned long)c, &b, 1);
}
#endif

#ifdef J2C_HAS_java_util_zip_Inflater
#define INF(o) ((S_java_util_zip_Inflater *)(o))

void M_java_util_zip_Inflater__oneTimeInitialization___4V(J2cThread *t) { (void)t; }

jlong M_java_util_zip_Inflater__createStream__Z_4J(J2cThread *t, jobj o, jint nohdr)
{
    Stream *st;
    int err;
    (void)o;
    zinit();
    st = calloc(1, sizeof *st);
    if (!st) {
        throw_oome(t);
        return -1;
    }
    err = z.inflateInit2_(&st->s, nohdr ? -MAX_WBITS : MAX_WBITS, "1.2.3", (int)sizeof st->s);
    if (err != Z_OK) {
        free_stream(st);
        if (err == Z_MEM_ERROR) throw_oome(t);
        else throw_iae(t);
        return -1;
    }
    return (jlong)(intptr_t)st;
}

void M_java_util_zip_Inflater__setInputImpl___3BIIJ_4V(J2cThread *t, jobj o, jobj b, jint off, jint len, jlong h)
{
    (void)o;
    set_input(t, h, b, off, len);
}

jint M_java_util_zip_Inflater__inflateImpl___3BIIJ_4I(J2cThread *t, jobj o, jobj b, jint off, jint len, jlong h)
{
    Stream *st = STREAM(h);
    unsigned long sin = st->s.total_in, sout = st->s.total_out;
    jint read = INF(o)->f_inRead;
    int err;
    st->s.next_out = (unsigned char *)J2C_ADATA(b) + off;
    st->s.avail_out = len;
    err = z.inflate(&st->s, Z_SYNC_FLUSH);
    if (err != Z_OK && err != Z_BUF_ERROR) {
        if (err == Z_MEM_ERROR) {
            throw_oome(t);
            return 0;
        }
        if (err == Z_STREAM_END) INF(o)->f_finished = 1;
        else if (err == Z_NEED_DICT) INF(o)->f_needsDictionary = 1;
        else {
            j2c_throw_dataformat(t, st->s.msg ? st->s.msg : "inflate");
            return -1;
        }
    }
    INF(o)->f_inRead = (jint)(st->s.total_in - sin) + read;
    return (jint)(st->s.total_out - sout);
}

void M_java_util_zip_Inflater__endImpl__J_4V(J2cThread *t, jobj o, jlong h)
{
    (void)t;
    (void)o;
    z.inflateEnd(&STREAM(h)->s);
    free_stream(STREAM(h));
}

void M_java_util_zip_Inflater__resetImpl__J_4V(J2cThread *t, jobj o, jlong h)
{
    (void)o;
    if (z.inflateReset(&STREAM(h)->s) == Z_MEM_ERROR) throw_oome(t);
}

void M_java_util_zip_Inflater__setDictionaryImpl___3BIIJ_4V(J2cThread *t, jobj o, jobj b, jint off, jint len, jlong h)
{
    (void)o;
    if (z.inflateSetDictionary(&STREAM(h)->s, bytes(b, off), len) != Z_OK) throw_iae(t);
}

jint M_java_util_zip_Inflater__getAdlerImpl__J_4I(J2cThread *t, jobj o, jlong h)
{
    (void)t;
    (void)o;
    return (jint)STREAM(h)->s.adler;
}

jint M_java_util_zip_Inflater__getTotalInImpl__J_4I(J2cThread *t, jobj o, jlong h)
{
    (void)t;
    (void)o;
    return (jint)STREAM(h)->s.total_in;
}

jint M_java_util_zip_Inflater__getTotalOutImpl__J_4I(J2cThread *t, jobj o, jlong h)
{
    (void)t;
    (void)o;
    return (jint)STREAM(h)->s.total_out;
}
#endif

#ifdef J2C_HAS_java_util_zip_Deflater
#define DEF(o) ((S_java_util_zip_Deflater *)(o))

void M_java_util_zip_Deflater__oneTimeInitialization___4V(J2cThread *t) { (void)t; }

jlong M_java_util_zip_Deflater__createStream__IIZ_4J(J2cThread *t, jobj o, jint level, jint strategy, jint nohdr)
{
    Stream *st;
    int err;
    (void)o;
    zinit();
    st = calloc(1, sizeof *st);
    if (!st) {
        throw_oome(t);
        return -1;
    }
    err = z.deflateInit2_(&st->s, level, 8, nohdr ? -MAX_WBITS : MAX_WBITS, 9, strategy, "1.2.3", (int)sizeof st->s);
    if (err != Z_OK) {
        free_stream(st);
        if (err == Z_MEM_ERROR) throw_oome(t);
        else throw_iae(t);
        return -1;
    }
    return (jlong)(intptr_t)st;
}

void M_java_util_zip_Deflater__setInputImpl___3BIIJ_4V(J2cThread *t, jobj o, jobj b, jint off, jint len, jlong h)
{
    (void)o;
    set_input(t, h, b, off, len);
}

void M_java_util_zip_Deflater__setLevelsImpl__IIJ_4V(J2cThread *t, jobj o, jint level, jint strategy, jlong h)
{
    Stream *st = STREAM(h);
    unsigned char dummy;
    int r;
    (void)o;
    st->s.next_out = &dummy;
    st->s.avail_out = 0;
    r = z.deflateParams(&st->s, level, strategy);
    if (r != Z_OK && r != Z_BUF_ERROR) throw_iae(t);
}

jint M_java_util_zip_Deflater__deflateImpl___3BIIJI_4I(J2cThread *t, jobj o, jobj b, jint off, jint len, jlong h,
                                                      jint flush)
{
    Stream *st = STREAM(h);
    unsigned long sin = st->s.total_in, sout = st->s.total_out;
    jint read = DEF(o)->f_inRead;
    int err;
    st->s.next_out = (unsigned char *)J2C_ADATA(b) + off;
    st->s.avail_out = len;
    err = z.deflate(&st->s, flush);
    if (err != Z_OK && err != Z_BUF_ERROR) {
        if (err == Z_MEM_ERROR) {
            throw_oome(t);
            return 0;
        }
        if (err == Z_STREAM_END) DEF(o)->f_finished = 1;
    }
    DEF(o)->f_inRead = (jint)(st->s.total_in - sin) + read;
    return (jint)(st->s.total_out - sout);
}

void M_java_util_zip_Deflater__endImpl__J_4V(J2cThread *t, jobj o, jlong h)
{
    (void)t;
    (void)o;
    z.deflateEnd(&STREAM(h)->s);
    free_stream(STREAM(h));
}

void M_java_util_zip_Deflater__resetImpl__J_4V(J2cThread *t, jobj o, jlong h)
{
    (void)o;
    if (z.deflateReset(&STREAM(h)->s) == Z_MEM_ERROR) throw_oome(t);
}

void M_java_util_zip_Deflater__setDictionaryImpl___3BIIJ_4V(J2cThread *t, jobj o, jobj b, jint off, jint len, jlong h)
{
    (void)o;
    if (z.deflateSetDictionary(&STREAM(h)->s, bytes(b, off), len) != Z_OK) throw_iae(t);
}

jint M_java_util_zip_Deflater__getAdlerImpl__J_4I(J2cThread *t, jobj o, jlong h)
{
    (void)t;
    (void)o;
    return (jint)STREAM(h)->s.adler;
}

jint M_java_util_zip_Deflater__getTotalInImpl__J_4I(J2cThread *t, jobj o, jlong h)
{
    (void)t;
    (void)o;
    return (jint)STREAM(h)->s.total_in;
}

jint M_java_util_zip_Deflater__getTotalOutImpl__J_4I(J2cThread *t, jobj o, jlong h)
{
    (void)t;
    (void)o;
    return (jint)STREAM(h)->s.total_out;
}
#endif

#ifdef J2C_HAS_java_util_zip_ZipFile
#define ZF(o) ((S_java_util_zip_ZipFile *)(o))

typedef struct Zip {
    int fd;
    unsigned char *cd;
    int n;
    unsigned *off;
} Zip;

static unsigned u16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned u32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }

static int read_at(int fd, void *buf, size_t n, off_t at)
{
    size_t done = 0;
    while (done < n) {
        ssize_t r = pread(fd, (char *)buf + done, n - done, at + done);
        if (r <= 0) return -1;
        done += r;
    }
    return 0;
}

static void zip_free(Zip *zp)
{
    if (zp->fd >= 0) close(zp->fd);
    free(zp->cd);
    free(zp->off);
    free(zp);
}

static int zip_open(Zip *zp, const char *path)
{
    unsigned char tail[65536 + 22];
    off_t size, start;
    long i;
    unsigned cdoff, cdlen, n, k, p;
    zp->fd = open(path, O_RDONLY);
    if (zp->fd < 0) return 1;
    size = lseek(zp->fd, 0, SEEK_END);
    if (size < 22) return 2;
    start = size > (off_t)sizeof tail ? size - (off_t)sizeof tail : 0;
    if (read_at(zp->fd, tail, size - start, start)) return 2;
    for (i = (long)(size - start) - 22; i >= 0; i--)
        if (u32(tail + i) == 0x06054b50) break;
    if (i < 0) return 2;
    n = u16(tail + i + 10);
    cdlen = u32(tail + i + 12);
    cdoff = u32(tail + i + 16);
    zp->cd = malloc(cdlen ? cdlen : 1);
    zp->off = malloc((n ? n : 1) * sizeof(unsigned));
    if (!zp->cd || !zp->off) return 3;
    if (read_at(zp->fd, zp->cd, cdlen, cdoff)) return 2;
    for (k = 0, p = 0; k < n; k++) {
        if (p + 46 > cdlen || u32(zp->cd + p) != 0x02014b50) return 2;
        zp->off[k] = p;
        p += 46 + u16(zp->cd + p + 28) + u16(zp->cd + p + 30) + u16(zp->cd + p + 32);
    }
    zp->n = n;
    return 0;
}

static char *utf8(jobj s, int *len)
{
    S_java_lang_String *str = (S_java_lang_String *)s;
    const jchar *u = (const jchar *)J2C_ADATA(str->f_value) + str->f_offset;
    jint n = str->f_count, i;
    char *b = malloc(n * 3 + 2), *q = b;
    if (!b) return 0;
    for (i = 0; i < n; i++) {
        jchar c = u[i];
        if (c && c < 0x80) *q++ = (char)c;
        else if (c < 0x800) {
            *q++ = (char)(0xc0 | c >> 6);
            *q++ = (char)(0x80 | (c & 0x3f));
        } else {
            *q++ = (char)(0xe0 | c >> 12);
            *q++ = (char)(0x80 | ((c >> 6) & 0x3f));
            *q++ = (char)(0x80 | (c & 0x3f));
        }
    }
    *q = 0;
    *len = (int)(q - b);
    return b;
}

static int find(Zip *zp, const char *name, int len)
{
    int k, pass;
    for (pass = 0; pass < 2; pass++) {
        for (k = 0; k < zp->n; k++) {
            const unsigned char *e = zp->cd + zp->off[k];
            int nl = (int)u16(e + 28);
            if (nl == len + pass && !memcmp(e + 46, name, len) && (!pass || e[46 + len] == '/')) return k;
        }
        if (len && name[len - 1] == '/') break;
    }
    return -1;
}

static jobj new_bytes(J2cThread *t, const unsigned char *p, int n)
{
    jobj a = j2c_newarray(t, &j2c_prim_B, n);
    if (a) memcpy(J2C_ADATA(a), p, n);
    return a;
}

static jobj make_entry(J2cThread *t, Zip *zp, int k)
{
    const unsigned char *e = zp->cd + zp->off[k];
    unsigned nl = u16(e + 28), xl = u16(e + 30), cl = u16(e + 32);
    S_java_util_zip_ZipEntry *ze;
    jobj o, s;
    char *tmp;
    j2c_init_class(t, &K_java_util_zip_ZipEntry);
    if (t->exc) return 0;
    o = j2c_new(t, &K_java_util_zip_ZipEntry);
    if (!o) return 0;
    t->keep[1] = o;
    ze = (S_java_util_zip_ZipEntry *)o;
    tmp = malloc(nl + cl + 1);
    if (!tmp) {
        t->keep[1] = 0;
        throw_oome(t);
        return 0;
    }
    memcpy(tmp, e + 46, nl);
    tmp[nl] = 0;
    s = j2c_string_utf8(t, tmp);
    if (s) ze->f_name = s;
    if (s && cl) {
        memcpy(tmp, e + 46 + nl + xl, cl);
        tmp[cl] = 0;
        s = j2c_string_utf8(t, tmp);
        if (s) ze->f_comment = s;
    }
    free(tmp);
    if (s && xl) {
        jobj x = new_bytes(t, e + 46 + nl, xl);
        if (x) ze->f_extra = x;
    }
    t->keep[1] = 0;
    if (t->exc) return 0;
    ze->f_time = (jint)u16(e + 12);
    ze->f_modDate = (jint)u16(e + 14);
    ze->f_crc = (jlong)u32(e + 16);
    ze->f_compressedSize = (jlong)u32(e + 20);
    ze->f_size = (jlong)u32(e + 24);
    ze->f_compressionMethod = (jint)u16(e + 10);
    ze->f_dataOffset = (jlong)u32(e + 42);
    return o;
}

void M_java_util_zip_ZipFile__ntvinit___4V(J2cThread *t) { (void)t; }

jint M_java_util_zip_ZipFile__openZipImpl___3B_4I(J2cThread *t, jobj o, jobj path)
{
    Zip *zp = calloc(1, sizeof *zp);
    char *p;
    jint n = path ? J2C_ALEN(path) : 0, r;
    if (!zp || !(p = malloc(n + 1))) {
        free(zp);
        return 3;
    }
    memcpy(p, J2C_ADATA(path), n);
    p[n] = 0;
    j2c_enter_native(t);
    r = zip_open(zp, p);
    j2c_leave_native(t);
    free(p);
    if (r) {
        zip_free(zp);
        return r;
    }
    ZF(o)->f_descriptor = (jlong)(intptr_t)zp;
    return 0;
}

void M_java_util_zip_ZipFile__closeZipImpl___4V(J2cThread *t, jobj o)
{
    (void)t;
    if (ZF(o)->f_descriptor != -1) {
        zip_free((Zip *)(intptr_t)ZF(o)->f_descriptor);
        ZF(o)->f_descriptor = -1;
    }
}

jobj M_java_util_zip_ZipFile__getEntryImpl__JLjava_lang_String_2_4Ljava_util_zip_ZipEntry_2(J2cThread *t, jobj o, jlong d,
                                                                                          jobj name)
{
    Zip *zp = (Zip *)(intptr_t)d;
    int len, k;
    char *n;
    (void)o;
    if (d == -1) return 0;
    n = utf8(name, &len);
    if (!n) {
        throw_oome(t);
        return 0;
    }
    k = find(zp, n, len);
    free(n);
    return k < 0 ? 0 : make_entry(t, zp, k);
}

jobj M_java_util_zip_ZipFile__inflateEntryImpl2__JLjava_lang_String_2_4_3B(J2cThread *t, jobj o, jlong d, jobj name)
{
    Zip *zp = (Zip *)(intptr_t)d;
    const unsigned char *e;
    unsigned char lh[30], *data = 0;
    unsigned csize, usize, method, lho;
    int len, k, ok = 0;
    char *n;
    jobj out;
    (void)o;
    if (d == -1) return 0;
    n = utf8(name, &len);
    if (!n) {
        throw_oome(t);
        return 0;
    }
    k = find(zp, n, len);
    free(n);
    if (k < 0) return 0;
    e = zp->cd + zp->off[k];
    method = u16(e + 10);
    csize = u32(e + 20);
    usize = u32(e + 24);
    lho = u32(e + 42);
    out = j2c_newarray(t, &j2c_prim_B, (jint)usize);
    if (!out) return 0;
    t->keep[1] = out;
    j2c_enter_native(t);
    if (!read_at(zp->fd, lh, 30, lho) && u32(lh) == 0x04034b50 && (data = malloc(csize ? csize : 1)) &&
        !read_at(zp->fd, data, csize, lho + 30 + u16(lh + 26) + u16(lh + 28))) {
        if (method == 0) {
            memcpy(J2C_ADATA(out), data, usize < csize ? usize : csize);
            ok = 1;
        } else if (method == 8) {
            ZStream s;
            zinit();
            memset(&s, 0, sizeof s);
            if (z.inflateInit2_(&s, -MAX_WBITS, "1.2.3", (int)sizeof s) == Z_OK) {
                int r;
                s.next_in = data;
                s.avail_in = csize;
                s.next_out = (unsigned char *)J2C_ADATA(out);
                s.avail_out = usize;
                r = z.inflate(&s, Z_FINISH);
                ok = r == Z_STREAM_END || (r == Z_BUF_ERROR && s.total_out == usize);
                z.inflateEnd(&s);
            }
        }
    }
    j2c_leave_native(t);
    free(data);
    t->keep[1] = 0;
    if (!ok) {
        j2c_throw_io(t, "zip entry");
        return 0;
    }
    return out;
}

#ifdef J2C_HAS_java_util_jar_JarFile
static int is_meta(Zip *zp, int k)
{
    const unsigned char *e = zp->cd + zp->off[k];
    return u16(e + 28) > 9 && !strncasecmp((const char *)e + 46, "META-INF/", 9);
}

jobj M_java_util_jar_JarFile__getMetaEntriesImpl___3B_4_3Ljava_util_zip_ZipEntry_2(J2cThread *t, jobj o, jobj b)
{
    S_java_util_jar_JarFile *jf = (S_java_util_jar_JarFile *)o;
    Zip *zp = (Zip *)(intptr_t)jf->f_descriptor;
    int k, n = 0, i = 0;
    jobj a;
    (void)b;
    if (jf->f_descriptor == -1) return 0;
    for (k = 0; k < zp->n; k++) n += is_meta(zp, k);
    if (!n) return 0;
    if (!(a = j2c_newarray(t, &K_java_util_zip_ZipEntry, n))) return 0;
    t->keep[2] = a;
    for (k = 0; k < zp->n && i < n; k++) {
        jobj e;
        if (!is_meta(zp, k)) continue;
        if (!(e = make_entry(t, zp, k))) break;
        J2C_AELEM(a, jobj, i++) = e;
    }
    t->keep[2] = 0;
    return t->exc ? 0 : a;
}
#endif

#ifdef J2C_HAS_java_util_zip_ZipFile_00024ZFEnum
jlong M_java_util_zip_ZipFile_00024ZFEnum__resetZip__J_4J(J2cThread *t, jobj o, jlong d)
{
    (void)t;
    (void)o;
    (void)d;
    return 0;
}

jobj M_java_util_zip_ZipFile_00024ZFEnum__getNextEntry__JJ_4Ljava_util_zip_ZipEntry_2(J2cThread *t, jobj o, jlong d,
                                                                                     jlong next)
{
    Zip *zp = (Zip *)(intptr_t)d;
    if (d == -1 || next < 0 || next >= zp->n) return 0;
    ((S_java_util_zip_ZipFile_00024ZFEnum *)o)->f_nextEntryPointer = next + 1;
    return make_entry(t, zp, (int)next);
}
#endif
#endif
