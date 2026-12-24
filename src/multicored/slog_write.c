#include "conn.h"

int fill_outbuff(conn_t *conn, const char *data, int size, int channel, int wait, int source) __asm__("FUN_08045f40");
int slog_write(const char *data, int size) __asm__("FUN_080587e0");

int slog_write(const char *data, int size)
{
    return fill_outbuff(mc_config.conns[0], data, size, 'G', 5, 3);
}
