#include "conn.h"

int multicons_output(conn_t *conn, const char *data, int size, int channel, int a, int b) __asm__("FUN_08045f40");
int slog_write(const char *data, int size) __asm__("FUN_080587e0");

int slog_write(const char *data, int size)
{
    return multicons_output(mc_config.conns[0], data, size, 'G', 5, 3);
}
