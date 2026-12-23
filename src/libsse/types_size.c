extern int mask_b(int);
extern int mask_range(int);

int types_size(const int n, int *const types, int *const total)
{
    int i, bytes, sum, count, err;

    sum = 0;
    err = 0;
    i = 0;
    while (i < n && err == 0) {
        const int type = types[i];

        count = 1;
        bytes = mask_b(type);
        if (bytes == 0)
            err = 8;
        else if (mask_range(type)) {
            i++;
            if (i < n) {
                count = -*(signed char *)&types[i];
                types[i] = *(signed char *)&types[i];
            } else
                err = 8;
        }
        i++;
        sum += bytes * count;
    }
    if (err == 0)
        *total = sum;
    return err;
}
