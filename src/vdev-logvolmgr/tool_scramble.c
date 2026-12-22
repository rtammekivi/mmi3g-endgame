#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "tool.h"
#include "tool_scramble.h"

#define SCRAMBLE_MAGIC "SCRM"
#define SCRAMBLE_MAGIC_SIZED "SCRa"

int tool_scramble_set_mask(scramble_t *s, unsigned int mask)
{
    s->mask = mask;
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
