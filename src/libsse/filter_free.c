extern void pool_free(void *mem, void *p);
extern void call_27180(void *mem, void *p);

typedef struct {
    int f0, f4;
    void *data;
} Stage;

typedef struct {
    char p[44];
    Stage *stages;
    void *f48;
    short first, last;
    int f56;
    void *f60;
    char p1[36];
    void **rows;
} Filter;

typedef struct {
    void *f0, *f4, *f8, *f12;
    int f16;
    void *f20;
} Buffers;

int filter_free(void *const mem, Filter **const filters, Buffers **const pools)
{
    if (filters != 0 && *filters != 0) {
        Filter *const filter = *filters;

        if (filter->rows) {
            int i;

            for (i = 0; i < 32; i++)
                pool_free(mem, filter->rows[i]);
            pool_free(mem, filter->rows);
        }
        if (filter->stages) {
            const int n = filter->last - filter->first + 1;
            int i;

            for (i = 0; i < n; i++)
                pool_free(mem, filter->stages[i].data);
            pool_free(mem, filter->stages);
        }
        pool_free(mem, filter->f60);
        call_27180(mem, filter->f48);
        pool_free(mem, filter);
        *filters = 0;
    }
    if (pools != 0 && *pools != 0) {
        Buffers *const buffers = *pools;

        pool_free(mem, buffers->f0);
        pool_free(mem, buffers->f4);
        pool_free(mem, buffers->f8);
        pool_free(mem, buffers->f12);
        pool_free(mem, buffers->f20);
        pool_free(mem, buffers);
        *pools = 0;
    }
    return 0;
}
