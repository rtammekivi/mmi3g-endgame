#ifndef LINE_BUFFER_H
#define LINE_BUFFER_H

typedef struct line_buffer {
    int id;
    unsigned int flags;
    unsigned int len;
    char text[0x80];
    struct line_buffer *next;
} line_buffer_t;

int line_buffer_init(void) __asm__("FUN_08045640");
int line_buffer_flush(void *conn, line_buffer_t *line) __asm__("FUN_08045660");
line_buffer_t *line_buffer_create(line_buffer_t *last, int id) __asm__("FUN_080456e0");
line_buffer_t *line_buffer_get(int id) __asm__("FUN_08045740");
int line_buffer_name(void *conn, line_buffer_t *line) __asm__("FUN_080457a0");
int line_buffer_write(void *conn, int id, const char *data, int size) __asm__("FUN_08045820");
int line_buffer_remove(void *conn, int id) __asm__("FUN_08045940");

#endif
