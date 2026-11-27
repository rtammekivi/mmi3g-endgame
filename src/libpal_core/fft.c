#include "pal.h"

const short fftSinInt16[257] = {
    0, 402, 804, 1206, 1607, 2009, 2410, 2811, 3211, 3611, 4011, 4409,
    4807, 5205, 5601, 5997, 6392, 6786, 7179, 7571, 7961, 8351, 8739, 9126,
    9511, 9895, 10278, 10659, 11038, 11416, 11792, 12166, 12539, 12909, 13278, 13645,
    14009, 14372, 14732, 15090, 15446, 15799, 16150, 16499, 16845, 17189, 17530, 17868,
    18204, 18537, 18867, 19194, 19519, 19840, 20159, 20474, 20787, 21096, 21402, 21705,
    22004, 22301, 22594, 22883, 23169, 23452, 23731, 24006, 24278, 24546, 24811, 25072,
    25329, 25582, 25831, 26077, 26318, 26556, 26789, 27019, 27244, 27466, 27683, 27896,
    28105, 28309, 28510, 28706, 28897, 29085, 29268, 29446, 29621, 29790, 29955, 30116,
    30272, 30424, 30571, 30713, 30851, 30984, 31113, 31236, 31356, 31470, 31580, 31684,
    31785, 31880, 31970, 32056, 32137, 32213, 32284, 32350, 32412, 32468, 32520, 32567,
    32609, 32646, 32678, 32705, 32727, 32744, 32757, 32764, 32767, 32764, 32757, 32744,
    32727, 32705, 32678, 32646, 32609, 32567, 32520, 32468, 32412, 32350, 32284, 32213,
    32137, 32056, 31970, 31880, 31785, 31684, 31580, 31470, 31356, 31236, 31113, 30984,
    30851, 30713, 30571, 30424, 30272, 30116, 29955, 29790, 29621, 29446, 29268, 29085,
    28897, 28706, 28510, 28309, 28105, 27896, 27683, 27466, 27244, 27019, 26789, 26556,
    26318, 26077, 25831, 25582, 25329, 25072, 24811, 24546, 24278, 24006, 23731, 23452,
    23169, 22883, 22594, 22301, 22004, 21705, 21402, 21096, 20787, 20474, 20159, 19840,
    19519, 19194, 18867, 18537, 18204, 17868, 17530, 17189, 16845, 16499, 16150, 15799,
    15446, 15090, 14732, 14372, 14009, 13645, 13278, 12909, 12539, 12166, 11792, 11416,
    11038, 10659, 10278, 9895, 9511, 9126, 8739, 8351, 7961, 7571, 7179, 6786,
    6392, 5997, 5601, 5205, 4807, 4409, 4011, 3611, 3211, 2811, 2410, 2009,
    1607, 1206, 804, 402, 0,
};

const short fftCosInt16[257] = {
    32767, 32764, 32757, 32744, 32727, 32705, 32678, 32646, 32609, 32567, 32520, 32468,
    32412, 32350, 32284, 32213, 32137, 32056, 31970, 31880, 31785, 31684, 31580, 31470,
    31356, 31236, 31113, 30984, 30851, 30713, 30571, 30424, 30272, 30116, 29955, 29790,
    29621, 29446, 29268, 29085, 28897, 28706, 28510, 28309, 28105, 27896, 27683, 27466,
    27244, 27019, 26789, 26556, 26318, 26077, 25831, 25582, 25329, 25072, 24811, 24546,
    24278, 24006, 23731, 23452, 23169, 22883, 22594, 22301, 22004, 21705, 21402, 21096,
    20787, 20474, 20159, 19840, 19519, 19194, 18867, 18537, 18204, 17868, 17530, 17189,
    16845, 16499, 16150, 15799, 15446, 15090, 14732, 14372, 14009, 13645, 13278, 12909,
    12539, 12166, 11792, 11416, 11038, 10659, 10278, 9895, 9511, 9126, 8739, 8351,
    7961, 7571, 7179, 6786, 6392, 5997, 5601, 5205, 4807, 4409, 4011, 3611,
    3211, 2811, 2410, 2009, 1607, 1206, 804, 402, 0, -402, -804, -1206,
    -1607, -2009, -2410, -2811, -3211, -3611, -4011, -4409, -4807, -5205, -5601, -5997,
    -6392, -6786, -7179, -7571, -7961, -8351, -8739, -9126, -9511, -9895, -10278, -10659,
    -11038, -11416, -11792, -12166, -12539, -12909, -13278, -13645, -14009, -14372, -14732, -15090,
    -15446, -15799, -16150, -16499, -16845, -17189, -17530, -17868, -18204, -18537, -18867, -19194,
    -19519, -19840, -20159, -20474, -20787, -21096, -21402, -21705, -22004, -22301, -22594, -22883,
    -23169, -23452, -23731, -24006, -24278, -24546, -24811, -25072, -25329, -25582, -25831, -26077,
    -26318, -26556, -26789, -27019, -27244, -27466, -27683, -27896, -28105, -28309, -28510, -28706,
    -28897, -29085, -29268, -29446, -29621, -29790, -29955, -30116, -30272, -30424, -30571, -30713,
    -30851, -30984, -31113, -31236, -31356, -31470, -31580, -31684, -31785, -31880, -31970, -32056,
    -32137, -32213, -32284, -32350, -32412, -32468, -32520, -32567, -32609, -32646, -32678, -32705,
    -32727, -32744, -32757, -32764, -32767,
};

