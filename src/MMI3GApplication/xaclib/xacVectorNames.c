/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

typedef struct {
    int m_vector;
    char m_pad4[16];
    unsigned m_flags;
} SXacNamedVector;

int xacNameText(int name, char *text) __asm__("FUN_08279de8");
int xacCompareText(const char *a, const char *b) __asm__("FUN_08277bd8");
int xacGetVectorNames(int vector, int language, int size, short *count, int *names, int *kinds) __asm__("FUN_08274558");
int xacHasVectorName(const SXacNamedVector *vector, const char *name) __asm__("FUN_082753bc");

int xacHasVectorName(const SXacNamedVector *vector, const char *name)
{
    int names[20];
    int kinds[20];
    short count;
    char text[224];
    unsigned mask = 0x40000000;
    short i;

    if (!vector)
        return 0;
    if (!name)
        return 0;
    if (!(vector->m_flags & mask))
        return 0;
    if (!xacGetVectorNames(vector->m_vector, 2, 20, &count, names, kinds)) {
        for (i = 0; i < count; i++)
            if (kinds[i] == 1)
                if (!xacNameText(names[i], text))
                    if (!xacCompareText(name, text))
                        return 1;
    }
    return 0;
}
