#include "gen.h"
#include "rt.h"
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <unistd.h>
#ifdef __QNXNTO__
#include <spawn.h>
#endif

#ifdef J2C_HAS_com_ibm_oti_lang_SystemProcess
extern char **environ;

#define SP(o) ((S_com_ibm_oti_lang_SystemProcess *)(o))

static pthread_mutex_t cwd_lock = PTHREAD_MUTEX_INITIALIZER;

static char *cstr(jobj b)
{
    jint n = J2C_ALEN(b);
    char *s = malloc(n + 1);
    if (!s) return 0;
    memcpy(s, J2C_ADATA(b), n);
    s[n] = 0;
    return s;
}

static char **cvec(jobj a)
{
    jint n = a ? J2C_ALEN(a) : 0, i;
    char **v = calloc(n + 1, sizeof *v);
    if (!v) return 0;
    for (i = 0; i < n; i++) {
        jobj b = J2C_AELEM(a, jobj, i);
        if (!b || !(v[i] = cstr(b))) {
            while (i--) free(v[i]);
            free(v);
            return 0;
        }
    }
    return v;
}

static void vfree(char **v)
{
    char **p;
    if (!v) return;
    for (p = v; *p; p++) free(*p);
    free(v);
}

static pid_t launch(char **argv, char **envp, const char *dir, int fds[3], int *err)
{
    pid_t pid;
#ifdef __QNXNTO__
    struct inheritance inh;
    char cwd[1024];
    int moved = 0;
    memset(&inh, 0, sizeof inh);
    inh.flags = SPAWN_SETSIGMASK | SPAWN_SETSIGDEF;
    sigemptyset(&inh.sigmask);
    sigemptyset(&inh.sigdefault);
    sigaddset(&inh.sigdefault, SIGPIPE);
    if (dir) {
        pthread_mutex_lock(&cwd_lock);
        if (!getcwd(cwd, sizeof cwd) || chdir(dir) < 0) {
            *err = errno;
            pthread_mutex_unlock(&cwd_lock);
            return -1;
        }
        moved = 1;
    }
    pid = spawnp(argv[0], 3, fds, &inh, argv, envp);
    if (pid < 0) *err = errno;
    if (moved) {
        if (chdir(cwd) < 0) *err = *err ? *err : errno;
        pthread_mutex_unlock(&cwd_lock);
    }
    return pid;
#else
    int ep[2];
    ssize_t r;
    (void)cwd_lock;
    if (pipe(ep) < 0) {
        *err = errno;
        return -1;
    }
    fcntl(ep[1], F_SETFD, FD_CLOEXEC);
    pid = fork();
    if (pid == 0) {
        int i, e;
        sigset_t none;
        sigemptyset(&none);
        sigprocmask(SIG_SETMASK, &none, 0);
        signal(SIGPIPE, SIG_DFL);
        for (i = 0; i < 3; i++)
            if (fds[i] != i) dup2(fds[i], i);
        if (dir && chdir(dir) < 0) {
            e = errno;
            if (write(ep[1], &e, sizeof e) < 0) _exit(127);
            _exit(127);
        }
        environ = envp;
        execvp(argv[0], argv);
        e = errno;
        if (write(ep[1], &e, sizeof e) < 0) _exit(127);
        _exit(127);
    }
    close(ep[1]);
    if (pid < 0) {
        *err = errno;
        close(ep[0]);
        return -1;
    }
    do r = read(ep[0], err, sizeof *err); while (r < 0 && errno == EINTR);
    close(ep[0]);
    if (r == sizeof *err) {
        waitpid(pid, 0, 0);
        return -1;
    }
    *err = 0;
    return pid;
#endif
}

void M_com_ibm_oti_lang_SystemProcess__oneTimeInitialization___4V(J2cThread *t) { (void)t; }

