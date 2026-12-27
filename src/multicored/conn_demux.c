#include <stdio.h>
#include "conn.h"
#include "mc_log.h"

void multicons_flush(conn_t *conn, const char *data) __asm__("FUN_08047140");
void multicons_set_level(conn_t *conn) __asm__("FUN_08047360");
int multicons_putc(conn_t *conn, char c, char channel) __asm__("FUN_08047640");
int conn_demux(conn_t *conn, const char *data, int size) __asm__("FUN_08047ae0");

static inline int channel_valid(unsigned char c)
{
    return (c >= 'A' && c <= 'z') || (c >= '0' && c <= '9');
}

int conn_demux(conn_t *conn, const char *data, int size)
{
    multicons_t *mc;
    const unsigned char *p = data;
    const char *start = data;
    int i = 0;
    int state;
    char c;

    if (conn == NULL)
        return size;
    mc = conn->multicons;
    while (i < size) {
        i++;
        state = mc->f28;
        if (state == 0) {
            if (mc->escape == *p) {
                mc->f28 = 1;
                multicons_flush(conn, start);
                start = ++p;
                continue;
            }
            mc->nbytes++;
            p++;
            continue;
        }
        if (state == 1) {
            switch (*p) {
            case '#':
                mc->f28 = 5;
                start = ++p;
                break;
            case '!':
                mc->f28 = 4;
                start = ++p;
                break;
            case '\\':
                mc->f28 = 2;
                multicons_flush(conn, start);
                mc->number = 0;
                mc->digits = 0;
                p++;
                break;
            case 0xe5:
                mc->f28 = 0;
                mc->nbytes++;
                p++;
                break;
            default:
                if (channel_valid(*p)) {
                    multicons_flush(conn, start);
                    mc->f28 = 0;
                    mc->in_channel = *p;
                    if (mc->channels[*p].buffer == NULL)
                        multicons_flush(conn, start);
                } else {
                    mc->f28 = 0;
                    mc->f38++;
                }
                start = ++p;
                continue;
            }
            continue;
        }
        if (state == 5) {
            mc->f28 = 0;
            start = ++p;
            continue;
        }
        if (state == 4) {
            switch (*p) {
            case '*':
                multicons_putc(conn, '#', '!');
            case '#':
                mc->f28 = 0;
                start = ++p;
                continue;
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
                if (*p == (unsigned char)mc->f1c)
                    multicons_putc(conn, *p, '#');
                else
                    mc->f1c = *p;
                mc->f28 = 0;
                break;
            case 'a':
                if (mc->state & 1) {
                    mc->state ^= 1;
                    multicons_set_level(conn);
                }
                mc->f28 = 0;
                break;
            case 'b':
                if (mc->state & 2) {
                    mc->state ^= 2;
                    multicons_set_level(conn);
                }
                mc->f28 = 0;
                break;
            case 'c':
                if (mc->state & 4) {
                    mc->state ^= 4;
                    multicons_set_level(conn);
                }
                mc->f28 = 0;
                break;
            case 'A':
                mc->state |= 1;
                multicons_set_level(conn);
                mc->f28 = 0;
                break;
            case 'B':
                mc->state |= 2;
                multicons_set_level(conn);
                mc->f28 = 0;
                break;
            case 'C':
                mc->state |= 4;
                multicons_set_level(conn);
                mc->f28 = 0;
                break;
            case 'D':
            case 'E':
            case 'F':
            case 'G':
            case 'H':
                fprintf(stderr, "invalid debuglevel switch %c\n", *p);
                mc->f28 = 0;
                break;
            default:
                mc->f28 = 0;
                break;
            }
        }
        if (mc->f28 == 2) {
            mc->digits++;
            if (*p < '0' || *p > '9') {
                mc->f28 = 0;
                mc->f38++;
                start = ++p;
                continue;
            }
            mc->number = mc->number * 10 + *p - '0';
            if (mc->digits > 2) {
                c = mc->number;
                if ((unsigned int)mc->number > 0xff) {
                    fprintf(stderr, "multicored: wrong number value in state DS_NUMBER\n");
                } else {
                    mc->nbytes = 1;
                    mc->f28 = 0;
                    multicons_flush(conn, &c);
                }
                start = ++p;
            } else {
                p++;
            }
        } else {
            mc->f28 = 0;
            mc->f38++;
            start = ++p;
            continue;
        }
    }
    if (mc->nbytes > 0)
        multicons_flush(conn, start);
    MC_DEBUG(3, 0x40, "decodeBuff: %d bytes processed\n", size);
    return size;
}