const float fftSinFloat[257] = {
    0.0f, 0.0122715402f, 0.0245412309f, 0.0368072204f, 0.0490676686f, 0.0613207407f,
    0.0735645592f, 0.0857973099f, 0.0980171412f, 0.110222213f, 0.122410677f, 0.134580716f,
    0.146730468f, 0.158858135f, 0.170961887f, 0.183039889f, 0.195090324f, 0.207111374f,
    0.219101235f, 0.231058106f, 0.242980182f, 0.254865646f, 0.266712755f, 0.27851969f,
    0.290284693f, 0.302005947f, 0.313681751f, 0.32531029f, 0.336889863f, 0.348418683f,
    0.359895051f, 0.371317178f, 0.382683426f, 0.393992037f, 0.405241311f, 0.416429549f,
    0.427555084f, 0.438616246f, 0.449611336f, 0.460538715f, 0.471396744f, 0.482183784f,
    0.492898196f, 0.50353837f, 0.514102757f, 0.524589658f, 0.534997642f, 0.545324981f,
    0.555570245f, 0.565731823f, 0.575808167f, 0.585797846f, 0.59569931f, 0.605511069f,
    0.615231574f, 0.624859512f, 0.634393275f, 0.643831551f, 0.653172851f, 0.662415802f,
    0.671558976f, 0.680601001f, 0.689540565f, 0.698376238f, 0.707106769f, 0.715730846f,
    0.724247098f, 0.732654274f, 0.740951121f, 0.749136388f, 0.757208824f, 0.765167296f,
    0.773010433f, 0.780737221f, 0.78834641f, 0.795836926f, 0.803207517f, 0.81045723f,
    0.817584813f, 0.824589312f, 0.831469595f, 0.838224709f, 0.84485358f, 0.851355195f,
    0.857728601f, 0.863972843f, 0.870086968f, 0.876070082f, 0.881921232f, 0.887639642f,
    0.893224299f, 0.898674488f, 0.903989315f, 0.909168005f, 0.914209783f, 0.919113874f,
    0.923879504f, 0.928506076f, 0.932992816f, 0.937339008f, 0.941544056f, 0.945607305f,
    0.949528158f, 0.953306019f, 0.956940353f, 0.960430503f, 0.963776052f, 0.966976464f,
    0.970031261f, 0.972939968f, 0.975702107f, 0.97831738f, 0.980785251f, 0.983105481f,
    0.985277653f, 0.987301409f, 0.989176512f, 0.990902662f, 0.992479503f, 0.993906975f,
    0.99518472f, 0.996312618f, 0.997290432f, 0.998118103f, 0.99879545f, 0.999322355f,
    0.999698818f, 0.999924719f, 1.0f, 0.999924719f, 0.999698818f, 0.999322355f,
    0.99879545f, 0.998118103f, 0.997290432f, 0.996312618f, 0.99518472f, 0.993906975f,
    0.992479503f, 0.990902662f, 0.989176512f, 0.987301409f, 0.985277653f, 0.983105481f,
    0.980785251f, 0.97831738f, 0.975702107f, 0.972939968f, 0.970031261f, 0.966976464f,
    0.963776052f, 0.960430503f, 0.956940353f, 0.953306019f, 0.949528158f, 0.945607305f,
    0.941544056f, 0.937339008f, 0.932992816f, 0.928506076f, 0.923879504f, 0.919113874f,
    0.914209783f, 0.909168005f, 0.903989315f, 0.898674488f, 0.893224299f, 0.887639642f,
    0.881921232f, 0.876070082f, 0.870086968f, 0.863972843f, 0.857728601f, 0.851355195f,
    0.84485358f, 0.838224709f, 0.831469595f, 0.824589312f, 0.817584813f, 0.81045723f,
    0.803207517f, 0.795836926f, 0.78834641f, 0.780737221f, 0.773010433f, 0.765167296f,
    0.757208824f, 0.749136388f, 0.740951121f, 0.732654274f, 0.724247098f, 0.715730846f,
    0.707106769f, 0.698376238f, 0.689540565f, 0.680601001f, 0.671558976f, 0.662415802f,
    0.653172851f, 0.643831551f, 0.634393275f, 0.624859512f, 0.615231574f, 0.605511069f,
    0.59569931f, 0.585797846f, 0.575808167f, 0.565731823f, 0.555570245f, 0.545324981f,
    0.534997642f, 0.524589658f, 0.514102757f, 0.50353837f, 0.492898196f, 0.482183784f,
    0.471396744f, 0.460538715f, 0.449611336f, 0.438616246f, 0.427555084f, 0.416429549f,
    0.405241311f, 0.393992037f, 0.382683426f, 0.371317178f, 0.359895051f, 0.348418683f,
    0.336889863f, 0.32531029f, 0.313681751f, 0.302005947f, 0.290284693f, 0.27851969f,
    0.266712755f, 0.254865646f, 0.242980182f, 0.231058106f, 0.219101235f, 0.207111374f,
    0.195090324f, 0.183039889f, 0.170961887f, 0.158858135f, 0.146730468f, 0.134580716f,
    0.122410677f, 0.110222213f, 0.0980171412f, 0.0857973099f, 0.0735645592f, 0.0613207407f,
    0.0490676686f, 0.0368072204f, 0.0245412309f, 0.0122715402f, 0.0f,
};

