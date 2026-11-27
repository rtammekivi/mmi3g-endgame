#include "cmdline.h"
#include "iomedia.h"
#include "inout.h"

#ifdef __USAGE
%C [options] [cmdfile]...

Options:
  -o output_device
  -O            -- do not attach an output device
  -t graph_type
  -n graph_name -- create a graph instance with that name
  -a graph_name -- attach to an existing graph instance with that name
  -e            -- do not read any events
  -c ctrlpnt    -- attach to ctrlpnt rather than a graph
  -l log_file
  -D name=value -- define a global variable
  -H            -- save command history
#endif

#define SCRIPT_TRAP 0x0001
#define SCRIPT_INTERACTIVE 0x0002
#define SCRIPT_SKIP 0x0004
#define SCRIPT_FAILED 0x0008

#define BLK_REPEAT 0
#define BLK_IF 1

#define IF_OUTER_SKIP 0x0001
#define IF_ELSE 0x0002

struct block {
    int type;
    struct block *next;
    unsigned line;
    unsigned flags;
};

struct repeat {
    struct block b;
    fpos_t pos;
    unsigned count;
};

struct script {
    unsigned flags;
    struct var *vars;
    volatile int interrupted;
    FILE *fp;
    const char *name;
    unsigned line;
    struct block *blocks;
};

struct evtype {
    unsigned type;
    const char *name;
};

static volatile int quitit;
static FILE *thelog;
static uint64_t event_set;
static char clkoff;
static struct timespec clockstart;
static struct script *thescript;

void evlog(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    if (thelog != NULL) {
        va_start(ap, fmt);
        vfprintf(thelog, fmt, ap);
        va_end(ap);
    }
}

static const struct evtype evtypes[] = {
    { IOM_EVENT_INPUT_EOF, "INPUT_EOF" },
    { IOM_EVENT_TIME, "TIME" },
    { IOM_EVENT_TRACK, "TRACK" },
    { IOM_EVENT_STATUS, "STATUS" },
    { IOM_EVENT_FINISHED, "FINISHED" },
    { 6, "VOLUME" },
    { 7, "SCANMODE" },
    { IOM_EVENT_ERROR, "ERROR" },
    { 9, "EQ" },
    { 10, "OUTPUTDEVICE" },
    { 11, "DVD_STATUS" },
    { 12, "VIDEO_STATUS" },
    { 13, "WARNING" },
    { IOM_EVENT_TRACK_INFO, "METADATA" },
};

char *fmtclk(char *buf)
{
    struct timespec now;

    if (clkoff) {
        strcpy(buf, "*");
    } else if (clock_gettime(CLOCK_REALTIME, &now) != 0) {
        strcpy(buf, "???.???");
    } else {
        now.tv_sec -= clockstart.tv_sec;
        if ((now.tv_nsec -= clockstart.tv_nsec) < 0) {
            now.tv_nsec += 1000000000;
            now.tv_sec--;
        }
        snprintf(buf, 15, "%03lu.%03u", now.tv_sec % 31536000, now.tv_nsec / 1000000);
    }
    return buf;
}

static unsigned evdelay = 0;

