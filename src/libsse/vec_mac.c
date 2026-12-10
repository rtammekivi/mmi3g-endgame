void vec_mac(float *dst, const float *a, const float *b, int n)
{
    while (n > 0) {
        *dst++ += *a++ * *b++;
        n--;
    }
}
