#include "gen.h"
#include "rt.h"
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>
#include <utime.h>

#define FD_OF(stream, T) (((S_java_io_FileDescriptor *)((T *)(stream))->f_fd))

static char *cpath(jobj bytes)
{
    jint n = J2C_ALEN(bytes);
    char *s = malloc(n + 1);
    memcpy(s, J2C_ADATA(bytes), n);
    s[n] = 0;
    return s;
}

static jobj bytes_of(J2cThread *t, const char *s, size_t n)
{
    jobj a = j2c_newarray(t, &j2c_prim_B, (jint)n);
    if (a) memcpy(J2C_ADATA(a), s, n);
    return a;
}

void j2c_throw_msg(J2cThread *t, J2cClass *c, const char *msg)
{
    jobj s = 0, e;
    if (t->exc) return;
    if (msg && !(s = j2c_string_utf8(t, msg))) return;
    t->keep[3] = s;
    j2c_init_class(t, c);
    e = t->exc ? 0 : j2c_new(t, c);
    t->keep[3] = 0;
    if (!e) return;
    ((S_java_lang_Throwable *)e)->f_detailMessage = s;
    t->keep[3] = e;
    M_java_lang_Throwable__fillInStackTrace___4Ljava_lang_Throwable_2(t, e);
    t->keep[3] = 0;
    if (!t->exc) t->exc = e;
}

void j2c_throw_io(J2cThread *t, const char *msg)
{
    jobj s = msg ? j2c_string_utf8(t, msg) : 0;
    jobj e;
    if (t->exc) return;
    e = j2c_new_IOException(t, s);
    if (e) t->exc = e;
}

#define BLOCKING(t, stmt) do { j2c_enter_native(t); stmt; j2c_leave_native(t); } while (0)

static int stat_path(J2cThread *t, jobj path, struct stat *st)
{
    char *p = cpath(path);
    int r;
    BLOCKING(t, r = stat(p, st));
    free(p);
    return r;
}

void M_java_io_File__oneTimeInitialization___4V(J2cThread *t) { (void)t; }
void M_java_io_FileDescriptor__oneTimeInitialization___4V(J2cThread *t) { (void)t; }
void M_java_io_FileInputStream__oneTimeInitialization___4V(J2cThread *t) { (void)t; }
void M_java_io_FileOutputStream__oneTimeInitialization___4V(J2cThread *t) { (void)t; }

jint M_java_io_File__isCaseSensitiveImpl___4Z(J2cThread *t)
{
    (void)t;
    return 1;
}

jint M_java_io_File__existsImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    struct stat st;
    (void)t;
    (void)f;
    return stat_path(t, path, &st) == 0;
}

jint M_java_io_File__isDirectoryImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    struct stat st;
    (void)t;
    (void)f;
    return stat_path(t, path, &st) == 0 && S_ISDIR(st.st_mode);
}

jint M_java_io_File__isFileImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    struct stat st;
    (void)t;
    (void)f;
    return stat_path(t, path, &st) == 0 && !S_ISDIR(st.st_mode);
}

jint M_java_io_File__isHiddenImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    jint n = J2C_ALEN(path), i = n;
    (void)t;
    (void)f;
    while (i > 0 && J2C_AELEM(path, jbyte, i - 1) != '/') i--;
    return i < n && J2C_AELEM(path, jbyte, i) == '.';
}

jint M_java_io_File__isReadOnlyImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    char *p = cpath(path);
    int r;
    (void)f;
    BLOCKING(t, r = access(p, W_OK) != 0);
    free(p);
    return r;
}

jint M_java_io_File__isWriteOnlyImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    char *p = cpath(path);
    int r;
    (void)f;
    BLOCKING(t, r = access(p, R_OK) != 0);
    free(p);
    return r;
}

jint M_java_io_File__isAbsoluteImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    (void)t;
    (void)f;
    return J2C_ALEN(path) > 0 && J2C_AELEM(path, jbyte, 0) == '/';
}

jlong M_java_io_File__lengthImpl___3B_4J(J2cThread *t, jobj f, jobj path)
{
    struct stat st;
    (void)t;
    (void)f;
    return stat_path(t, path, &st) == 0 ? (jlong)st.st_size : 0;
}