static void *reader_thread(void *arg)
{
    char clk[16];
    char events[1008];
    iom_status_t status;
    iom_time_t time;
    iom_time_t mdtime;
    sigset_t set;
    int gfd = *(int *)arg;
    int n, err, i, nstrings;
    iom_event_t *e;
    const struct evtype *t;
    iom_track_info_t *info;
    iom_track_metadata_t *md;

    sigfillset(&set);
    pthread_sigmask(SIG_BLOCK, &set, NULL);
    while (!quitit) {
        if ((n = iom_read_events(gfd, events, sizeof events, NULL)) < 0) {
            err = errno;
            if (err == EOVERFLOW) {
                line_lock();
                evlog("iom_read_events: returned EOVERFLOW, some events are lost\n");
                line_unlock();
                continue;
            }
            if (err == EBADF && quitit)
                break;
            line_lock();
            evlog("iom_read_events: %s\n", strerror(err));
            line_unlock();
            break;
        }
        e = (iom_event_t *)events;
        fmtclk(clk);
        line_lock();
        if (e->size > sizeof events) {
            evlog("Event buffer too small for a %u-byte event!\n", e->size);
            line_unlock();
            break;
        }
        do {
            uint64_t *trkid = &e->u.trkid;

            for (t = evtypes; t->type != e->type;) {
                if (++t == evtypes + sizeof evtypes / sizeof evtypes[0]) {
                    t = NULL;
                    break;
                }
            }
            evlog("%s Event %d (%s)", clk, e->type, t != NULL ? t->name : "unknown");
            if (e->size != 8)
                evlog(", %u bytes", e->size);
            switch (e->type) {
            case IOM_EVENT_INPUT_EOF:
            case IOM_EVENT_FINISHED:
                evlog(": track ID = %llu\n", *trkid);
                break;
            case IOM_EVENT_STATUS:
                status = e->u.status;
                evlog(": trk=%llu, state=%u, speed=%d\n", status.trkid, status.state, status.speed);
                break;
            case IOM_EVENT_TIME:
                if (e->size == 40) {
                    time = e->u.time;
                    evlog(": trk=%llu, pos=%lld/%llu, prefetch=%lu/%lu\n", time.trkid, time.cur, time.total,
                          time.prefetch_cur, time.prefetch_total);
                    break;
                }
            case IOM_EVENT_TRACK:
                if (iom_get_time(gfd, &time) < 0) {
                    evlog("; iom_get_time failed(%d)\n", errno);
                    break;
                }
                evlog("; get_time says trk=%llu, cur=%lld, total=%llu\n", time.trkid, time.cur, time.total);
                break;
            case 12: {
                iom_video_status_event_t *v = &e->u.video;

                evlog("WidthxHeight %dx%d, Aspect Ratio %d:%d\n", v->width, v->height, v->aspect_x, v->aspect_y);
                break;
            }
            case 11: {
                iom_dvd_status_event_t *d = &e->u.dvd;

                evlog("Title: %d    Chapter:  %d\n", d->title, d->chapter);
                break;
            }
            case 13:
                evlog(": warning %d, flags 0x%x\n", e->u.warning.warning, e->u.warning.flags);
                break;
            case IOM_EVENT_TRACK_INFO:
                if (e->size == 40) {
                    mdtime = e->u.time;
                    evlog(": trk=%llu, cur=%lld\n", mdtime.trkid, mdtime.cur);
                }
                if ((info = iom_get_track_info(gfd, NULL, NULL)) != NULL) {
                    printf("Track id %llu, ", info->trkid);
                    if (info->format == NULL)
                        printf("no audio info");
                    else
                        printf("audio info: codec='%s', bitrate=%u, %dch %uHz", info->format->codec,
                               info->format->bitrate, info->format->channels, info->format->rate);
                    if (info->metadata == NULL) {
                        puts(", no metadata");
                    } else {
                        md = info->metadata;
                        nstrings = 0;
                        printf("\n  Have metadata, release date = %04u-%02u-%02u:\n", md->year, md->month, md->day);
                        for (i = 0; i < IOM_TRACK_NSTRINGS; i++) {
                            if (md->strings[i] != NULL) {
                                printf("  [%d] -> '%s'\n", i, md->strings[i]);
                                nstrings++;
                            }
                        }
                        if (nstrings == 0)
                            puts("All strings are empty though");
                    }
                    iom_free_track_info(info);
                }
                break;
            default:
                evlog("\n");
                break;
            }
            if (e->type < 64)
                event_set |= 1ULL << e->type;
            n -= (e->size + 7) & ~7;
            e = (iom_event_t *)((char *)e + ((e->size + 7) & ~7));
        } while (n > 7);
        line_unlock();
        if (evdelay != 0)
            delay(evdelay);
    }
    line_lock();
    evlog("%s Reader thread exiting\n", fmtclk(clk));
    quitit = 1;
    line_unlock();
    return NULL;
}

static struct var *globalvars = 0;

static void sighandler(int signo)
{
    if (signo == SIGINT && !(thescript->flags & SCRIPT_INTERACTIVE) && !thescript->interrupted) {
        thescript->interrupted = 1;
    } else {
        line_end();
        signal(signo, SIG_DFL);
        raise(signo);
    }
}

static const struct cmd *findcmd(const char *name, const struct cmd *c)
{
    const char *n;

    for (; (n = c->name) != NULL; c++)
        if (stricmp(name, n) == 0)
            return c;
    return NULL;
}

static char *nextword(char *s)
{
    unsigned char *p = (unsigned char *)s;
    int c;

    while ((c = *p) != '\0' && !isspace(c))
        p++;
    if (c != '\0') {
        *p++ = '\0';
        while ((c = *p) != '\0') {
            if (!isspace(c))
                return (char *)p;
            p++;
        }
    }
    return NULL;
}

