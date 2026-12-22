#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "line_buffer.h"
#include "mc_log.h"

extern line_buffer_t *line_buffers __asm__("d_08060058");

int source_write(void *conn, const char *data, int size, int source, int prio, int wait) __asm__("FUN_08045f40");
const char *process_name(int id) __asm__("FUN_0804e520");

int line_buffer_init(void)
{
    line_buffers = NULL;
    return 0;
}

int line_buffer_flush(void *conn, line_buffer_t *line)
{
    int len = 0;

    if (line != NULL && line->len != 0) {
        len = line->len;
        source_write(conn, line->text, len, 0x44, 5, 0);
        line->len = 0;
        if (line->flags & 1)
            line->flags ^= 1;
    }
    return len;
}

line_buffer_t *line_buffer_create(line_buffer_t *last, int id)
{
    line_buffer_t *line;

    line = malloc(sizeof(*line));
    if (line == NULL)
        return NULL;
    memset(line, 0, sizeof(*line));
    if (last != NULL)
        last->next = line;
    else
        line_buffers = line;
    line->id = id;
    return line;
}

line_buffer_t *line_buffer_get(int id)
{
    line_buffer_t *line = line_buffers;
    line_buffer_t *last = line_buffers;

    while (line != NULL) {
        if (line->id == id)
            return line;
        last = line;
        line = line->next;
    }
    return line_buffer_create(last, id);
}

int line_buffer_name(void *conn, line_buffer_t *line)
{
    const char *name;

    if (line == NULL || (line->flags & 2))
        return 0;
    name = process_name(line->id);
    if (name == NULL)
        return 0;
    line->len = snprintf(line->text, sizeof(line->text), "%08x|%s|\n", line->id, name);
    line->flags |= 2;
    return line_buffer_flush(conn, line);
}

int line_buffer_write(void *conn, int id, const char *data, int size)
{
    line_buffer_t *line;
    int i = 0;
    char c;

    line = line_buffer_get(id);
    if (line == NULL)
        return -1;
    if (line->len == 0)
        line->len = snprintf(line->text, sizeof(line->text), "%08x|%08x|", line->id, mc_time_ms());
    for (i = 0; i < size; i++) {
        if (line->len >= sizeof(line->text))
            line_buffer_flush(conn, line);
        c = data[i];
        line->text[line->len] = c;
        if (c == '\n' || c == '\r') {
            line->len++;
            line->flags |= 1;
            line_buffer_flush(conn, line);
            if (!(line->flags & 2))
                line_buffer_name(conn, line);
        } else {
            line->len++;
        }
    }
    return i;
}

static inline line_buffer_t *line_buffer_unlink(int id)
{
    line_buffer_t *line = line_buffers;
    line_buffer_t *last = line_buffers;

    while (line != NULL) {
        if (line->id == id) {
            if (last == line_buffers)
                line_buffers = line->next;
            else
                last->next = line->next;
            break;
        }
        last = line;
        line = line->next;
    }
    return line;
}

int line_buffer_remove(void *conn, int id)
{
    line_buffer_t *line = line_buffer_unlink(id);

    if (line == NULL)
        return -1;
    line_buffer_flush(conn, line);
    free(line);
    return 0;
}
