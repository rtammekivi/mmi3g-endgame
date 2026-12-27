/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct DecoderTransform {
    int width;
    int rows;
    int size;
    int f12;
    short *matrix;
    int missing;
    short *data;
};

int Decoder_Transform(struct DecoderTransform *transform, const int *in, int *out, int *ready) __asm__("FUN_0810d7b0");

int Decoder_Transform(struct DecoderTransform *transform, const int *in, int *out, int *ready)
{
    int width = transform->width;
    int i;
    int j;
    short *p;
    int count;

    *ready = 0;
    if (transform->missing == transform->rows) {
        int half = transform->rows / 2;

        p = transform->data + width * half;
        for (i = half; i < transform->rows; i++) {
            for (j = 0; j < width; j++)
                p[j] = in[j];
            p += width;
        }
        transform->missing -= transform->rows - half;
    } else {
        short *from;

        count = width * (transform->rows - 1);
        p = transform->data;
        from = p + width;
        for (i = 0; i < count; i++)
            p[i] = from[i];
        p = transform->data + count;
        for (j = 0; j < width; j++)
            p[j] = in[j];
        if (transform->missing > 1) {
            transform->missing--;
        } else {
            short *matrix = transform->matrix;

            count = width * transform->rows;
            for (i = 0; i < transform->size; i++) {
                short *end;
                int sum = 0;

                p = transform->data;
                end = p + count - 9;
                while (p <= end) {
                    sum += p[0] * matrix[0];
                    sum += p[1] * matrix[1];
                    p += 2;
                    matrix += 2;
                    sum += *p++ * *matrix++;
                    sum += *p++ * *matrix++;
                    sum += *p++ * *matrix++;
                    sum += *p++ * *matrix++;
                    sum += *p++ * *matrix++;
                    sum += *p++ * *matrix++;
                    sum += *p++ * *matrix++;
                }
                end += 9;
                while (p < end)
                    sum += *p++ * *matrix++;
                out[i] = sum / 2048;
            }
            *ready = 1;
        }
    }
    return 0;
}
