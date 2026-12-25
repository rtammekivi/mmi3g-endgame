/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct PenaltyTable {
    int f0;
    int f4;
    int f8;
    int max;
    unsigned char *data;
    int *index;
};

void Features_AddPenalties(int phone, struct PenaltyTable *table, int count, short *values, int *scores)
    __asm__("FUN_0810d4e0");

void Features_AddPenalties(int phone, struct PenaltyTable *table, int count, short *values, int *scores)
{
    int *index;
    unsigned char *data = table->data;
    int max = table->max;
    int i;
    int pos;
    int last;
    int sum;
    int penalty;
    int first;
    int value;

    if (data == 0) {
        for (i = 0; i < count; i++)
            scores[i] += max;
    } else {
        index = table->index;
        for (i = 0; i < count; i++) {
            pos = index[values[i]];
            last = index[values[i] + 1] - 1;
            first = 1;
            sum = 0;
            penalty = max;
            while (pos <= last && sum <= phone) {
                value = data[pos];
                if (first != 0) {
                    sum += value;
                    first = value == 255;
                } else {
                    if (sum == phone) {
                        penalty = value;
                        break;
                    }
                    first = 1;
                }
                pos++;
            }
            scores[i] += penalty << 4;
            if (scores[i] > table->max)
                scores[i] = table->max;
        }
    }
}
