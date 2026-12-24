#include <ctype.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "conn.h"
#include "mc_log.h"
#include "starter.h"
#include "file_watch.h"

extern char **environ;

starter_t *starter_create(starter_t *st)
{
    if (st == NULL) {
        st = malloc(sizeof(*st));
        if (st == NULL)
            return NULL;
    } else {
        if (st->f8 != NULL)
            free(st->f8);
        if (st->argv != NULL)
            free(st->argv);
    }
    memset(st, 0, sizeof(*st));
    st->flags |= 1;
    return st;
}

int starter_ctl_init(starter_ctl_t *cfg)
{
    if (cfg == NULL)
        return -1;
    cfg->f50 = 0;
    cfg->f54 = 0;
    cfg->f60 = 0;
    cfg->f68 = 0;
    cfg->f70 = 100.0;
    cfg->next_start = 0;
    starter_create(&cfg->starter);
    pthread_cond_init(&cfg->cond, NULL);
    pthread_mutex_init(&cfg->mutex, NULL);
    cfg->first = 0;
    return 0;
}

static inline int starter_owns_env(starter_t *st)
{
    return !(st->flags & 0x1000000);
}

void starter_free(starter_t *st)
{
    int i = 0;

    if (st == NULL)
        return;
    if (st->f8 != NULL)
        free(st->f8);
    if (st->env != NULL) {
        if (starter_owns_env(st)) {
            for (i = 0; st->env[i] != NULL; i++) {
                if (st->env[i] != NULL) {
                    free(st->env[i]);
                    st->env[i] = NULL;
                }
            }
            free(st->env);
        }
    }
    if (st->argv != NULL) {
        for (i = 0; st->argv[i] != NULL; i++) {
            if (st->argv[i] != NULL) {
                free(st->argv[i]);
                st->argv[i] = NULL;
            }
        }
        free(st->argv);
    }
    if (st->after != NULL) {
        for (i = 0; st->after[i] != NULL; i++) {
            if (st->after[i] != NULL) {
                free(st->after[i]);
                st->after[i] = NULL;
            }
        }
        free(st->after);
    }
    if (st->names != NULL) {
        for (i = 0; st->names[i] != NULL; i++) {
            if (st->names[i] != NULL) {
                free(st->names[i]);
                st->names[i] = NULL;
            }
        }
        free(st->names);
    }
    if (st->console != NULL)
        free(st->console);
}

void starter_dump(void)
{
    starter_t *st = starters.first;
    int i;

    mc_print(0, "-- current process starter list --\n");
    while (st != NULL) {
        if (st->argv != NULL) {
            for (i = 0; st->argv[i] != NULL; i++) {
                if (*st->argv[i] != '\0') {
                    if (i == 0)
                        mc_print(0, "cmd:\t%s\n", st->argv[0]);
                } else {
                    MC_DEBUG(1, 0x10, "empty cmd\n");
                }
            }
        } else {
            MC_DEBUG(1, 0x10, "NULL cmd\n");
        }
        st = st->next;
    }
}

starter_t *starter_find(const char *name, int *pos)
{
    starter_t *st;
    int i;

    if (name != NULL && pos != NULL) {
        st = starters.first;
        *pos = 0;
        while (st != NULL) {
            if (st->names != NULL) {
                for (i = 0; st->names[i] != NULL; i++) {
                    if (st->names[i][0] != '\0' && strcmp(name, st->names[i]) == 0) {
                        MC_DEBUG(3, 0x10, " -> %02d: %s\n", *pos, st->argv[0]);
                        return st;
                    }
                }
            }
            st = st->next;
            (*pos)++;
        }
    }
    return NULL;
}

void starter_sort(void)
{
    starter_t *st = NULL;
    starter_t *prev;
    starter_t *found;
    starter_t *saved_prev;
    int saved_n;
    int pos = 0;
    int n = 0;
    int i;

    st = starters.first;
    prev = st;
    MC_DEBUG(3, 0x10, "-- sorting--\n");
    while (st != NULL) {
        if (st->argv == NULL) {
            if (starters.first == st) {
                starters.first = st->next;
            } else {
                prev->next = st->next;
                starter_free(st);
                st = st->next;
            }
        } else {
            MC_DEBUG(3, 0x10, "cmd: %s\tflags:\t0x%08x\n", st->argv[0], st->flags);
            if (st->after != NULL) {
                saved_prev = prev;
                saved_n = n;
                for (i = 0; st->after[i] != NULL; i++) {
                    if (*st->after[i] != '\0') {
                        found = starter_find(st->after[i], &pos);
                        if (found != NULL && n < pos) {
                            prev->next = st->next;
                            n = pos;
                            st->next = found->next;
                            found->next = st;
                            prev = found;
                            if (st->after[i + 1] == NULL) {
                                st = saved_prev;
                                n = saved_n;
                                break;
                            }
                        }
                    }
                }
            }
            prev = st;
            st = st->next;
            n++;
        }
    }
    for (st = starters.first; st != NULL; st = st->next) {
        if (st->flags & 0x2008) {
            for (i = 0; st->after[i] != NULL; i++) {
                if (*st->after[i] == '\0')
                    break;
                if (*st->after[i] == '/')
                    file_watch_add(st->after[i], (struct startup_item *)st);
            }
        }
    }
}