static char *getvar(const char *name)
{
    char *v;

    if ((v = var_get(&thescript->vars, name)) == NULL)
        v = var_get(&globalvars, name);
    return v;
}

static char *replace(char *s)
{
    char *name;

    if (*s == '%' && *++s != '%') {
        name = s;
        if ((s = getvar(name)) == NULL && !(thescript->flags & SCRIPT_SKIP)) {
            if (thescript->flags & SCRIPT_INTERACTIVE)
                printf("No such variable (%%%s)\n", name);
            else
                evlog("Command error: variable '%%%s' undefined in file %s, line %u\n", name, thescript->name,
                      thescript->line);
        }
    }
    return s;
}

static const struct cmd internal_cmds[];

static int process_line(int gfd, char *line)
{
    struct arg args[MAXARGS];
    char clk[16];
    iom_error_info_t info;
    char *end;
    unsigned char *p = (unsigned char *)line;
    const struct cmd *cmd;
    const char *fmt;
    struct arg *arg;
    char *word;
    unsigned nargs, i;
    unsigned char c;
    int skip, ret, err;
    int *errp;

    while (isspace(c = *p))
        p++;
    if (c == '\0')
        return 0;
    if (c == '#') {
        if (thelog != NULL)
            fprintf(thelog, "%s\n", p);
        return 0;
    }
    skip = thescript->flags & SCRIPT_SKIP;
    args[0].str = (char *)p;
    p = (unsigned char *)nextword((char *)p);
    if ((cmd = findcmd(args[0].str, internal_cmds)) == NULL && (cmd = findcmd(args[0].str, api_cmds)) == NULL) {
        if ((thescript->flags |= SCRIPT_FAILED) & SCRIPT_INTERACTIVE)
            printf("Unknown command '%s'; type 'help' for instructions\n", args[0].str);
        else
            evlog("Command error: unknown command '%s' in file '%s', line %u\n", args[0].str, thescript->name,
                  thescript->line);
        return -1;
    }
    nargs = 0;
    if ((fmt = cmd->args) != NULL) {
        arg = args;
        while ((c = *fmt++) != '\0') {
            arg++;
            if (c == '*') {
                if (p == NULL) {
                    arg->str = NULL;
                } else {
                    if ((arg->str = replace((char *)p)) == NULL && !skip)
                        return -1;
                    p = NULL;
                    nargs++;
                }
                continue;
            }
            if (p == NULL) {
                if ((thescript->flags |= SCRIPT_FAILED) & SCRIPT_INTERACTIVE)
                    printf("'%s' needs more arguments (%s)!\n", args[0].str, cmd->args);
                else
                    evlog("Command error: too few arguments to '%s' in file '%s', line %u\n", args[0].str,
                          thescript->name, thescript->line);
                return -1;
            }
            nargs++;
            word = (char *)p;
            p = (unsigned char *)nextword(word);
            if ((arg->str = replace(word)) == NULL) {
                if (!skip)
                    return -1;
                continue;
            }
            if (c == 's')
                continue;
            arg->num = strtoll(arg->str, &end, 0);
            if ((end == arg->str || *end != '\0' || (c == 'u' && arg->num < 0)) && (!skip || arg->str == word)) {
                if ((thescript->flags |= SCRIPT_FAILED) & SCRIPT_INTERACTIVE)
                    printf("Argument #%u needs to be an %s\n", arg - args, c == 'i' ? "integer" : "unsigned integer");
                else
                    evlog("Command error: argument #%u to '%s' needs to be an %s in file %s, line %u\n", arg - args,
                          args[0].str, c == 'i' ? "integer" : "unsigned integer", thescript->name, thescript->line);
                return -1;
            }
            arg->str = NULL;
        }
    }
    if (p != NULL) {
        if ((thescript->flags |= SCRIPT_FAILED) & SCRIPT_INTERACTIVE)
            printf("Too many arguments\n");
        else
            evlog("Command error: too many arguments to '%s' in file '%s', line %u\n", args[0].str, thescript->name,
                  thescript->line);
        return -1;
    }
    if (thelog != NULL && !(cmd->flags & CMD_NOLOG)) {
        putc(skip ? '!' : '>', thelog);
        for (i = 0; i <= nargs; i++) {
            if (args[i].str != NULL)
                fprintf(thelog, " %s", args[i].str);
            else
                fprintf(thelog, " %lld", args[i].num);
        }
        putc('\n', thelog);
    }
    if (!skip || (cmd->flags & CMD_BLOCK)) {
        if ((ret = cmd->func(gfd, args, fmtclk(clk))) != 0) {
            if (!(cmd->flags & CMD_API)) {
                evlog("%s Command '%s' returned %d\n", fmtclk(clk), args[0].str, ret);
            } else {
                errp = &errno;
                err = *errp;
                evlog("%s Command '%s' returned %d, errno=%d\n", fmtclk(clk), args[0].str, ret, err);
                if (err == EIO) {
                    if (iom_get_error_info(gfd, &info) != 0) {
                        printf(" ... but iom_get_error_info() failed (%d)\n", *errp);
                    } else {
                        printf(" ... iom_get_error_info() reports iom_errno=0x%X value_type=%u value=%llu",
                               info.iom_errno, info.value_type, info.value);
                        if (info.value > 9)
                            printf(" (0x%llX)", info.value);
                        putchar('\n');
                    }
                }
            }
            thescript->flags |= SCRIPT_FAILED;
            return -1;
        }
    }
    thescript->flags &= ~SCRIPT_FAILED;
    return 0;
}

