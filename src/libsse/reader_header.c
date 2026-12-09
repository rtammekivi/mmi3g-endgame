#include "sse.h"

typedef struct {
    unsigned count;
    char *name;
    char body[28];
} Info;

typedef struct {
    unsigned magic;
    Info info;
    unsigned f40;
    unsigned sum;
    MStream s;
    char pad[0xf4 - 48 - sizeof(MStream)];
    int f244;
} Rd;

int check_params(Rd *c, int a, int b);
int mstream_read32(MStream *s, void *dst);
int mstream_skip4(MStream *s, int n);
int mstream_read32n(MStream *s, char *dst, int n);
int mstream_getc(MStream *s, char *c);
int mstream_read8(MStream *s, void *dst, int n);

int reader_header(Rd *c, Info *a, char *name, int namelen)
{
//DECLS
    int ret;
    int i;
    unsigned count;
    unsigned sum;
    unsigned m;
    MStream *s;
    unsigned l[4];
//END

    ret = check_params(c, 1, 0);
    if (ret == 0) {
        if (a == 0)
            ret = 0x101;
        else {
            s = &c->s;
            if (mstream_read32(s, &l[1]) != 1)
                ret = 0x30b;
            else {
                m = l[1] & 0xffffff00;
                if (m != 0x0a0d0a00 || l[1] != m)
                    ret = 0x30c;
                else {
                    a->name = (char *)ret;
                    if (mstream_read32(s, a) != 1 || mstream_skip4(s, 1) != 1
                        || mstream_read32n(s, (char *)a + 8, 7) != 7 || mstream_read32(s, &l[2]) != 1
                        || mstream_read32(s, &l[3]) != 1)
                        ret = 0x309;
                    else {
                        count = a->count;
                        sum = l[1] + l[2];
                        for (i = 0; i < 36; i++)
                            sum += ((unsigned char *)a)[i];
                        if (name == 0) {
                            for (i = 0; i < (int)count; i++) {
                                if (mstream_getc(s, (char *)l) != 1) {
                                    ret = 0x309;
                                    i = count;
                                } else
                                    sum += *(unsigned char *)l;
                            }
                        } else if ((int)count >= namelen)
                            ret = 0x304;
                        else if (mstream_read8(s, name, count) != (int)count)
                            ret = 0x309;
                        else {
                            name[count] = 0;
                            for (i = 0; i < (int)count; i++)
                                sum += (unsigned char)name[i];
                        }
                        if (ret == 0) {
                            if (sum != l[3])
                                ret = 0x308;
                            else {
                                a->name = name;
                                c->magic = l[1];
                                c->f40 = l[2];
                                c->sum = sum;
                                StarRec_PAL_memcpy(&c->info, a, 36);
                                c->f244 = ret;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
