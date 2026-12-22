/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
int LogAdd(int a, int b) __asm__("FUN_0810e2d8");
int LogExp(int value) __asm__("FUN_0810e3cc");

struct ScoreHyps {
    int row;
    int count;
    int values[10];
    short *ids;
};

struct ScoreSums {
    int f0;
    int *weights;
    int *sums;
};

struct ScoreInput {
    int f0[3];
    int width;
    int *rows;
};

int ScoreSums_Add(struct ScoreSums *sums, struct ScoreHyps *hyps, struct ScoreInput *input) __asm__("FUN_0810b9bc");

int ScoreSums_Add(struct ScoreSums *sums, struct ScoreHyps *hyps, struct ScoreInput *input)
{
    int row = hyps->row;
    int *values = hyps->values;
    int *out;
    int id;
    short *ids = hyps->ids;
    int width = input->width;
    int sum;
    int count = hyps->count;
    int i;
    int *in;
    int *total = sums->sums;
    int *weights = sums->weights;
    int weight;
    int j;

    sum = 4095;
    for (i = 0; i < count; i++)
        sum = LogAdd(sum, values[i]);
    in = input->rows + row * width;
    for (i = 0; i < count; i++) {
        id = ids[i];
        weight = LogExp(values[i] - sum) << 7 >> 12;
        weights[id] += weight;
        out = total + id * width;
        for (j = 0; j < width; j++)
            out[j] += weight * in[j] >> 9;
    }
    return 0;
}