static int linedelay = 1;

static int process_file(int gfd, const char *name)
{
    char buf[1024];
    FILE *fp;
    char *p;
    struct block *b, *next;
    int ret;

    if ((fp = fopen(name, "r")) == NULL) {
        printf("Can't open '%s' (%s)\n", name, strerror(errno));
        ret = -1;
    } else {
        struct script *old = thescript;
        struct script s = { SCRIPT_TRAP };

        thescript = &s;
        s.fp = fp;
        s.name = name;
        ret = 0;
        while (!quitit) {
            if (fgets(buf, sizeof buf, fp) == NULL) {
                for (b = s.blocks; b != NULL; ) {
                    next = b;
                    evlog("Unfinished %s block in file '%s' (starting line %u)\n", !b->type ? "repeat" : "if", name,
                          b->line);
                    b = b->next;
                    free(next);
                    ret = -1;
                }
                break;
            }
            s.line++;
            if ((p = strchr(buf, '\n')) != NULL) {
                if (p != buf && p[-1] == '\r')
                    p--;
                *p = '\0';
            }
            if (process_line(gfd, buf) != 0 && (s.flags & SCRIPT_TRAP)) {
                evlog("Aborting file '%s' due to command failure on line %u\n", name, s.line);
                ret = -1;
                break;
            }
            if (s.interrupted) {
                evlog("Aborting file '%s' at line %u due to a signal\n", name, s.line);
                ret = -1;
                break;
            }
            if (linedelay != 0 && !(s.flags & SCRIPT_SKIP)) {
                line_unlock();
                delay(linedelay);
                line_lock();
            }
        }
        fclose(fp);
        while (s.blocks != NULL) {
            struct block *t = s.blocks;

            s.blocks = t->next;
            free(t);
        }
        thescript = old;
        var_delset(&s.vars);
    }
    return ret;
}

static void guess_fun(struct completion *c)
{
    static char buf[32];
    unsigned start, end, len, mlen, nmatch, i;
    int ch;
    register const short *lt asm("r6");
    char *s, *q, *match;
    register char *p asm("r7");
    const char *name;
    const struct cmd *cmd;

    start = end = c->pos;
    s = p = c->line + start;
    while (start != 0 && !isspace((unsigned char)s[-1])) {
        s--;
        start--;
    }
    while (*p != '\0' && !isspace((unsigned char)*p)) {
        p++;
        end++;
    }
    if ((len = end - start) == 0)
        return;
    for (q = c->line; q != s && isspace((unsigned char)*q); q++)
        ;
    if (q != s)
        return;
    match = NULL;
    nmatch = 0;
    mlen = 0;
    for (cmd = api_cmds - 1; (name = (++cmd)->name) != NULL;) {
        if (strncasecmp(name, s, len) != 0)
            continue;
        nmatch++;
        if (match == NULL) {
            match = (char *)name;
            mlen = strlen(match);
        } else {
            for (i = len; i < mlen && (ch = (unsigned char)match[i]) != '\0'
                          && (lt = _Tolotab)[ch] == lt[(unsigned char)name[i]];
                 i++)
                ;
            mlen = i;
        }
    }
    if (nmatch == 0 || mlen < len)
        return;
    if (nmatch == 1 && mlen < sizeof buf) {
        memcpy(buf, match, mlen);
        buf[mlen] = ' ';
        if (c->line[end] == ' ')
            end++;
        mlen++;
        match = buf;
    }
    c->pos = start;
    c->ndelete = end - start;
    c->insert = match;
    c->ninsert = mlen;
}

