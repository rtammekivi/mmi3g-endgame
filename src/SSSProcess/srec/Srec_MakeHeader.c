/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

char *StarRec_PAL_strcpy(char *to, const char *from);
char *StarRec_PAL_strcat(char *to, const char *from);
struct SrecHeader Srec_MakeHeader(const unsigned char *data, int size) __asm__("FUN_080b5564");

extern char s_081614c8[];

struct SrecHeader Srec_MakeHeader(const unsigned char *data, int size)
{
    struct SrecHeader header;
    const unsigned char *end = data + size;
    char format[] = "1";

    StarRec_PAL_strcpy(header.magic, s_081614c8);
    StarRec_PAL_strcat(header.magic, format);
    header.magic[32] = '0';
    header.byteOrder = 0x10203;
    header.version = 0x444;
    header.format = 0x202;
    header.size = size;
    header.checksum = 0;
    for (data += sizeof(struct SrecHeader); data < end; data++)
        header.checksum += *data;
    return header;
}
