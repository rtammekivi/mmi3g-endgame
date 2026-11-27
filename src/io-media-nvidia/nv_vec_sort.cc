/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvSortElem {
    int a;
    int b;
};

struct NvSortVec {
    NvSortElem *begin;
    NvSortElem *end;
};

struct NvSortCmp {
    char c;
};

void nv_introsort_loop(NvSortElem *f, NvSortElem *l, int depth, NvSortCmp c) __asm__("FUN_08176d60");
void nv_final_insertion_sort(NvSortElem *f, NvSortElem *l, NvSortCmp c) __asm__("FUN_081769c0");

static inline bool nv_ne(NvSortElem *a, NvSortElem *b)
{
    return a != b;
}

static inline int nv_lg(int n)
{
    int k;
    for (k = 0; n != 1; n >>= 1)
        ++k;
    return k;
}

int nv_vec_sort(NvSortVec *v) __asm__("FUN_08173f00");
int nv_vec_sort(NvSortVec *v)
{
    NvSortElem *l = v->end;
    NvSortElem *f = v->begin;
    if (l - f != 0) {
        if (nv_ne(f, l)) {
            NvSortCmp c = NvSortCmp();
            nv_introsort_loop(f, l, nv_lg(l - f) * 2, c);
            nv_final_insertion_sort(f, l, NvSortCmp());
        }
    }
    return 0;
}