static void be_interactive(int gfd)
{
    struct script s = { SCRIPT_INTERACTIVE, NULL, 0, stdin, "(stdin)" };
    char *line;

    thescript = &s;
    while (!quitit && (line = line_read(guess_fun)) != NULL) {
        s.line++;
        process_line(gfd, line);
    }
}

static int mysleep(int gfd, struct arg *a, const char *prefix)
{
    char clk[16];

    line_unlock();
    delay(a[1].num);
    line_lock();
    if (thescript != NULL && thescript->interrupted) {
        evlog("%s %s: interrupted\n", fmtclk(clk), a[0].str);
        return -1;
    }
    return 0;
}

static int expect(int gfd, struct arg *a, const char *prefix)
{
    static const char badeventmsg[] = "Bad event number in '%s'\n";
    static const char prfx[] = "IOM_EV_";
    char clk[16];
    char *end;
    unsigned timeout = a[1].num;
    char *s = a[2].str;
    char *e;
    uint64_t mask;
    unsigned ev, n;
    unsigned char c;
    const struct evtype *t;

    if (s == NULL) {
        mask = -1;
    } else {
        mask = 0;
        for (;;) {
            if (isdigit((unsigned char)*s)) {
                if ((ev = strtoul(s, &end, 0)) > 63) {
                    evlog(badeventmsg, s);
                    return -1;
                }
                e = end;
            } else {
                t = evtypes;
                for (e = s; (c = *e) == '_' || isalpha(c); e++)
                    ;
                if (memcmp(s, prfx, sizeof prfx - 1) == 0)
                    s += sizeof prfx - 1;
                n = e - s;
                while (memcmp(t->name, s, n) != 0 || t->name[n] != '\0') {
                    if (++t == evtypes + sizeof evtypes / sizeof evtypes[0]) {
                        evlog(badeventmsg, s);
                        return -1;
                    }
                }
                ev = t->type;
            }
            if (mask & 1ULL << ev) {
                evlog("Event %u listed twice\n", ev);
                return -1;
            }
            mask |= 1ULL << ev;
            if (*e == '\0')
                break;
            if (*e == '+' || *e == ',') {
                s = e + 1;
                continue;
            }
            evlog(badeventmsg, s);
            return -1;
        }
    }
    event_set = 0;
    evlog("%s Waiting for some events\n", prefix);
    line_unlock();
    for (;;) {
        if (event_set & mask) {
            fmtclk(clk);
            line_lock();
            evlog("%s %s: got an event\n", clk, a[0].str);
            return 0;
        }
        n = timeout > 20 ? 20 : timeout;
        delay(n);
        if (thescript != NULL && thescript->interrupted) {
            fmtclk(clk);
            line_lock();
            evlog("%s %s: interrupted\n", clk, a[0].str);
            return -1;
        }
        if ((timeout -= n) == 0) {
            fmtclk(clk);
            line_lock();
            evlog("%s %s: timed out\n", clk, a[0].str);
            return -1;
        }
    }
}

static int quit(int gfd, struct arg *a, const char *prefix)
{
    quitit = 1;
    return 0;
}

static int list(int gfd, struct arg *a, const char *prefix)
{
    const struct cmd *c;
    const char *name, *args;
    int col = 0, n;

    for (c = api_cmds; (name = c->name) != NULL; c++) {
        args = c->args != NULL ? c->args : "";
        n = printf("%s(%s)", name, args);
        if (++col == 3) {
            putchar('\n');
            col = 0;
        } else {
            printf("%*s", 25 - n, "");
        }
    }
    if (col != 0)
        putchar('\n');
    return 0;
}

static int help(int gfd, struct arg *a, const char *prefix)
{
    const struct cmd *c;
    const char *name;

    puts("Control commands:");
    for (c = internal_cmds; (name = c->name) != NULL; c++)
        printf("%10s %s\n", name, c->help);
    puts("Commands to call io-media API:");
    list(gfd, a, prefix);
    puts("Argument types: s=string, i=signed, u=unsigned\nArguments, if any, must be space-separated");
    return 0;
}

