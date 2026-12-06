/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern int guardA __asm__("d_09a37914");
extern const char *textA0 __asm__("d_09a37918");
extern const char *textA1 __asm__("d_09a3791c");
extern int tableA[8] __asm__("d_09cdcfb0");

int *getTableA() __asm__("FUN_0848a9a0");

int *getTableA()
{
    if (!guardA) {
        textA0 = (const char *)0x95237fc;
        textA1 = (const char *)0x9523880;
        tableA[0] = 10;
        tableA[1] = 14;
        tableA[2] = 0;
        tableA[3] = 33;
        tableA[6] = (int)textA0;
        tableA[7] = (int)textA1;
        tableA[4] = 10;
        tableA[5] = 0;
        guardA = 1;
    }
    return tableA;
}

extern int guardB __asm__("d_09a37920");
extern const char *textB0 __asm__("d_09a37924");
extern const char *textB1 __asm__("d_09a37928");
extern int tableB[8] __asm__("d_09cdcffc");

int *getTableB() __asm__("FUN_0848cb80");

int *getTableB()
{
    if (!guardB) {
        textB0 = (const char *)0x9523ac4;
        textB1 = (const char *)0x9523adc;
        tableB[0] = 4;
        tableB[1] = 6;
        tableB[2] = 0;
        tableB[3] = 6;
        tableB[6] = (int)textB0;
        tableB[7] = (int)textB1;
        tableB[4] = 2;
        tableB[5] = 0;
        guardB = 1;
    }
    return tableB;
}