const float fftCosFloat[257] = {
    1.0f, 0.999924719f, 0.999698818f, 0.999322355f, 0.99879545f, 0.998118103f,
    0.997290432f, 0.996312618f, 0.99518472f, 0.993906975f, 0.992479503f, 0.990902662f,
    0.989176512f, 0.987301409f, 0.985277653f, 0.983105481f, 0.980785251f, 0.97831738f,
    0.975702107f, 0.972939968f, 0.970031261f, 0.966976464f, 0.963776052f, 0.960430503f,
    0.956940353f, 0.953306019f, 0.949528158f, 0.945607305f, 0.941544056f, 0.937339008f,
    0.932992816f, 0.928506076f, 0.923879504f, 0.919113874f, 0.914209783f, 0.909168005f,
    0.903989315f, 0.898674488f, 0.893224299f, 0.887639642f, 0.881921232f, 0.876070082f,
    0.870086968f, 0.863972843f, 0.857728601f, 0.851355195f, 0.84485358f, 0.838224709f,
    0.831469595f, 0.824589312f, 0.817584813f, 0.81045723f, 0.803207517f, 0.795836926f,
    0.78834641f, 0.780737221f, 0.773010433f, 0.765167296f, 0.757208824f, 0.749136388f,
    0.740951121f, 0.732654274f, 0.724247098f, 0.715730846f, 0.707106769f, 0.698376238f,
    0.689540565f, 0.680601001f, 0.671558976f, 0.662415802f, 0.653172851f, 0.643831551f,
    0.634393275f, 0.624859512f, 0.615231574f, 0.605511069f, 0.59569931f, 0.585797846f,
    0.575808167f, 0.565731823f, 0.555570245f, 0.545324981f, 0.534997642f, 0.524589658f,
    0.514102757f, 0.50353837f, 0.492898196f, 0.482183784f, 0.471396744f, 0.460538715f,
    0.449611336f, 0.438616246f, 0.427555084f, 0.416429549f, 0.405241311f, 0.393992037f,
    0.382683426f, 0.371317178f, 0.359895051f, 0.348418683f, 0.336889863f, 0.32531029f,
    0.313681751f, 0.302005947f, 0.290284693f, 0.27851969f, 0.266712755f, 0.254865646f,
    0.242980182f, 0.231058106f, 0.219101235f, 0.207111374f, 0.195090324f, 0.183039889f,
    0.170961887f, 0.158858135f, 0.146730468f, 0.134580716f, 0.122410677f, 0.110222213f,
    0.0980171412f, 0.0857973099f, 0.0735645592f, 0.0613207407f, 0.0490676686f, 0.0368072204f,
    0.0245412309f, 0.0122715402f, 0.0f, -0.0122715402f, -0.0245412309f, -0.0368072204f,
    -0.0490676686f, -0.0613207407f, -0.0735645592f, -0.0857973099f, -0.0980171412f, -0.110222213f,
    -0.122410677f, -0.134580716f, -0.146730468f, -0.158858135f, -0.170961887f, -0.183039889f,
    -0.195090324f, -0.207111374f, -0.219101235f, -0.231058106f, -0.242980182f, -0.254865646f,
    -0.266712755f, -0.27851969f, -0.290284693f, -0.302005947f, -0.313681751f, -0.32531029f,
    -0.336889863f, -0.348418683f, -0.359895051f, -0.371317178f, -0.382683426f, -0.393992037f,
    -0.405241311f, -0.416429549f, -0.427555084f, -0.438616246f, -0.449611336f, -0.460538715f,
    -0.471396744f, -0.482183784f, -0.492898196f, -0.50353837f, -0.514102757f, -0.524589658f,
    -0.534997642f, -0.545324981f, -0.555570245f, -0.565731823f, -0.575808167f, -0.585797846f,
    -0.59569931f, -0.605511069f, -0.615231574f, -0.624859512f, -0.634393275f, -0.643831551f,
    -0.653172851f, -0.662415802f, -0.671558976f, -0.680601001f, -0.689540565f, -0.698376238f,
    -0.707106769f, -0.715730846f, -0.724247098f, -0.732654274f, -0.740951121f, -0.749136388f,
    -0.757208824f, -0.765167296f, -0.773010433f, -0.780737221f, -0.78834641f, -0.795836926f,
    -0.803207517f, -0.81045723f, -0.817584813f, -0.824589312f, -0.831469595f, -0.838224709f,
    -0.84485358f, -0.851355195f, -0.857728601f, -0.863972843f, -0.870086968f, -0.876070082f,
    -0.881921232f, -0.887639642f, -0.893224299f, -0.898674488f, -0.903989315f, -0.909168005f,
    -0.914209783f, -0.919113874f, -0.923879504f, -0.928506076f, -0.932992816f, -0.937339008f,
    -0.941544056f, -0.945607305f, -0.949528158f, -0.953306019f, -0.956940353f, -0.960430503f,
    -0.963776052f, -0.966976464f, -0.970031261f, -0.972939968f, -0.975702107f, -0.97831738f,
    -0.980785251f, -0.983105481f, -0.985277653f, -0.987301409f, -0.989176512f, -0.990902662f,
    -0.992479503f, -0.993906975f, -0.99518472f, -0.996312618f, -0.997290432f, -0.998118103f,
    -0.99879545f, -0.999322355f, -0.999698818f, -0.999924719f, -1.0f,
};