static int execfile(int gfd, struct arg *a, const char *prefix)
{
    process_file(gfd, a[1].str);
    return 0;
}

static int setdelay(int gfd, struct arg *a, const char *prefix)
{
    linedelay = a[1].num;
    return 0;
}

static int openlogfile(int gfd, struct arg *a, const char *prefix)
{
    FILE *fp;

    if ((fp = fopen(a[1].str, "w")) == NULL) {
        printf("Can't open: %s\n", strerror(errno));
        return -1;
    }
    if (thelog != NULL)
        fclose(thelog);
    thelog = fp;
    return 0;
}

static int closelogfile(int gfd, struct arg *a, const char *prefix)
{
    int ret = 0;

    if (thelog != NULL) {
        if ((ret = fclose(thelog)) != 0)
            printf("Error closing log file (%s)\n", strerror(errno));
        thelog = NULL;
    }
    return ret;
}

static int shell(int gfd, struct arg *a, const char *prefix)
{
    return system(a[1].str != NULL ? a[1].str : "exec ${SHELL:-/bin/sh}");
}

static int echo(int gfd, struct arg *a, const char *prefix)
{
    printf("%s\n", a[1].str != NULL ? a[1].str : "");
    return 0;
}

static int onoff(struct arg *a)
{
    if (strcasecmp(a[1].str, "on") == 0)
        return 1;
    if (strcasecmp(a[1].str, "off") == 0)
        return 0;
    evlog("The argument to '%s' must be either ON or OFF, not '%s'\n", a[0].str, a[1].str);
    return -1;
}

static int settrap(int gfd, struct arg *a, const char *prefix)
{
    unsigned flags;
    int on;

    if ((on = onoff(a)) < 0)
        return -1;
    flags = thescript->flags;
    if (on)
        flags |= SCRIPT_TRAP;
    else
        flags &= ~SCRIPT_TRAP;
    if (thescript != NULL)
        thescript->flags = flags;
    else
        evlog("Command '%s' ignored in interactive mode\n", a[0].str);
    return 0;
}

static int setclock(int gfd, struct arg *a, const char *prefix)
{
    int on;

    if ((on = onoff(a)) < 0)
        return -1;
    clkoff = on == 0;
    return 0;
}

static int setvar(struct var **set, struct arg *a)
{
    const char *value = a[2].str != NULL ? a[2].str : "";

    return var_set(set, a[1].str, value);
}

static int globalvar(int gfd, struct arg *a, const char *prefix)
{
    return setvar(&globalvars, a);
}

static int localvar(int gfd, struct arg *a, const char *prefix)
{
    return setvar(&thescript->vars, a);
}

static struct block *newblk(size_t size)
{
    struct block *b;

    if ((b = malloc(size)) == NULL) {
        evlog("No memory\n");
    } else {
        b->next = thescript->blocks;
        b->line = thescript->line;
        thescript->blocks = b;
    }
    return b;
}

static void endblk(struct block *b)
{
    thescript->blocks = b->next;
    free(b);
}

static int repeatstart(int gfd, struct arg *a, const char *prefix)
{
    fpos_t pos;
    struct repeat *r;

    if (a[1].num <= 0) {
        evlog("Loop must run at least once\n");
    } else if (thescript->flags & SCRIPT_INTERACTIVE) {
        evlog("Loops are only supported in scripts \n");
    } else if (fgetpos(thescript->fp, &pos) != 0) {
        evlog("Can't start a loop (%s)\n", strerror(errno));
    } else if ((r = (struct repeat *)newblk(sizeof *r)) != NULL) {
        r->b.type = BLK_REPEAT;
        r->pos = pos;
        if (thescript->flags & SCRIPT_SKIP) {
            r->count = 1;
        } else {
            r->count = a[1].num;
            evlog("Looping %u times (this is line %u)\n", r->count, r->b.line);
            if (thescript->flags & SCRIPT_INTERACTIVE)
                printf("Type 'loop' to end the repeat block\n");
        }
        return 0;
    }
    return -1;
}

static int repeatend(int gfd, struct arg *a, const char *prefix)
{
    struct block *b = thescript->blocks;
    struct repeat *r;

    if (b == NULL || b->type != BLK_REPEAT) {
        evlog("'%s' outside a repeat block!\n", a[0].str);
    } else {
        r = (struct repeat *)b;
        if (--r->count == 0) {
            if (!(thescript->flags & SCRIPT_SKIP))
                evlog("Repeat loop done\n");
            endblk(b);
            return 0;
        }
        if (fsetpos(thescript->fp, &r->pos) != 0) {
            evlog("Can't go back to line %u (%s)\n", r->b.line, strerror(errno));
            endblk(b);
        } else {
            evlog("Going back to line %u (%u more iterations)\n", r->b.line, r->count);
            return 0;
        }
    }
    return -1;
}

