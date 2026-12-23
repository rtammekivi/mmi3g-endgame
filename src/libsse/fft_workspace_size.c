#define ALIGN(x) (((x) + 7) & ~7)
int fft_workspace_size(int n, int *size)
{
    int ret = 0;
    int m;

    if (n > 512)
        ret = 2;
    else if (size == 0)
        ret = 2;
    else {
        m = (n + 2) / 2;
        *size = ALIGN(m * 8) + 16;
    }
    return ret;
}