jobj M_com_ibm_oti_lang_SystemProcess__createImpl__Ljava_lang_Process_2_3_3B_3_3B_3B_4_3J(J2cThread *t, jobj proc,
                                                                                         jobj cmd, jobj env, jobj dir)
{
    char **argv, **envp = 0, *cdir = 0;
    int in[2] = {-1, -1}, out[2] = {-1, -1}, er[2] = {-1, -1}, fds[3], err = 0, i;
    pid_t pid;
    jobj r;
    (void)proc;
    if (!cmd || !J2C_ALEN(cmd)) {
        j2c_throw_io(t, "empty command");
        return 0;
    }
    argv = cvec(cmd);
    if (env && J2C_ALEN(env)) envp = cvec(env);
    if (dir) cdir = cstr(dir);
    if (!argv || (env && J2C_ALEN(env) && !envp) || (dir && !cdir)) {
        vfree(argv);
        vfree(envp);
        free(cdir);
        j2c_throw_io(t, "out of memory");
        return 0;
    }
    if (pipe(in) < 0 || pipe(out) < 0 || pipe(er) < 0) {
        err = errno;
    } else {
        fcntl(in[1], F_SETFD, FD_CLOEXEC);
        fcntl(out[0], F_SETFD, FD_CLOEXEC);
        fcntl(er[0], F_SETFD, FD_CLOEXEC);
        fds[0] = in[0];
        fds[1] = out[1];
        fds[2] = er[1];
        j2c_enter_native(t);
        pid = launch(argv, envp ? envp : environ, cdir, fds, &err);
        j2c_leave_native(t);
        if (pid < 0 && !err) err = ENOENT;
    }
    vfree(argv);
    vfree(envp);
    free(cdir);
    if (in[0] >= 0) close(in[0]);
    if (out[1] >= 0) close(out[1]);
    if (er[1] >= 0) close(er[1]);
    if (err) {
        int open[3] = {in[1], out[0], er[0]};
        for (i = 0; i < 3; i++)
            if (open[i] >= 0) close(open[i]);
        j2c_throw_io(t, strerror(err));
        return 0;
    }
    r = j2c_newarray(t, &j2c_prim_J, 4);
    if (!r) {
        close(in[1]);
        close(out[0]);
        close(er[0]);
        kill(pid, SIGKILL);
        waitpid(pid, 0, 0);
        return 0;
    }
    J2C_AELEM(r, jlong, 0) = pid;
    J2C_AELEM(r, jlong, 1) = in[1];
    J2C_AELEM(r, jlong, 2) = out[0];
    J2C_AELEM(r, jlong, 3) = er[0];
    return r;
}

jint M_com_ibm_oti_lang_SystemProcess__waitForCompletionImpl___4I(J2cThread *t, jobj o)
{
    pid_t pid = (pid_t)SP(o)->f_handle;
    int st = 0, r;
    j2c_enter_native(t);
    do r = waitpid(pid, &st, 0); while (r < 0 && errno == EINTR);
    j2c_leave_native(t);
    if (r < 0) return -1;
    if (WIFEXITED(st)) return WEXITSTATUS(st);
    if (WIFSIGNALED(st)) return 128 + WTERMSIG(st);
    return -1;
}

void M_com_ibm_oti_lang_SystemProcess__destroyImpl___4V(J2cThread *t, jobj o)
{
    (void)t;
    if (SP(o)->f_handle > 0) kill((pid_t)SP(o)->f_handle, SIGTERM);
}

void M_com_ibm_oti_lang_SystemProcess__closeImpl___4V(J2cThread *t, jobj o)
{
    (void)t;
    (void)o;
}
#endif

#ifdef J2C_HAS_com_ibm_oti_lang_ProcessInputStream
#define PIS(o) ((S_com_ibm_oti_lang_ProcessInputStream *)(o))

void M_com_ibm_oti_lang_ProcessInputStream__oneTimeInitialization___4V(J2cThread *t) { (void)t; }