static int newcondblk(int cond)
{
    struct block *b;

    if ((b = newblk(sizeof *b)) == NULL)
        return -1;
    b->type = BLK_IF;
    if (thescript->flags & SCRIPT_SKIP) {
        b->flags = IF_OUTER_SKIP;
    } else {
        b->flags = 0;
        if (cond) {
            if (thescript->flags & SCRIPT_INTERACTIVE)
                printf("Condition is true; type 'fi' to end the conditional block\n");
        } else {
            if ((thescript->flags |= SCRIPT_SKIP) & SCRIPT_INTERACTIVE)
                printf("Condition is false; type 'fi' to end the conditional block\n");
        }
    }
    return 0;
}

static int ifdefstart(int gfd, struct arg *a, const char *prefix)
{
    return newcondblk(getvar(a[1].str) != NULL);
}

static int ifndefstart(int gfd, struct arg *a, const char *prefix)
{
    return newcondblk(getvar(a[1].str) == NULL);
}

static int condstart(int gfd, struct arg *a, const char *prefix)
{
    const char *s = a[1].str;
    unsigned want;

    if (s == NULL || strcasecmp(s, "ok") == 0) {
        want = 0;
    } else if (strcasecmp(s, "error") == 0) {
        want = SCRIPT_FAILED;
    } else {
        evlog("Argument to %s must be either 'ok' or 'error'\n", a[0].str);
        return -1;
    }
    return newcondblk((thescript->flags & SCRIPT_FAILED) == want);
}

static int condelse(int gfd, struct arg *a, const char *prefix)
{
    struct block *b = thescript->blocks;

    if (b == NULL || b->type != BLK_IF) {
        evlog("'%s' outside an if block!\n", a[0].str);
    } else if (b->flags & IF_ELSE) {
        evlog("Double '%s' in an if block!\n", a[0].str);
    } else {
        if (!((b->flags |= IF_ELSE) & IF_OUTER_SKIP))
            thescript->flags ^= SCRIPT_SKIP;
        return 0;
    }
    return -1;
}

static int condend(int gfd, struct arg *a, const char *prefix)
{
    struct block *b = thescript->blocks;

    if (b == NULL || b->type != BLK_IF) {
        evlog("'%s' outside an if block!\n", a[0].str);
        return -1;
    }
    if (!(b->flags & IF_OUTER_SKIP))
        thescript->flags &= ~SCRIPT_SKIP;
    endblk(b);
    return 0;
}

static const struct cmd internal_cmds[] = {
    { "quit", NULL, quit, "         exit from the program", 0 },
    { "shell", "*", shell, "[cmd]    execute a shell or a shell command", 0 },
    { "echo", "*", echo, "[text]   print out a line of text", 0 },
    { "list", NULL, list, "         list all available API functions", CMD_NOLOG },
    { "help", NULL, help, "         explain all commands", CMD_NOLOG },
    { "sleep", "u", mysleep, "n        delay for n milliseconds", 0 },
    { "expect", "u*", expect, "n ev...  wait for an event for up to n ms", 0 },
    { "file", "s", execfile, "file     read commands from a file", 0 },
    { "log", "s", openlogfile, "file     open a log file", CMD_NOLOG },
    { "nolog", NULL, closelogfile, "         close a log file", CMD_NOLOG },
    { "setdelay", "u", setdelay, "delay    set delay between commands from a file", 0 },
    { "trap", "s", settrap, "on|off   abort processing the file if a command fails", 0 },
    { "clock", "s", setclock, "on|off   switch the logging of current time on or off", 0 },
    { "repeat", "u", repeatstart, "n        repeat a block script n times", CMD_BLOCK },
    { "loop", NULL, repeatend, "         end of a repeat block", CMD_BLOCK },
    { "if", "s", condstart, "ok|error start a conditional block", CMD_BLOCK },
    { "ifdef", "s", ifdefstart, "name     start a conditional block", CMD_BLOCK },
    { "ifndef", "s", ifndefstart, "name     start a conditional block", CMD_BLOCK },
    { "else", NULL, condelse, "         start the 'else' part of a conditional block", CMD_BLOCK },
    { "fi", NULL, condend, "         end of a conditional block", CMD_BLOCK },
    { "local", "s*", localvar, "name val define a local variable", 0 },
    { "global", "s*", globalvar, "name val define a global variable", 0 },
    { NULL },
};