typedef struct {
    unsigned int size;
    unsigned int maxSize;
    void *buf;
} Fft;

int StarRec_PAL_FFTInit_Float(Fft **fft, int type, unsigned int n)
{
    int ret = 0;

    if ((n & (n - 1)) != 0)
        ret = 3;
    if (n - 4 > 508)
        ret = 3;
    if (ret == 0) {
        *fft = internStarRec_PAL_calloc(1, sizeof(Fft));
        if (*fft == NULL) {
            ret = 1;
        } else {
            (*fft)->maxSize = 512;
            (*fft)->size = type == 1 ? 0 : n;
            if (type == 0) {
                (*fft)->buf = internStarRec_PAL_calloc(n, sizeof(float));
                if ((*fft)->buf == NULL) {
                    internStarRec_PAL_free(*fft);
                    ret = 1;
                    *fft = NULL;
                }
            }
        }
    }
    return ret;
}

void StarRec_PAL_FFTDeInit_Float(Fft **fft)
{
    if (fft != NULL && *fft != NULL) {
        internStarRec_PAL_free((*fft)->buf);
        internStarRec_PAL_free(*fft);
        *fft = NULL;
    }
}

void StarRec_PAL_FFTGetMaxSize_Float(Fft *fft, unsigned int *size, unsigned int *maxSize)
{
    if (fft != NULL) {
        if (size != NULL)
            *size = fft->size;
        if (maxSize != NULL)
            *maxSize = fft->maxSize;
    }
}

