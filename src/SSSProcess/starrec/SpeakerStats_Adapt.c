/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SpeakerModel {
    int count;
    int f4;
    int width;
    int f12[7];
    int constantShift;
    int f44[9];
    int nvalues;
    int f84;
    signed char **basis;
    signed char *products;
    short *offsets;
    short *means;
    short *linear;
    int f108;
    int f112;
    int f116;
    int f120;
};

struct SpeakerStats {
    struct SpeakerModel *model;
    int *counts;
    int *sums;
    int *old;
    int *values;
    int f20;
    int f24;
};

struct SpeakerResult {
    int *counts;
    int *constants;
    int *vectors;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
int Matrix_Cholesky(int *matrix, int *diag, int n) __asm__("FUN_080cc228");
int Matrix_Substitute(int *matrix, int *diag, int *out, const int *in, int n) __asm__("FUN_080cc328");
int SpeakerStats_Adapt(struct SpeakerStats *stats, struct SpeakerResult *result) __asm__("FUN_0810bd30");

#define SHIFT_RIGHT(value, shift) ((shift) >= 0 ? (value) >> (shift) : (value) << -(shift))
#define ROUND_SHIFT(value, shift) (((value) + (1 << (shift)) / 2) >> (shift))

int SpeakerStats_Adapt(struct SpeakerStats *stats, struct SpeakerResult *result)
{
    struct SpeakerModel *model = stats->model;
    int count = model->count;
    int width = model->width;
    int *counts = stats->counts;
    int *vector;
    int *mean;
    int *out;
    int *resultConstants = result->constants;
    int *vectors = result->vectors;
    int *diag;
    int *right;
    int *matrix;
    int *values = stats->values;
    signed char *products = model->products;
    short *linear = model->linear;
    int total;
    int sum;
    int nvalues = model->nvalues;
    int f112 = model->f112;
    int f108 = model->f108;
    int f116 = model->f116;
    int f120 = model->f120;
    int constantShift = model->constantShift;
    int ret = 0xaa10;
    int index;
    int k;
    int n;
    int *sums;
    int j;
    int l;
    short *offset;
    int excess;
    int i;
    int term;
    short *line;
    int a;
    short *means;
    signed char *basis;
    int row;
    int score;
    int shift;

    diag = internStarRec_PAL_calloc(nvalues, 4);
    right = internStarRec_PAL_calloc(nvalues, 4);
    matrix = internStarRec_PAL_calloc(nvalues * nvalues, 4);
    vector = internStarRec_PAL_calloc(width, 4);
    if (diag == 0 || right == 0 || matrix == 0 || vector == 0)
        goto done;
    StarRec_PAL_memcpy(result->counts, counts, count * 4);
    for (a = 0; a < nvalues; a++)
        values[a] = 0;
    total = 0;
    for (i = 0; i < count; i++)
        total += counts[i];
    total -= count * 512;
    if (total > 3200) {
        for (i = 0; i < count; i++) {
            n = counts[i];
            excess = n - 512;
            sums = stats->sums + i * width;
            offset = model->offsets + i * width;
            if (excess > 0) {
                signed char *product = products + i * nvalues * (nvalues + 1) / 2;

                for (index = 0, j = 0; j < nvalues; j++) {
                    int *entry = matrix + j * nvalues;

                    for (l = 0; l <= j; l++) {
                        entry[l] += excess * product[index];
                        index++;
                    }
                }
            }
            for (k = 0; k < width; k++)
                vector[k] = sums[k] - ROUND_SHIFT(n * offset[k], f116);
            shift = f108 - f120;
            line = linear + i * (nvalues + 1) + 1;
            for (j = 0; j < nvalues; j++) {
                right[j] -= excess * line[j] << shift;
                basis = model->basis[j] + i * width;
                for (k = 0; k < width; k++)
                    right[j] += vector[k] * basis[k];
            }
        }
        for (row = 0; row < nvalues; row++) {
            for (l = 0; l <= row; l++) {
                matrix[row * nvalues + l] = (matrix[row * nvalues + l] + 64) >> 7;
                matrix[l * nvalues + row] = matrix[row * nvalues + l];
            }
        }
        ret = Matrix_Cholesky(matrix, diag, nvalues);
        if (ret != 0)
            goto done;
        ret = Matrix_Substitute(matrix, diag, values, right, nvalues);
        if (ret != 0)
            goto done;
        shift = f108 - f112 + 3;
        for (j = 0; j < nvalues; j++)
            values[j] = SHIFT_RIGHT(values[j], shift);
    }
    sum = total;
    sum += stats->f20;
    if (sum > 3200) {
        for (j = 0; j < nvalues; j++) {
            term = total * values[j] + stats->f20 * stats->old[j];
            values[j] = (term >= 0 ? term + sum / 2 : term - sum / 2) / sum;
        }
    }
    if (sum > 6400) {
        mean = vector;
        for (i = 0; i < count; i++) {
            means = model->means + i * width;
            out = vectors + i * width;
            offset = model->offsets + i * width;
            for (k = 0; k < width; k++)
                mean[k] = means[k];
            shift = f108 - f116 + 4;
            for (row = 0; row < nvalues; row++) {
                int value = values[row];

                basis = model->basis[row] + i * width;
                for (k = 0; k < width; k++)
                    mean[k] += ROUND_SHIFT(value * basis[k], shift);
            }
            score = 0;
            shift = f112 - constantShift + 8;
            index = i * nvalues * (nvalues + 1) / 2;
            for (a = 0; a < nvalues; a++) {
                int value = values[a];

                for (l = 0; l < a; l++) {
                    term = value * values[l] * products[index];
                    score += ROUND_SHIFT(term, shift);
                    index++;
                }
                j = value * value * products[index] / 2;
                j = ROUND_SHIFT(j, shift);
                score += j;
                index++;
            }
            line = linear + i * (nvalues + 1);
            score += (line[0] << (constantShift - f120)) / 2;
            shift = constantShift - f120 - 4;
            for (j = 0; j < nvalues; j++) {
                term = values[j] * line[j + 1];
                score += term << shift;
            }
            shift = constantShift - f116 * 2;
            for (k = 0; k < width; k++) {
                term = offset[k] * mean[k];
                score += term << shift;
            }
            StarRec_PAL_memcpy(out, mean, width * 4);
            resultConstants[i] = -score;
        }
    } else {
        for (k = 0; k < width * count; k++)
            vectors[k] = 0;
        for (i = 0; i < count; i++)
            resultConstants[i] = 0;
    }
    stats->f20 = (stats->f20 * 7 + 4) >> 3;
    stats->f24 = (sum * 7 + 4) >> 3;
    ret = 0;
    for (i = 0; i < count; i++) {
        term = counts[i] * 7 + 512;
        counts[i] = (term + 4) >> 3;
        sums = stats->sums + i * width;
        offset = model->offsets + i * width;
        for (k = 0; k < width; k++) {
            l = ROUND_SHIFT(offset[k] * 512, f116);
            sums[k] = (sums[k] * 7 + l + 4) >> 3;
        }
    }
done:
    internStarRec_PAL_free(diag);
    internStarRec_PAL_free(right);
    internStarRec_PAL_free(matrix);
    internStarRec_PAL_free(vector);
    return ret;
}
