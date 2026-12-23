#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "tool.h"
#include "tool_scramble.h"

#define SCRAMBLE_MAGIC "SCRM"
#define SCRAMBLE_MAGIC_SIZED "SCRa"
#define SCRAMBLE_KEY_DEFAULT "A43FCB754C5A0226E6"
#define SCRAMBLE_LFSR_INIT 2
#define SCRAMBLE_PERIOD 0x932

int tool_scramble_set_mask(scramble_t *s, unsigned int mask)
{
    s->mask = mask;
    return 0;
}

int tool_scramble_init(scramble_t *s, const char *key)
{
    int len;
    int i;

    memset(s, 0, sizeof(*s));
    s->lfsr = SCRAMBLE_LFSR_INIT;
    s->seed = 0x42f5ab42;
    if (key == NULL)
        key = SCRAMBLE_KEY_DEFAULT;
    len = strlen(key);
    if (len > sizeof(s->key) * 2 || (len & 1))
        return -1;
    for (i = 0; i < (len >> 1); i++) {
        char hex[4] = { 0 };

        sprintf(hex, "%c%c", key[i << 1], key[(i << 1) + 1]);
        s->key[i] = strtol(hex, NULL, 16);
    }
    if (i > 3)
        s->seed = s->seed ^ s->key[0] << 12 ^ s->key[1] << 4 ^ s->key[2] << 20;
    s->key_len = i;
    return 0;
}

int tool_scramble_data(scramble_t *s, const char *in, int size, char *out)
{
    unsigned int seed;
    unsigned int bit;
    unsigned int low;
    unsigned int word;
    unsigned int mask;
    int noise;
    int phase;
    int pos;
    int i;

    while (size--) {
        for (i = 0; i < 8; i++) {
            s->noise = (s->noise >> 1) | ((s->lfsr & 1) << 7);
            s->lfsr = (s->lfsr | (((s->lfsr & 2) ^ ((s->lfsr & 4) >> 1)) << 14)) >> 1;
        }
        noise = s->noise;
        seed = s->seed;
        bit = seed & 1;
        low = seed & 0xff;
        phase = s->phase + 1;
        if (phase == 1) {
            seed = ((seed >> 1) | (bit << 15)) + low - (low << 8) + (low << 16) - (low << 24);
            s->seed = seed;
            mask = s->mask;
            if (mask != 0) {
                word = seed ^ mask;
                s->word = word;
            } else {
                word = seed;
                s->word = word;
            }
        } else {
            word = s->word >> 8;
            s->word = word;
        }
        if (phase == 4)
            s->phase = 0;
        else
            s->phase = phase;
        if (s->key_pos >= s->key_len)
            s->key_pos = 0;
        pos = s->key_pos;
        noise = noise ^ word ^ s->key[pos];
        s->key_pos = pos + 1;
        *out = noise ^ *in;
        if (++s->count == SCRAMBLE_PERIOD) {
            s->lfsr = SCRAMBLE_LFSR_INIT;
            s->noise = 0;
        }
        out++;
        in++;
    }
    return 0;
}

int tool_scramble_check(const char *path)
{
    char magic[4];
    int ret = 0;
    int fd;

    fd = open(path, O_RDONLY);
    if (fd == -1) {
        ret = -2;
    } else {
        if (tool_assisted_read(fd, sizeof(magic), magic) != sizeof(magic))
            ret = -1;
        else if (memcmp(magic, SCRAMBLE_MAGIC, 4) == 0 || memcmp(magic, SCRAMBLE_MAGIC_SIZED, 4) == 0)
            ret = 1;
        close(fd);
    }
    return ret;
}

int tool_scramble_file(const char *from, const char *to, int restore, const char *key)
{
    char in[SCRAMBLE_KEY_MAX];
    char out[SCRAMBLE_KEY_MAX];
    scramble_t s;
    int error;
    unsigned int mask;
    int from_fd;
    int to_fd;
    int size;
    int count;

    memset(in, 0, sizeof(in));
    error = 0;
    if (tool_scramble_init(&s, key) == 0) {
        if (to != NULL) {
            unlink(to);
            from_fd = open(from, O_RDONLY);
            to_fd = open(to, O_WRONLY | O_CREAT, 0600);
            size = lseek(to_fd, 0, SEEK_END);
            count = lseek(to_fd, 0, SEEK_END);
            if (from_fd > -1 && to_fd >= 0 && size > -1 && count > -1) {
                if (restore) {
                    size -= 4;
                    if (tool_assisted_read(from_fd, 4, in) != 4)
                        error = 1;
                    if (memcmp(in, "SRCa", 4) == 0) {
                        mask = ((size << 16) ^ size) + ((short)(size >> 16) ^ size);
                        s.mask = mask;
                        error = 0;
                    }
                } else {
                    lseek(to_fd, 0, SEEK_SET);
                    if (write(to_fd, SCRAMBLE_MAGIC, 4) != 4)
                        error = 1;
                }
                do {
                    count = tool_assisted_read(from_fd, sizeof(in), in);
                    if (count > 0) {
                        tool_scramble_data(&s, in, count, out);
                        if (write(to_fd, out, count) != count)
                            error = 1;
                    }
                } while (count > 0);
            }
            if (from_fd > -1) {
                close(from_fd);
            } else {
                if (restore)
                    LVM_TRACE(LVM_LOG_ERROR, 269, "Could not open %s for reading\n", from);
                else
                    LVM_TRACE(LVM_LOG_ERROR, 269, "Could not open %s for reading\n", from);
                error = 1;
            }
            if (to_fd > -1)
                close(to_fd);
            else
                LVM_TRACE(LVM_LOG_ERROR, 279, "Could not open %s for writing\n", to);
            if (error) {
                unlink(to);
                return -1;
            }
        }
        return 0;
    }
    return -1;
}