char *starter_command(int pid)
{
    starter_t *st;
    char *command = NULL;

    for (st = starters.first; st != NULL; st = st->next) {
        if (st->pid == pid) {
            command = st->argv[0];
            break;
        }
    }
    return command;
}

char *starter_getenv(const char *name, int *len, char **env)
{
    char *s;
    int i;

    if (env == NULL)
        env = environ;
    s = env[0];
    if (len != NULL) {
        for (i = 0; s != NULL; s = env[++i]) {
            if (strncmp(s, name, *len) == 0 && s[*len] == '=') {
                s += *len + 1;
                *len = strlen(s);
                return s;
            }
        }
    }
    return NULL;
}

static inline int starter_name_length(const char *p)
{
    int n = 0;

    if (p != NULL) {
        while (isupper(*p) || *p == '_') {
            p++;
            n++;
            if (*p == '\0')
                break;
        }
    }
    return n;
}

int starter_expand(char **argv)
{
    char buf[0x200];
    int len = 0;
    int changed = 0;
    int out = 0;
    int i;
    int n;
    int in;
    char *arg;
    char *p;
    char *value;

    if (argv != NULL) {
        for (i = 0; argv[i] != NULL; i++) {
            arg = argv[i];
            in = 0;
            while (arg[in] != '\0') {
                if (arg[in] != '$') {
                    buf[out] = arg[in];
                    in++;
                    out++;
                    continue;
                }
                in++;
                n = starter_name_length(&arg[in]);
                if (n > 0) {
                    len = n;
                    value = starter_getenv(&arg[in], &len, NULL);
                    if (value == NULL)
                        return -1;
                    memcpy(&buf[out], value, len);
                    out += len;
                    changed++;
                }
                in += n;
            }
            if (changed) {
                p = realloc(argv[i], out);
                if (p == NULL)
                    return -1;
                argv[i] = p;
                buf[out] = '\0';
                memcpy(p, buf, out + 1);
                changed = 0;
            }
            out = 0;
        }
    }
    return 0;
}

static inline int starter_blocked(starter_t *st)
{
    if ((mc_signals & 1) != 1)
        return 1;
    if ((st->flags & 0x40000000) && !(mc_signals & 4))
        return 1;
    if ((st->flags & 0x80000000) && !(mc_signals & 8))
        return 1;
    return 0;
}

int starter_start_pending(void)
{
    unsigned int next = 0xffffffff;
    int pending = 0;
    unsigned int now = mc_time_ms();
    starter_t *st;

    for (st = starters.first; st != NULL; st = st->next) {
        if (!(st->flags & 0x140)) {
            MC_DEBUG(1, 0x10, "    flags %08x, %s\n", st->flags, st->argv[0]);
            if (st->flags & 0x1000) {
                if (st->flags & 0x808001)
                    continue;
            }
            if ((st->flags & 0x10000000) && starter_blocked(st))
                continue;
            if (st->flags & 0x2000) {
                if (file_watch_test() == NULL || (st->flags & 0x2000))
                    continue;
            }
            if (st->env == NULL) {
                st->env = environ;
                st->flags |= 0x1000000;
            }
            if (st->start_time > now) {
                MC_DEBUG(3, 8, "pending %s, t=%09d\n", st->argv[0], st->start_time);
                if (st->start_time < next)
                    next = st->start_time;
                pending++;
                continue;
            }
            if (st->flags & 0x40000) {
                if (st->console != NULL) {
                    if (starter_run(st) != 0) {
                        mc_signals |= 0x4000;
                        st->flags |= 0x800000;
                    }
                } else if (starter_run_dyna(st) != 0) {
                    st->flags |= 0x800000;
                }
            } else {
                if (starter_run_dyna(st) != 0)
                    st->flags |= 0x800000;
            }
        }
    }
    if (next != 0xffffffff && now < next && (next < starters.next_start || starters.next_start <= now))
        starters.next_start = next;
    return pending;
}
