#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "conn.h"
#include "mc_log.h"

extern sigset_t signal_block_mask __asm__("d_080603bc");

int source_set_thread(pthread_t thread, int source, int limit) __asm__("FUN_080464c0");
int multicons_output(conn_t *conn, const char *data, int size, int channel, int a, int b) __asm__("FUN_08045f40");
void *slog_thread(mc_config_t *config) __asm__("FUN_08055320");

void *slog_thread(mc_config_t *config)
{
    int fd;
    conn_t *conn = config->conns[0];
    int buf[0x1000];
    char line[0x800];
    char date[24];
    time_t sec;
    int *p;
    unsigned int n;

    pthread_sigmask(SIG_SETMASK, &signal_block_mask, NULL);
    fd = open("/dev/slog", O_RDONLY);
    if (fd < 0) {
        mc_print(0, "FAILED to open syslog\n");
        return NULL;
    }
    source_set_thread(pthread_self(), 1, 0x2000);
    while (1) {
        if (!(conn->flags & 10)) {
            delay(2000);
            continue;
        }
        while (1) {
            n = read(fd, buf, sizeof(buf));
            if (n == -1) {
                if (errno != EAGAIN)
                    mc_print(0, "SysinfoThread: fd %d, %s\n", strerror(errno));
                break;
            }
            n /= sizeof(int);
            if (n == 0)
                break;
            for (p = buf; p < buf + n;) {
                int text;
                char *data;
                char *end;
                int minor;
                int major;
                int len;
                int offset;
                int length;
                int size = 0;
                int i;
                int ms;
                int nints;
                int severity;

                len = 30;
                major = p[1] & 0xfffff;
                minor = (p[1] >> 20) & 0xfff;
                nints = (p[0] >> 16) & 0xff;
                severity = p[0] & 7;
                text = p[0] & 8;
                sec = p[2];
                ms = (p[0] >> 4) & 0x3ff;
                if (text)
                    len += strlen((char *)&p[3]);
                strftime(date, 20, "%h %d %T", localtime(&sec));
                size += snprintf(line + size, sizeof(line) - size, "%s.%03d\t%d %05d %02d ", date, ms, severity, major,
                                 minor);
                if (len > 30) {
                    nints--;
                    data = (char *)&p[3];
                    offset = nints * 4;
                    end = data + offset;
                    for (i = 0; i < 4; i++, end++) {
                        if (*end == '\0')
                            break;
                    }
                    length = offset + i;
                    if (length > (int)sizeof(line) - size || length < 0) {
                        mc_print(0, "SLOG MESSAGE TOO LONG(%d), skipping\n", length);
                        break;
                    }
                    memcpy(line + size, data, length);
                    size += length;
                    line[size] = '\n';
                    size++;
                }
                multicons_output(conn, line, size, 0x4c, 8, 1);
                nints += 4;
                p += nints;
            }
        }
    }
}