static void fftCoreFloat(float *data, int sign, unsigned int n)
{
    float fsign = sign;
    unsigned int half = n >> 1;
    unsigned int i, j, m, mmax, istep, step, k;
    float wr, wi, tr, ti;
    const float *cosT = fftCosFloat;
    const float *sinT = fftSinFloat;

    j = half + 1;
    for (i = 3; i < n; i += 2) {
        if (j > i) {
            tr = data[j - 1];
            data[j - 1] = data[i - 1];
            data[i - 1] = tr;
            tr = data[j];
            data[j] = data[i];
            data[i] = tr;
        }
        m = half;
        while (m > 1 && j > m) {
            j -= m;
            m >>= 1;
        }
        j += m;
    }
    step = 256;
    for (mmax = 2; mmax < n; mmax = istep) {
        istep = mmax << 1;
        k = 0;
        for (m = 1; m < mmax; m += 2) {
            wr = cosT[k];
            wi = sinT[k] * fsign;
            for (i = m; i < n; i += istep) {
                j = i + mmax;
                tr = wr * data[j - 1] - wi * data[j];
                ti = wr * data[j] + wi * data[j - 1];
                data[j - 1] = data[i - 1] - tr;
                data[j] = data[i] - ti;
                data[i - 1] += tr;
                data[i] += ti;
            }
            k += step;
        }
        step >>= 1;
    }
}

void StarRec_PAL_FFTCplx_Float(Fft *fft, const float *in, float *out, unsigned int n)
{
    float *buf = (float *)in;
    unsigned int i, j;

    if (out != NULL) {
        buf = fft->buf;
        j = 0;
        for (i = 0; i < n; i++) {
            buf[j++] = in[2 * i];
            buf[j++] = in[2 * i + 1];
        }
    }
    fftCoreFloat(buf, -1, n * 2);
    if (out != NULL) {
        j = 0;
        for (i = 0; i < n; i++) {
            out[2 * i] = buf[j++];
            out[2 * i + 1] = buf[j++];
        }
    }
}

void StarRec_PAL_IFFTCplx_Float(Fft *fft, const float *in, float *out, unsigned int n)
{
    float *buf = (float *)in;
    unsigned int i, j;

    if (out != NULL) {
        buf = fft->buf;
        j = 0;
        for (i = 0; i < n; i++) {
            buf[j++] = in[2 * i];
            buf[j++] = in[2 * i + 1];
        }
    }
    fftCoreFloat(buf, 1, n * 2);
    if (out != NULL) {
        j = 0;
        for (i = 0; i < n; i++) {
            out[2 * i] = buf[j++];
            out[2 * i + 1] = buf[j++];
        }
    }
}

static void fftRealFloat(float *data, int sign, unsigned int n)
{
    float c2 = sign == -1 ? 1.0f : -1.0f;
    unsigned int half = n >> 1;
    unsigned int step = 1, t = 512, i, k;
    float wr, wi, a, b, tr, ti;

    for (;;) {
        if (t <= n)
            break;
        t >>= 1;
        step += step;
    }
    k = step;
    data[half + 1] = -data[half + 1];
    if (sign == -1) {
        tr = data[0] + data[1];
        ti = data[0] - data[1];
        data[0] = tr;
        data[1] = ti;
    } else {
        float x = (data[0] - data[1]) * 0.5f;
        float h = (data[0] + data[1]) * 0.5f;
        data[1] = x;
        data[0] = h;
    }
    for (i = 2; i < half; i += 2, step += k) {
        a = data[i] - data[n - i];
        b = data[i + 1] + data[n - i + 1];
        wr = fftCosFloat[step];
        wi = fftSinFloat[step];
        wr *= c2;
        tr = wi * a - wr * b;
        ti = wr * a + wi * b;
        a = data[i] + data[n - i];
        b = data[i + 1] - data[n - i + 1];
        data[i] = (a - tr) * 0.5f;
        data[i + 1] = (b - ti) * 0.5f;
        data[n - i] = (a + tr) * 0.5f;
        data[n - i + 1] = (b + ti) * -0.5f;
    }
}

