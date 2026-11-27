#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "proc_utils.h"

#ifdef __USAGE

Usage:
 	motif v1.0 - dump MoCCA thread names or append threadnames to kevfile
	
	by SPOT group
	
	motif -p (pid | process_name) [-p ...] [-f filename]
	
	or
	
	motif -k (kevfile) -m (motif data file)
	
	Options:
	   -p pid|name   - pid or name of the proccess you want to dump
	   -f filename   - dump threadnames into filename
	   -k kevfile    - kernel trace file
	   -m motiffile  - file with the dump of MoCCA thread names
       
#endif

#define MAX_PIDS 10

int pids[MAX_PIDS + 1];
static char *motiffile;
static char *kevfile;
static FILE *out = stdout;

void usage(void)
{
    printf("\nUsage:\n");
    printf("   motif v1.0 - dump MoCCA thread names or append threadnames to kevfile\n\n");
    printf("   by SPOT group\n\n");
    printf("   motif -p (pid | process_name) [-p ...] [-f filename]\n");
    printf("   or\n");
    printf("   motif -k (kevfile) -m (motif output file)\n\n");
    printf("   Options:\n");
    printf("      -p pid|name   - pid or name of the proccess you want to dump\n");
    printf("      -f filename   - dump threadnames into filename\n");
    printf("      -k kevfile    - kernel trace file\n");
    printf("      -m motiffile  - file with the dump of MoCCA thread names\n");
}

int parse_args(int argc, char *argv[])
{
    int ret = 0;
    int npids;
    int c;
    int pid;

    memset(pids, 0, sizeof(pids));
    npids = 0;
    while ((c = getopt(argc, argv, "f:p:k:m:")) != -1) {
        switch (c) {
        case 'f':
            if ((out = fopen(optarg, "w+")) == NULL) {
                printf("motif: %s - %s\n", optarg, strerror(errno));
                out = stdout;
            } else {
                rewind(out);
            }
            break;
        case 'p':
            pid = strtoul(optarg, NULL, 0);
            if (pid < 2)
                pid = get_pid_for_name(optarg, 0);
            if (npids >= MAX_PIDS || pid == -1)
                printf("motif: ignore '-p %s'\n", optarg);
            else
                pids[npids++] = pid;
            break;
        case 'k':
            kevfile = strdup(optarg);
            break;
        case 'm':
            motiffile = strdup(optarg);
            break;
        default:
            ret = -EINVAL;
            break;
        }
    }
    if (npids == 0) {
        if (kevfile == NULL || motiffile == NULL) {
            usage();
            ret = -EINVAL;
        }
    } else if (npids > 0 && (kevfile != NULL || motiffile != NULL)) {
        usage();
        ret = -E2BIG;
    }
    return ret;
}

int trace_thread_name(int pid, int tid, char *name)
{
    struct {
        int pid;
        int tid;
        char name[128];
    } ev;
    size_t len;
    size_t n;
    size_t r;

    getpid();
    ev.pid = pid;
    ev.tid = tid - 1;
    len = strlen(name);
    if (len > sizeof(ev.name) - 1)
        len = sizeof(ev.name) - 1;
    memset(ev.name, 0, sizeof(ev.name));
    strncpy(ev.name, name, len);
    n = len + 9;
    r = n % 4;
    return TraceEvent(_NTO_TRACE_INSERTCCLASSEVENT, _TRACE_PR_TH_C >> 10, _TRACE_PR_TH_NAME_T, &ev, n / 4 + (r ? 1 : 0));
}

int dump_thread_names(int *pids)
{
    int ret = 0;
    int nthreads = 0;
    char *name;
    char **names;
    int nprocs;
    int i;
    int *pid;

    if (*pids != 0) {
        pid = pids;
        do {
            int p = *pid;

            name = get_name_for_pid(p, 0);
            if (p < 2 || name == NULL) {
                printf("pid/name '%s', is not valid\n", optarg);
                ret = -1;
            } else {
                nprocs = get_num_threads(p, &nthreads);
                names = malloc(nthreads * sizeof(char *));
                if (out != stdout) {
                    fprintf(out, "\nmotif v1.0 - dump MoCCA thread names or append threadnames to kevfile\n\n");
                    fprintf(out, "by SPOT group\n\n");
                }
                fprintf(out, "Target pid %d (%s) with %d threads\n", p, name, nprocs);
                if (get_thread_names(p, names, nthreads) == nthreads) {
                    for (i = 0; i < nthreads; i++) {
                        if (names[i] != NULL) {
                            __getset_thread_name(p, i + 1, names[i], strlen(names[i]), NULL, 0);
                            trace_thread_name(p, i + 1, names[i]);
                            fprintf(out, "%3d - %s\n", i + 1, names[i]);
                        } else {
                            fprintf(out, "%3d - not started\n", i + 1);
                            ret = -3;
                        }
                    }
                } else {
                    printf("get_thread_names(): error number of threads\n");
                }
                free(names);
            }
            pid++;
        } while (*pid != 0);
    }
    printf("done.\n");
    return ret;
}

