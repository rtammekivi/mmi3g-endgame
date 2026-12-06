#include "sse.h"

int mem_bytes(SseMem *m, int n, void **out)
{
    return mem_alloc(m, 1, n, out);
}

int mem_ptrs(SseMem *m, int n, void ***out)
{
    int ret = 0x101;
    void **tmp;

    if (out != 0) {
        tmp = 0;
        ret = mem_alloc(m, n, 4, (void **)&tmp);
        *out = tmp;
    }
    return ret;
}

int mem_array(SseMem *m, int n, int size, int count, void ***out)
{
    int ret = 0x101;
    void **tmp;
    int i;

    if (out != 0) {
        tmp = 0;
        i = 0;
        ret = mem_ptrs(m, n, &tmp);
        while (i < n && ret == 0) {
            ret = mem_alloc(m, size, count, &tmp[i]);
            i++;
        }
        *out = tmp;
    }
    return ret;
}

int mem_array2(SseMem * const m, const int n, const int n2, const int size,
               const int count, void ****out)
{
    int ret = 0x101;
    int i, j;
    void ***res;
    void ***tmp;

    if (out != 0) {
        res = 0;
        tmp = 0;
        ret = mem_ptrs(m, n, (void ***)&tmp);
        if (ret == 0) {
            res = tmp;
            i = 0;
            while (i < n && ret == 0) {
                ret = mem_ptrs(m, n2, &res[i]);
                j = 0;
                while (j < n2 && ret == 0) {
                    ret = mem_alloc(m, size, count, &res[i][j]);
                    j++;
                }
                i++;
            }
        }
        *out = res;
    }
    return ret;
}