void StarRec_PAL_FFTReal_Float(Fft *fft, const float *in, float *out, unsigned int n)
{
    float *buf = (float *)in;

    if (out != NULL) {
        buf = fft->buf;
        StarRec_PAL_memcpy(buf, in, n * sizeof(float));
    }
    fftCoreFloat(buf, -1, n);
    fftRealFloat(buf, -1, n);
    if (out != NULL)
        StarRec_PAL_memcpy(out, buf, n * sizeof(float));
}

void StarRec_PAL_IFFTReal_Float(Fft *fft, const float *in, float *out, unsigned int n)
{
    float *buf = (float *)in;

    if (out != NULL) {
        buf = fft->buf;
        StarRec_PAL_memcpy(buf, in, n * sizeof(float));
    }
    fftRealFloat(buf, 1, n);
    fftCoreFloat(buf, 1, n);
    if (out != NULL)
        StarRec_PAL_memcpy(out, buf, n * sizeof(float));
}

int StarRec_PAL_FFTInit_Int16(Fft **fft, int type, unsigned int n)
{
    int ret = 0;

    if ((n & (n - 1)) != 0)
        ret = 3;
    if (n - 4 > 508)
        ret = 3;
    if (ret == 0) {
        *fft = internStarRec_PAL_calloc(1, sizeof(Fft));
        if (*fft == NULL) {
            ret = 1;
        } else {
            (*fft)->maxSize = 512;
            (*fft)->size = type == 1 ? 0 : n;
            if (type == 0) {
                (*fft)->buf = internStarRec_PAL_calloc(n, sizeof(short));
                if ((*fft)->buf == NULL) {
                    internStarRec_PAL_free(*fft);
                    ret = 1;
                    *fft = NULL;
                }
            }
        }
    }
    return ret;
}

void StarRec_PAL_FFTDeInit_Int16(Fft **fft)
{
    if (fft != NULL && *fft != NULL) {
        internStarRec_PAL_free((*fft)->buf);
        internStarRec_PAL_free(*fft);
        *fft = NULL;
    }
}

void StarRec_PAL_FFTGetMaxSize_Int16(Fft *fft, unsigned int *size, unsigned int *maxSize)
{
    if (fft != NULL) {
        if (size != NULL)
            *size = fft->size;
        if (maxSize != NULL)
            *maxSize = fft->maxSize;
    }
}

static short fftRealInt16(short *data, int sign, unsigned int n)
{
    int c2 = sign == -1 ? 1 : -1;
    unsigned int half = n >> 1;
    unsigned int step = 1, t = 512, i, k;
    short wr, wi, a, b;
    int tr, ti;

    for (;;) {
        if (t <= n)
            break;
        t >>= 1;
        step += step;
    }
    k = step;
    data[half] = (data[half] + 1) >> 1;
    data[half + 1] = (-data[half + 1] + 1) >> 1;
    if (sign == -1) {
        tr = (data[0] + data[1] + 1) >> 1;
        ti = (data[0] - data[1] + 1) >> 1;
        data[0] = tr;
        data[1] = ti;
    } else {
        int x = (unsigned int)(data[0] - data[1] + 2) >> 2;
        int y = (unsigned int)(data[0] + data[1] + 2) >> 2;
        data[1] = x;
        data[0] = y;
    }
    for (i = 2; i < half; i += 2, step += k) {
        wr = (short)c2 * fftCosInt16[step];
        wi = fftSinInt16[step];
        a = (data[i] - data[n - i] + 1) >> 1;
        b = (data[i + 1] + data[n - i + 1] + 1) >> 1;
        tr = (wi * a - wr * b + 16384) >> 15;
        ti = (wr * a + wi * b + 16384) >> 15;
        a = (data[i] + data[n - i] + 1) >> 1;
        b = (data[i + 1] - data[n - i + 1] + 1) >> 1;
        data[i] = (a - tr) >> 1;
        data[i + 1] = (b - ti) >> 1;
        data[n - i] = (a + tr) >> 1;
        data[n - i + 1] = -(b + ti) >> 1;
    }
    return 1;
}

