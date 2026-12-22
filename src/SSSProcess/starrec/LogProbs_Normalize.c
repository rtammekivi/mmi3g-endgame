/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int LogAdd(int a, int b) __asm__("FUN_0810e2d8");
int LogProbs_Normalize(int n, int *probs) __asm__("FUN_080cc964");

int LogProbs_Normalize(int n, int *probs)
{
    int ret = 0;
    int i;
    int sum;

    if (n == 1) {
        ret = *probs;
        *probs = 0;
    } else {
        for (i = 0; i < n; i++)
            probs[i] = (probs[i] + 65536) / 240;
        ret -= 65536;
        sum = probs[n - 1];
        for (i = n - 2; i >= 0; i--)
            sum = LogAdd(sum, probs[i]);
        for (i = 0; i < n; i++)
            probs[i] -= sum;
        ret += sum * 240;
    }
    return ret;
}