jlong M_java_io_File__lastModifiedImpl___3B_4J(J2cThread *t, jobj f, jobj path)
{
    struct stat st;
    (void)t;
    (void)f;
    return stat_path(t, path, &st) == 0 ? (jlong)st.st_mtime * 1000 : 0;
}

jint M_java_io_File__setLastModifiedImpl___3BJ_4Z(J2cThread *t, jobj f, jobj path, jlong ms)
{
    struct utimbuf u;
    struct stat st;
    char *p = cpath(path);
    int r = 0;
    (void)f;
    j2c_enter_native(t);
    if (!stat(p, &st)) {
        u.actime = st.st_atime;
        u.modtime = (time_t)(ms / 1000);
        r = utime(p, &u) == 0;
    }
    j2c_leave_native(t);
    free(p);
    return r;
}

jint M_java_io_File__setReadOnlyImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    struct stat st;
    char *p = cpath(path);
    int r = 0;
    (void)f;
    BLOCKING(t, if (!stat(p, &st)) r = chmod(p, st.st_mode & ~(S_IWUSR | S_IWGRP | S_IWOTH)) == 0);
    free(p);
    return r;
}

jint M_java_io_File__deleteDirImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    char *p = cpath(path);
    int r;
    (void)f;
    BLOCKING(t, r = rmdir(p) == 0);
    free(p);
    return r;
}

jint M_java_io_File__deleteFileImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    char *p = cpath(path);
    int r;
    (void)f;
    BLOCKING(t, r = unlink(p) == 0);
    free(p);
    return r;
}

jint M_java_io_File__mkdirImpl___3B_4Z(J2cThread *t, jobj f, jobj path)
{
    char *p = cpath(path);
    int r;
    (void)f;
    BLOCKING(t, r = mkdir(p, 0777) == 0);
    free(p);
    return r;
}

jint M_java_io_File__renameToImpl___3B_3B_4Z(J2cThread *t, jobj f, jobj from, jobj to)
{
    char *a = cpath(from), *b = cpath(to);
    int r;
    (void)f;
    BLOCKING(t, r = rename(a, b) == 0);
    free(a);
    free(b);
    return r;
}

jint M_java_io_File__newFileImpl___3B_4I(J2cThread *t, jobj f, jobj path)
{
    char *p = cpath(path);
    int fd, e;
    (void)f;
    BLOCKING(t, fd = open(p, O_WRONLY | O_CREAT | O_EXCL, 0666); e = errno; if (fd >= 0) close(fd));
    free(p);
    if (fd >= 0) return 0;
    return e == EEXIST ? 1 : 2;
}

jobj M_java_io_File__getCanonImpl___3B_4_3B(J2cThread *t, jobj f, jobj path)
{
    (void)t;
    (void)f;
    return path;
}

jobj M_java_io_File__getLinkImpl___3B_4_3B(J2cThread *t, jobj f, jobj path)
{
    char *p = cpath(path), buf[4096];
    ssize_t n;
    (void)f;
    BLOCKING(t, n = readlink(p, buf, sizeof buf));
    free(p);
    if (n <= 0) return path;
    return bytes_of(t, buf, (size_t)n);
}

jobj M_java_io_File__properPathImpl___3B_4_3B(J2cThread *t, jobj path)
{
    char cwd[4096];
    jint n = J2C_ALEN(path), m;
    jobj r;
    if (n > 0 && J2C_AELEM(path, jbyte, 0) == '/') return path;
    if (!getcwd(cwd, sizeof cwd)) strcpy(cwd, "/");
    m = (jint)strlen(cwd);
    if (m > 0 && cwd[m - 1] == '/') m--;
    t->keep[3] = path;
    r = j2c_newarray(t, &j2c_prim_B, m + 1 + n);
    t->keep[3] = 0;
    if (!r) return 0;
    memcpy(J2C_ADATA(r), cwd, m);
    J2C_AELEM(r, jbyte, m) = '/';
    memcpy((char *)J2C_ADATA(r) + m + 1, J2C_ADATA(path), n);
    return r;
}

jobj M_java_io_File__rootsImpl___4_3_3B(J2cThread *t)
{
    jobj a = j2c_newarray(t, j2c_array_class(&j2c_prim_B), 1), b;
    if (!a) return 0;
    t->keep[3] = a;
    b = bytes_of(t, "/", 1);
    t->keep[3] = 0;
    if (!b) return 0;
    J2C_AELEM(a, jobj, 0) = b;
    return a;
}