void M_com_ibm_oti_lang_ProcessInputStream__setFDImpl__Ljava_io_FileDescriptor_2J_4V(J2cThread *t, jobj o, jobj fd,
                                                                                    jlong h)
{
    (void)t;
    (void)o;
    if (fd) ((S_java_io_FileDescriptor *)fd)->f_descriptor = h;
}

jint M_com_ibm_oti_lang_ProcessInputStream__availableImpl___4I(J2cThread *t, jobj o)
{
    int n = 0;
    if (ioctl((int)PIS(o)->f_handle, FIONREAD, &n) < 0) {
        j2c_throw_io(t, strerror(errno));
        return 0;
    }
    return n;
}

void M_com_ibm_oti_lang_ProcessInputStream__closeImpl___4V(J2cThread *t, jobj o)
{
    (void)t;
    close((int)PIS(o)->f_handle);
}

jint M_com_ibm_oti_lang_ProcessInputStream__readImpl___3BIIJ_4I(J2cThread *t, jobj o, jobj buf, jint off, jint len,
                                                               jlong h)
{
    volatile jobj keep = buf;
    char small[512], *tmp;
    ssize_t r;
    int err = 0;
    (void)o;
    if (h == -1) return -1;
    if (!buf) {
        j2c_throw_npe(t);
        return 0;
    }
    if (len <= 0) return 0;
    tmp = len <= (jint)sizeof small ? small : malloc(len);
    if (!tmp) {
        j2c_throw_io(t, "out of memory");
        return 0;
    }
    j2c_enter_native(t);
    do r = read((int)h, tmp, len); while (r < 0 && errno == EINTR);
    if (r < 0) err = errno;
    j2c_leave_native(t);
    if (r > 0) memcpy((char *)J2C_ADATA(keep) + off, tmp, r);
    if (tmp != small) free(tmp);
    if (r < 0) {
        j2c_throw_io(t, strerror(err));
        return 0;
    }
    return r == 0 ? -1 : (jint)r;
}
#endif

#ifdef J2C_HAS_com_ibm_oti_lang_ProcessOutputStream
#define POS(o) ((S_com_ibm_oti_lang_ProcessOutputStream *)(o))

void M_com_ibm_oti_lang_ProcessOutputStream__oneTimeInitialization___4V(J2cThread *t) { (void)t; }

void M_com_ibm_oti_lang_ProcessOutputStream__setFDImpl__Ljava_io_FileDescriptor_2J_4V(J2cThread *t, jobj o, jobj fd,
                                                                                     jlong h)
{
    (void)t;
    (void)o;
    if (fd) ((S_java_io_FileDescriptor *)fd)->f_descriptor = h;
}

void M_com_ibm_oti_lang_ProcessOutputStream__closeImpl___4V(J2cThread *t, jobj o)
{
    (void)t;
    close((int)POS(o)->f_handle);
}

void M_com_ibm_oti_lang_ProcessOutputStream__writeImpl___3BIIJ_4V(J2cThread *t, jobj o, jobj buf, jint off, jint len,
                                                                jlong h)
{
    char small[512], *tmp, *p;
    int err = 0;
    (void)o;
    if (!buf) {
        j2c_throw_npe(t);
        return;
    }
    if (off < 0 || len < 0 || off > J2C_ALEN(buf) - len) {
        j2c_throw_aioobe(t, off);
        return;
    }
    if (h == -1) {
        j2c_throw_io(t, 0);
        return;
    }
    if (!len) return;
    tmp = len <= (jint)sizeof small ? small : malloc(len);
    if (!tmp) {
        j2c_throw_io(t, "out of memory");
        return;
    }
    memcpy(tmp, (char *)J2C_ADATA(buf) + off, len);
    p = tmp;
    j2c_enter_native(t);
    while (len > 0) {
        ssize_t w = write((int)h, p, len);
        if (w < 0) {
            if (errno == EINTR) continue;
            err = errno;
            break;
        }
        p += w;
        len -= (jint)w;
    }
    j2c_leave_native(t);
    if (tmp != small) free(tmp);
    if (err) j2c_throw_io(t, strerror(err));
}
#endif