int main(int argc, char *argv[])
{
    char clk[16];
    pthread_t tid;
    int gfd;
    char *type = "trackplayer";
    char *name = "cmdlinetest";
    char *what = "graph";
    char *ctrlpnt = NULL;
    char *output = "/dev/snd/pcmPreferredp";
    static const char historyfile[] = "testapp-cmdline.history";
    int ret = 1;
    unsigned flags = 0;
    int c, outid;
    char *eq;

    line_readhistory(historyfile);
    while ((c = getopt(argc, argv, "a:c:d:D:l:n:o:t:eOH")) != -1) {
        switch (c) {
        case 'o':
            output = optarg;
            break;
        case 'D':
            if ((eq = strchr(optarg, '=')) == NULL) {
                fprintf(stderr, "Need a value for the variable '%s'\n", optarg);
                return 1;
            }
            *eq = '\0';
            if (var_set(&globalvars, optarg, eq + 1) != 0) {
                fputs("No memory\n", stderr);
                return 1;
            }
            *eq = '=';
            break;
        case 'd':
            evdelay = atoi(optarg);
            break;
        case 't':
            type = optarg;
            ctrlpnt = NULL;
            break;
        case 'c':
            what = "ctrlpnt";
            type = NULL;
            ctrlpnt = optarg;
            break;
        case 'n':
            name = optarg;
            break;
        case 'e':
            flags |= IOM_OPEN_WRONLY;
            break;
        case 'a':
            flags |= IOM_OPEN_EXISTING | IOM_OPEN_NOGRAPHCHECK;
            name = optarg;
            output = NULL;
            break;
        case 'O':
            output = NULL;
            break;
        case 'l':
            if ((thelog = fopen(optarg, "w")) == NULL) {
                perror(optarg);
                return 1;
            }
            break;
        case '?':
            return 1;
        }
    }
    line_begin();
    signal(SIGINT, sighandler);
    signal(SIGTERM, sighandler);
    line_lock();
    clock_gettime(CLOCK_REALTIME, &clockstart);
    if (ctrlpnt != NULL) {
        if ((gfd = iom_open_ctrlpnt(ctrlpnt, flags)) < 0) {
            perror("iom_open_ctrlpnt");
        } else {
            evlog("%s Opened ctrlpnt '%s'\n", fmtclk(clk), ctrlpnt);
            pthread_create(&tid, NULL, reader_thread, &gfd);
        }
    } else if ((gfd = iom_create_graph(type, name, flags)) < 0) {
        perror("iom_create_graph");
    } else {
        if (flags & IOM_OPEN_EXISTING)
            evlog("%s Attached to graph '%s/%s'\n", fmtclk(clk), type, name);
        else
            evlog("%s Created graph '%s/%s'\n", fmtclk(clk), type, name);
        if (!(flags & IOM_OPEN_WRONLY))
            pthread_create(&tid, NULL, reader_thread, &gfd);
        if (output != NULL && (outid = iom_attach_output_to_graph(gfd, output)) < 0) {
            evlog("iom_attach_output_to_graph('%s') failed(%d)\n", output, errno);
            iom_destroy_graph(gfd);
            gfd = -1;
        } else if (output != NULL) {
            evlog("%s Attached output '%s', ID=%d\n", fmtclk(clk), output, outid);
        } else if (!(flags & IOM_OPEN_EXISTING)) {
            evlog("Not attached output\n");
        }
    }
    if (gfd >= 0) {
        while (optind < argc && process_file(gfd, argv[optind++]) == 0)
            ;
        be_interactive(gfd);
        ret = 0;
        evlog("%s Destroying the graph...\n", fmtclk(clk));
        quitit = 1;
        iom_destroy_graph(gfd);
        if (ctrlpnt == NULL && !(flags & IOM_OPEN_EXISTING)) {
            evlog("%s Waiting for the reader thread\n", fmtclk(clk));
            line_unlock();
            pthread_join(tid, NULL);
        } else {
            line_unlock();
        }
    }
    line_end();
    if (historyfile != NULL)
        line_savehistory(historyfile);
    return ret;
}