int mokev(void)
{
    char line[1024];
    char header[19];
    char pad[16];
    int data[2];
    int pid;
    int begin;
    int time;
    int ret;
    int end;
    int cont;
    int padlen;
    int i;
    char c;
    FILE *kev;
    FILE *mot;
    char *s;
    char *tok;
    char *name;
    int tid;
    int len;
    int off;

    time = ret = pid = len = 0;
    i = 0;
    strcpy(header, "TRACE_HEADER_END::");
    padlen = 0;
    if ((kev = fopen(kevfile, "rb")) == NULL) {
        printf("mokev: %s - %s\n", kevfile, strerror(errno));
        exit(1);
    }
    while ((c = getc(kev)) != EOF) {
        if (header[i] != c) {
            i = 0;
        } else if (++i == 18) {
            padlen = (16 - ftell(kev) % 16) % 16;
            break;
        }
    }
    off = -padlen;
    time = fseek(kev, off - 16, SEEK_END);
    ftell(kev);
    fread(data, 8, 1, kev);
    time = data[1];
    fclose(kev);
    if ((mot = fopen(motiffile, "r")) == NULL) {
        printf("mokev: %s - %s\n", motiffile, strerror(errno));
        exit(1);
    }
    if ((kev = fopen(kevfile, "rb+")) == NULL) {
        printf("mokev: %s - %s\n", kevfile, strerror(errno));
        exit(1);
    }
    fseek(kev, off, SEEK_END);
    begin = _TRACE_STRUCT_CB | _TRACE_PR_TH_C | _TRACE_PR_TH_NAME_T;
    cont = _TRACE_STRUCT_CC | _TRACE_PR_TH_C | _TRACE_PR_TH_NAME_T;
    end = _TRACE_STRUCT_CE | _TRACE_PR_TH_C | _TRACE_PR_TH_NAME_T;
    while (fgets(line, sizeof(line), mot) != NULL) {
        s = line;
        tok = strtok(s, "\r\n");
        while (tok != NULL && pid == 0) {
            if (strstr(tok, "Target pid") != NULL) {
                sscanf(tok, "Target pid %d", &pid);
                printf("pid %d\n", pid);
            }
            s = NULL;
            tok = strtok(s, "\r\n");
        }
        if (pid != 0) {
            while (tok != NULL) {
                tid = atoi(tok);
                if (tid > 0) {
                    name = strchr(tok, '-') + 2;
                    printf("tid %d - %s\n", tid, name);
                    len = strlen(name) + 1;
                    data[0] = pid;
                    data[1] = tid - 1;
                    fwrite(&begin, 4, 1, kev);
                    fwrite(&time, 4, 1, kev);
                    fwrite(data, 8, 1, kev);
                    while (len > 0) {
                        fwrite(len <= 8 ? &end : &cont, 4, 1, kev);
                        fwrite(&time, 4, 1, kev);
                        memset(data, 0, sizeof(data));
                        memcpy(data, name, len > sizeof(data) ? sizeof(data) : len);
                        len -= 8;
                        name += 8;
                        fwrite(data, 8, 1, kev);
                    }
                }
                tok = strtok(NULL, "\r\n");
            }
        }
    }
    if (pid != 0) {
        memset(pad, 0, sizeof(pad));
        fwrite(pad, padlen, 1, kev);
    } else {
        printf("mokev: found no pid in motif output\n");
        ret = -EINVAL;
    }
    fclose(mot);
    fclose(kev);
    printf("done.\n");
    return ret;
}

int main(int argc, char *argv[])
{
    int ret;

    printf("\nmotif v1.0 - dump MoCCA thread names or append threadnames to kevfile\n\n");
    printf("by SPOT group\n\n");
    if (parse_args(argc, argv) < 0)
        exit(1);
    if (pids[0] != 0)
        ret = dump_thread_names(pids);
    else
        ret = mokev();
    if (ret != 0) {
        printf("motif: error(s) occured\n");
        usage();
    }
    return ret;
}
