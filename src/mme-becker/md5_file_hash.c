#include <fcntl.h>
#include <unistd.h>
#include "mmeint.h"

#define MD5_FILE_CHUNK 50000

struct MD5Context {
    unsigned buf[4];
    unsigned bits[2];
    unsigned char in[64];
};

void MD5Init(struct MD5Context *ctx);
void MD5Update(struct MD5Context *ctx, const void *buf, unsigned len);
void MD5Final(unsigned char digest[16], struct MD5Context *ctx);

int md5_file_hash(const char *path, unsigned char *digest, unsigned limit)
{
    struct MD5Context ctx;
    int fd;
    char *buf;
    int n;
    unsigned total = 0;

    buf = malloc(MD5_FILE_CHUNK);
    fd = open64(path, O_RDONLY);
    if (fd == -1) {
        free(buf);
    } else {
        MD5Init(&ctx);
        do {
            n = read(fd, buf, MD5_FILE_CHUNK);
            if (n <= 0)
                break;
            MD5Update(&ctx, buf, n);
            total += n;
        } while (limit == 0 || total < limit);
        do { close(fd); } while (0);
        free(buf);
        if (n >= 0) {
            MD5Final(digest, &ctx);
            return 0;
        }
    }
    return -1;
}