static short fftCoreInt16(short *data, int sign, unsigned int n)
{
    unsigned int half = n >> 1;
    unsigned int i, j, m, mmax, istep, step, k;
    int wr, wi;
    short first, shift, sh;
    int round, round2;
    short scale;
    int tr, ti, a, b;

    j = half + 1;
    for (i = 3; i < n; i += 2) {
        if (j > i) {
            tr = data[j - 1];
            data[j - 1] = data[i - 1];
            data[i - 1] = tr;
            tr = data[j];
            data[j] = data[i];
            data[i] = tr;
        }
        m = half;
        while (m > 1 && j > m) {
            j -= m;
            m >>= 1;
        }
        j += m;
    }
    step = 256;
    mmax = 2;
    scale = 0;
    first = 1;
    while (mmax < n) {
        istep = mmax << 1;
        shift = 0;
        round = 0;
        sh = 15;
        round2 = 16384;
        k = 0;
        if (first > 0) {
            shift = StarRec_PAL_GetMaxBitLen_Int16(data, n) - 13;
            if (shift > 0) {
                round = 1 << (shift - 1);
                sh = shift + 15;
                round2 = 1 << (sh - 1);
            } else {
                shift = 0;
            }
            first = 0;
        }
        scale += shift;
        for (m = 1; m < mmax; m += 2) {
            wr = fftCosInt16[k];
            wi = fftSinInt16[k] * sign;
            for (i = m; i < n; i += istep) {
                j = i + mmax;
                tr = (short)((wr * data[j - 1] - wi * data[j] + round2) >> sh);
                ti = (short)((wr * data[j] + wi * data[j - 1] + round2) >> sh);
                a = (short)((data[i - 1] + round) >> shift);
                b = (short)((data[i] + round) >> shift);
                data[j - 1] = a - tr;
                data[j] = b - ti;
                data[i - 1] = a + tr;
                data[i] = b + ti;
            }
            k += step;
        }
        mmax = istep;
        step >>= 1;
        first++;
    }
    return scale;
}

short StarRec_PAL_IFFTReal_Int16(Fft *fft, const short *in, short *out, unsigned int n)
{
    short *buf = (short *)in;
    short s;

    if (out != NULL) {
        buf = fft->buf;
        StarRec_PAL_memcpy(buf, in, n * sizeof(short));
    }
    s = fftRealInt16(buf, 1, n);
    s += fftCoreInt16(buf, 1, n);
    if (out != NULL)
        StarRec_PAL_memcpy(out, buf, n * sizeof(short));
    return s;
}

short StarRec_PAL_FFTReal_Int16(Fft *fft, const short *in, short *out, unsigned int n)
{
    short *buf = (short *)in;
    short s;

    if (out != NULL) {
        buf = fft->buf;
        StarRec_PAL_memcpy(buf, in, n * sizeof(short));
    }
    s = fftCoreInt16(buf, -1, n);
    s += fftRealInt16(buf, -1, n);
    if (out != NULL)
        StarRec_PAL_memcpy(out, buf, n * sizeof(short));
    return s;
}

short StarRec_PAL_IFFTCplx_Int16(Fft *fft, const short *in, short *out, unsigned int n)
{
    short *buf = (short *)in;
    short s;

    if (out != NULL) {
        buf = fft->buf;
        StarRec_PAL_memcpy(buf, in, n * 2 * sizeof(short));
    }
    s = fftCoreInt16(buf, 1, n * 2);
    if (out != NULL)
        StarRec_PAL_memcpy(out, buf, n * 2 * sizeof(short));
    return s;
}

short StarRec_PAL_FFTCplx_Int16(Fft *fft, const short *in, short *out, unsigned int n)
{
    short *buf = (short *)in;
    short s;

    if (out != NULL) {
        buf = fft->buf;
        StarRec_PAL_memcpy(buf, in, n * 2 * sizeof(short));
    }
    s = fftCoreInt16(buf, -1, n * 2);
    if (out != NULL)
        StarRec_PAL_memcpy(out, buf, n * 2 * sizeof(short));
    return s;
}

short StarRec_PAL_GetMaxBitLen_Int16(const short *data, unsigned int n)
{
    unsigned int acc = 0;
    unsigned int bits = 0;

    while (n != 0) {
        acc |= *data * *data;
        data++;
        n--;
    }
    while (acc != 0) {
        bits++;
        acc >>= 1;
    }
    if (bits / 2 * 2 != bits)
        bits++;
    return bits / 2;
}
