/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct MatrixSet {
    int f0[10];
    int distanceShift;
    int f44[2];
    int shift;
};

int Matrix_Distance(const struct MatrixSet *set, int *distance, int *vector, const int *matrix, const int *offset, const int *mean, int n)
    __asm__("FUN_080cc6a4");

#define Fixed_Shift(value, shift) ((shift) >= 0 ? (value) << (shift) : (value) >= 0 ? ((value) + (1 << (-(shift) - 1))) >> -(shift) : -((-(value) + (1 << (-(shift) - 1))) >> -(shift)))

static inline int Fixed_Round(int value)
{
    if (value >= 0)
        return (value + 64) / 128;
    return (value - 64) / 128;
}

int Matrix_Distance(const struct MatrixSet *set, int *distance, int *vector, const int *matrix, const int *offset, const int *mean, int n)
{
    int shift = set->shift;
    int distanceShift = set->distanceShift;
    int linear = 0;
    int square;
    int i;
    int j;

    for (i = 0; i < n; i++)
        linear += (vector[i] * offset[i] >= 0 ? vector[i] * offset[i] + 64 : vector[i] * offset[i] - 64) / 128;
    square = 0;
    for (i = 0; i < n; i++) {
        const int *p = matrix + i * (i + 1) / 2;
        int sum = 0;

        for (j = 0; j < i; j++, p++)
            sum += (*p * mean[j] >= 0 ? *p * mean[j] + 64 : *p * mean[j] - 64) / 128;
        sum += *p * mean[i] * 2 >= 0 ? (*p * mean[i] * 2 + 64) / 128 : (*p * mean[i] * 2 - 64) / 128;
        for (j = i + 1; j < n; j++) {
            p += j;
            sum += (*p * mean[j] >= 0 ? *p * mean[j] + 64 : *p * mean[j] - 64) / 128;
        }
        vector[i] = Fixed_Shift(sum - vector[i], shift - 7);
        square += sum * mean[i] >= 0 ? (sum * mean[i] + 64) / 128 : (sum * mean[i] - 64) / 128;
    }
    *distance = Fixed_Shift(linear - square, distanceShift - 8);
    return 0;
}
