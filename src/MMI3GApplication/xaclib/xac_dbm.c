/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

typedef struct {
    int m_factors[8][8][8];
    int m_sizes[8];
} SXacScaleTable;

extern SXacScaleTable *g_scaleTable __asm__("d_09a32c2c");

int xacScale(int value, unsigned layer, unsigned kind, unsigned index) __asm__("FUN_0827e410");
int xacGetScaleFactor(unsigned layer, unsigned kind, unsigned index) __asm__("FUN_0827e458");
int xacScaleSize(int value, unsigned layer) __asm__("FUN_0827e49c");
int xacCountDigits(int value) __asm__("FUN_0827f84c");

int xacScale(int value, unsigned layer, unsigned kind, unsigned index)
{
    if ((unsigned short)layer > 7)
        return 0;
    if ((unsigned short)kind > 7)
        return 0;
    if ((unsigned short)index > 7)
        return 0;
    return value * g_scaleTable->m_factors[layer][kind][index];
}

int xacGetScaleFactor(unsigned layer, unsigned kind, unsigned index)
{
    if ((unsigned short)layer > 7)
        return 0;
    if ((unsigned short)kind > 7)
        return 0;
    if ((unsigned short)index > 7)
        return 0;
    return g_scaleTable->m_factors[layer][kind][index];
}

int xacScaleSize(int value, unsigned layer)
{
    if (layer < 8)
        return value * g_scaleTable->m_sizes[layer];
    return 0;
}

int xacCountDigits(int value)
{
    if (value <= 0)
        return 0;
    if (value <= 1)
        return 1;
    if (value <= 9)
        return 2;
    return 3;
}