jobj M_java_io_File__listImpl___3B_4_3_3B(J2cThread *t, jobj path)
{
    char *p = cpath(path);
    DIR *d;
    struct dirent *e;
    char **names = 0;
    int n = 0, cap = 0, i;
    jobj a = 0;
    j2c_enter_native(t);
    d = opendir(p);
    while (d && (e = readdir(d)) != 0) {
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        if (n == cap) {
            char **g = realloc(names, (cap ? cap * 2 : 16) * sizeof(char *));
            if (!g) break;
            names = g;
            cap = cap ? cap * 2 : 16;
        }
        if (!(names[n] = strdup(e->d_name))) break;
        n++;
    }
    if (d) closedir(d);
    j2c_leave_native(t);
    free(p);
    if (!d) return 0;
    if (n) {
        a = j2c_newarray(t, j2c_array_class(&j2c_prim_B), n);
        t->keep[3] = a;
        for (i = 0; a && i < n; i++) {
            jobj b = bytes_of(t, names[i], strlen(names[i]));
            if (!b) {
                a = 0;
                break;
            }
            J2C_AELEM(a, jobj, i) = b;
        }
        t->keep[3] = 0;
    }
    for (i = 0; i < n; i++) free(names[i]);
    free(names);
    return a;
}

jint M_java_io_FileDescriptor__valid___4Z(J2cThread *t, jobj fd)
{
    (void)t;
    return ((S_java_io_FileDescriptor *)fd)->f_descriptor != -1;
}

void M_java_io_FileDescriptor__sync___4V(J2cThread *t, jobj fd)
{
    BLOCKING(t, fsync((int)((S_java_io_FileDescriptor *)fd)->f_descriptor));
}

static int do_open(J2cThread *t, jobj path, int flags)
{
    char *p = cpath(path);
    int fd;
    j2c_enter_native(t);
    do fd = open(p, flags, 0666); while (fd < 0 && errno == EINTR);
    j2c_leave_native(t);
    free(p);
    if (fd >= 0) {
        struct stat st;
        if (!fstat(fd, &st) && S_ISDIR(st.st_mode)) {
            close(fd);
            return -1;
        }
        fcntl(fd, F_SETFD, FD_CLOEXEC);
    }
    return fd;
}

jint M_java_io_FileInputStream__openImpl___3B_4I(J2cThread *t, jobj s, jobj path)
{
    int fd = do_open(t, path, O_RDONLY);
    if (fd < 0) return -1;
    FD_OF(s, S_java_io_FileInputStream)->f_descriptor = fd;
    return 0;
}

jint M_java_io_FileOutputStream__openImpl___3BZ_4I(J2cThread *t, jobj s, jobj path, jint append)
{
    int fd = do_open(t, path, O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC));
    if (fd < 0) return -1;
    FD_OF(s, S_java_io_FileOutputStream)->f_descriptor = fd;
    return 0;
}

static void close_fd(J2cThread *t, S_java_io_FileDescriptor *fd)
{
    int r = 0;
    if (!fd || fd->f_descriptor == -1) return;
    if (fd->f_descriptor > 2) BLOCKING(t, r = close((int)fd->f_descriptor));
    if (r < 0) {
        fd->f_descriptor = -1;
        j2c_throw_io(t, 0);
        return;
    }
    fd->f_descriptor = -1;
}

void M_java_io_FileInputStream__closeImpl___4V(J2cThread *t, jobj s)
{
    close_fd(t, FD_OF(s, S_java_io_FileInputStream));
}

void M_java_io_FileOutputStream__closeImpl___4V(J2cThread *t, jobj s)
{
    close_fd(t, FD_OF(s, S_java_io_FileOutputStream));
}

static jint do_read(J2cThread *t, int fd, char *dst, jint len)
{
    ssize_t r;
    int err = 0;
    char small[512], *buf = len <= (jint)sizeof small ? small : malloc(len);
    if (!buf) {
        j2c_throw_io(t, "out of memory");
        return -1;
    }
    j2c_enter_native(t);
    do r = read(fd, buf, len); while (r < 0 && errno == EINTR);
    if (r < 0) err = errno;
    j2c_leave_native(t);
    if (r > 0) memcpy(dst, buf, r);
    if (buf != small) free(buf);
    if (r < 0) {
        j2c_throw_io(t, strerror(err));
        return -1;
    }
    return r == 0 ? -1 : (jint)r;
}

