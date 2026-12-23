/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct MatrixSet {
    int nvectors;
    int f4;
    int size;
    int f12[5];
    int *constants;
    int f36[4];
    int vectorShift;
    int f56[3];
    int matrixShift;
    int f72;
    int *order;
};

struct MatrixStats {
    struct MatrixSet *set;
    int *counts;
    int *sums;
};

struct MatrixResult {
    int *counts;
    int *constants;
    int *vectors;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
int Matrix_Load(const struct MatrixSet *set, int no, int previous, int *same, int *vector, int *matrix)
    __asm__("FUN_080cc4d8");
int Matrix_Solve(const int *packed, int *out, const int *in, int factored, int n, int *matrix, int *diag)
    __asm__("FUN_080cc468");
int Matrix_Distance(const struct MatrixSet *set, int *distance, int *vector, const int *matrix, const int *offset,
                    const int *mean, int n) __asm__("FUN_080cc6a4");
int Matrix_Adapt(struct MatrixStats *stats, struct MatrixResult *result) __asm__("FUN_0810ba90");

#define SHIFT_RIGHT(value, shift) ((shift) >= 0 ? (value) >> (shift) : (value) << -(shift))

int Matrix_Adapt(struct MatrixStats *stats, struct MatrixResult *result)
{
    int same;
    struct MatrixSet *set = stats->set;
    int nvectors = set->nvectors;
    int size = set->size;
    int k;
    int no;
    int *order = set->order;
    int *counts = stats->counts;
    int *mean;
    int *offset;
    int *constants = set->constants;
    int *resultConstants = result->constants;
    int *vectors = result->vectors;
    int *diag;
    int matrixShift = set->matrixShift;
    int vectorShift = set->vectorShift;
    int previous;
    int *vector;
    int *matrix;
    int *packed;
    int i;

    matrix = internStarRec_PAL_calloc(size * size, 4);
    if (matrix == 0)
        return 0xaa10;
    diag = internStarRec_PAL_calloc(size, 4);
    if (diag == 0) {
        internStarRec_PAL_free(matrix);
        return 0xaa10;
    }
    packed = internStarRec_PAL_calloc(size * (size + 1) / 2, 4);
    if (packed == 0) {
        internStarRec_PAL_free(matrix);
        internStarRec_PAL_free(diag);
        return 0xaa10;
    }
    offset = internStarRec_PAL_calloc(size, 4);
    if (offset == 0) {
        internStarRec_PAL_free(matrix);
        internStarRec_PAL_free(diag);
        internStarRec_PAL_free(packed);
        return 0xaa10;
    }
    StarRec_PAL_memcpy(result->counts, counts, nvectors * 4);
    previous = -1;
    for (k = 0; k < nvectors; k++) {
        if (order == 0)
            no = k;
        else
            no = order[k];
        mean = stats->sums + no * size;
        vector = vectors + no * size;
        resultConstants[no] = constants[no];
        Matrix_Load(set, no, previous, &same, vector, packed);
        for (i = 0; i < size; i++)
            mean[i] = (mean[i] << 7) / counts[no];
        for (i = 0; i < size; i++)
            vector[i] = SHIFT_RIGHT(vector[i], vectorShift - 19);
        if (same == 0) {
            for (i = 0; i < size * (size + 1) / 2; i++)
                packed[i] = SHIFT_RIGHT(packed[i], matrixShift - 12);
        }
        if (Matrix_Solve(packed, vector, offset, same, size, matrix, diag) != 0) {
            internStarRec_PAL_free(offset);
            internStarRec_PAL_free(packed);
            internStarRec_PAL_free(diag);
            internStarRec_PAL_free(matrix);
            return 0;
        }
        for (i = 0; i < size; i++)
            vector[i] >>= 12;
        if (same == 0) {
            for (i = 0; i < size * (size + 1) / 2; i++)
                packed[i] >>= 5;
        }
        Matrix_Distance(set, resultConstants + no, vector, packed, offset, mean, size);
        previous = no;
    }
    internStarRec_PAL_free(offset);
    internStarRec_PAL_free(packed);
    internStarRec_PAL_free(diag);
    internStarRec_PAL_free(matrix);
    return 0;
}
