#include <arpa/inet.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "conn.h"
#include "mc_log.h"

int multicons_init(conn_t *conn, multicons_t *mc) __asm__("FUN_08046ea0");
void multicons_set_level(conn_t *conn) __asm__("FUN_08047360");
int multicons_select(conn_t *conn, char channel) __asm__("FUN_08047440");
int multicons_write(conn_t *conn, const char *data, int size, char channel) __asm__("FUN_080474a0");
int multicons_write_packet(conn_t *conn, const char *data, int size, int id) __asm__("FUN_080475c0");
int multicons_putc(conn_t *conn, char c, char channel) __asm__("FUN_08047640");
int multicons_switch(multicons_t *mc, char channel, buffer_t *buf) __asm__("FUN_08047700");
multifile_t *multifile_init(multifile_t *mf) __asm__("FUN_080477c0");
int multicons_fill(multicons_t *mc, const char *data, int size, buffer_t *buf) __asm__("FUN_08047820");
void multicons_set_state(multicons_t *mc, unsigned int level) __asm__("FUN_08047fc0");
void timer_list_wake(conn_t *conn, int channel, int arg) __asm__("FUN_08053600");

void multicons_set_level(conn_t *conn)
{
    multicons_t *mc;

    if (conn == NULL)
        return;
    mc = conn->multicons;
    switch (mc->state & 7) {
    case 0:
        if (mc->level == 0)
            return;
        mc->level = 0;
        break;
    case 4:
        if (mc->level == 3)
            return;
        mc->level = 3;
        break;
    case 6:
        if (mc->level == 2)
            return;
        mc->level = 2;
        break;
    case 7:
        if (mc->level == 1)
            return;
        mc->level = 1;
        break;
    default:
        return;
    }
    mc_print(0, "debuglevel changed to %d, connection %s\n", conn->multicons->level, conn->desc->name);
    timer_list_wake(conn, conn->fc0, 0);
}

int multicons_select(conn_t *conn, char channel)
{
    multicons_t *mc;

    if (conn == NULL)
        return channel;
    mc = conn->multicons;
    if (mc == NULL)
        return channel;
    if (mc->out_channel == channel && mc->command != channel)
        return channel;
    mc->out_command = channel;
    mc->out_channel = channel;
    conn_write(conn, &conn->multicons->out_escape, 2);
    return channel;
}

int multicons_write_packet(conn_t *conn, const char *data, int size, int id)
{
    unsigned int value = htonl(id);

    if (conn != NULL) {
        if (multicons_write(conn, (char *)&value + 1, 3, 'D') < 0)
            return -1;
        value = htonl(size);
        if (multicons_write(conn, (char *)&value + 2, 2, 'D') < 0)
            return -1;
        if (multicons_write(conn, data, size, 'D') < 0)
            return -1;
    }
    return size;
}

multifile_t *multifile_init(multifile_t *mf)
{
    if (mf == NULL) {
        mc_print(0, "malloc() FAILED in multifile_init(): %s\n", strerror(errno));
        exit(-1);
    }
    mf->state = 0;
    mf->channel = 0;
    mf->offset = 0;
    mf->length = 0;
    return mf;
}

void multicons_set_state(multicons_t *mc, unsigned int level)
{
    if (mc == NULL)
        return;
    switch (level) {
    case 1:
        mc->state = 7;
        break;
    case 2:
        mc->state = 6;
        break;
    case 3:
        mc->state = 4;
        break;
    default:
        mc->state = 0;
        break;
    }
}