jint M_java_io_FileInputStream__readImpl___3BIIJ_4I(J2cThread *t, jobj s, jobj buf, jint off, jint len, jlong fd)
{
    volatile jobj keep = buf;
    jint r;
    (void)s;
    if (!buf) {
        j2c_throw_npe(t);
        return 0;
    }
    if (off < 0 || len < 0 || off > J2C_ALEN(buf) - len) {
        j2c_throw_aioobe(t, off);
        return 0;
    }
    if (len == 0) return 0;
    if (fd == -1) {
        j2c_throw_io(t, 0);
        return 0;
    }
    r = do_read(t, (int)fd, (char *)J2C_ADATA(keep) + off, len);
    return r;
}

jint M_java_io_FileInputStream__readByteImpl__J_4I(J2cThread *t, jobj s, jlong fd)
{
    unsigned char c;
    jint r;
    (void)s;
    if (fd == -1) {
        j2c_throw_io(t, 0);
        return 0;
    }
    r = do_read(t, (int)fd, (char *)&c, 1);
    return r < 0 ? -1 : c;
}

jint M_java_io_FileInputStream__available___4I(J2cThread *t, jobj s)
{
    int fd = (int)FD_OF(s, S_java_io_FileInputStream)->f_descriptor;
    struct stat st;
    int n = 0;
    if (fd == -1) {
        j2c_throw_io(t, 0);
        return 0;
    }
    if (!fstat(fd, &st) && S_ISREG(st.st_mode)) {
        off_t cur = lseek(fd, 0, SEEK_CUR);
        return cur < 0 || cur >= st.st_size ? 0 : (jint)(st.st_size - cur);
    }
    if (ioctl(fd, FIONREAD, &n) < 0) return 0;
    return n;
}

jlong M_java_io_FileInputStream__skip__J_4J(J2cThread *t, jobj s, jlong n)
{
    int fd = (int)FD_OF(s, S_java_io_FileInputStream)->f_descriptor;
    off_t cur, end;
    if (fd == -1) {
        j2c_throw_io(t, 0);
        return 0;
    }
    if (n <= 0) return 0;
    cur = lseek(fd, 0, SEEK_CUR);
    if (cur < 0) {
        char buf[512];
        jlong done = 0;
        while (done < n) {
            jint r = do_read(t, fd, buf, (jint)(n - done < (jlong)sizeof buf ? n - done : (jlong)sizeof buf));
            if (r <= 0) break;
            done += r;
        }
        return done;
    }
    end = lseek(fd, 0, SEEK_END);
    if (cur + n > end) n = end - cur;
    lseek(fd, cur + (off_t)n, SEEK_SET);
    return n;
}

static void do_write(J2cThread *t, int fd, const char *src, jint len)
{
    char small[512], *buf = len <= (jint)sizeof small ? small : malloc(len);
    const char *p = buf;
    int err = 0;
    memcpy(buf, src, len);
    j2c_enter_native(t);
    while (len > 0) {
        ssize_t w = write(fd, p, len);
        if (w < 0) {
            if (errno == EINTR) continue;
            err = errno;
            break;
        }
        p += w;
        len -= (jint)w;
    }
    j2c_leave_native(t);
    if (buf != small) free(buf);
    if (err) j2c_throw_io(t, strerror(err));
}

void M_java_io_FileOutputStream__writeImpl___3BIIJ_4V(J2cThread *t, jobj s, jobj buf, jint off, jint len, jlong fd)
{
    (void)s;
    if (!buf) {
        j2c_throw_npe(t);
        return;
    }
    if (off < 0 || len < 0 || off > J2C_ALEN(buf) - len) {
        j2c_throw_aioobe(t, off);
        return;
    }
    if (fd == -1) {
        j2c_throw_io(t, 0);
        return;
    }
    if (len) do_write(t, (int)fd, (const char *)J2C_ADATA(buf) + off, len);
}

void M_java_io_FileOutputStream__writeByteImpl__IJ_4V(J2cThread *t, jobj s, jint b, jlong fd)
{
    char c = (char)b;
    (void)s;
    if (fd == -1) {
        j2c_throw_io(t, 0);
        return;
    }
    do_write(t, (int)fd, &c, 1);
}
