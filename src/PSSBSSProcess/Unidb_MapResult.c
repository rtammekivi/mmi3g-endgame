/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int Unidb_NotSupported(void) __asm__("FUN_080b4488");
int Unidb_MapResult(int rc) __asm__("FUN_080b4498");

int Unidb_NotSupported(void)
{
    return -1;
}

int Unidb_MapResult(int rc)
{
    int ret;

    if (rc == 0)
        ret = 0;
    else if (rc == 1)
        ret = 1;
    else if (rc == 2)
        ret = 2;
    else if (rc == 3)
        ret = 3;
    else if (rc == 4)
        ret = 4;
    else if (rc == 5)
        ret = 5;
    else if (rc == 6)
        ret = 6;
    else if (rc == 7)
        ret = 7;
    else if (rc == 8)
        ret = 8;
    else if (rc == 9)
        ret = 9;
    else if (rc == 10)
        ret = 10;
    else if (rc == 11)
        ret = 11;
    else if (rc == 12)
        ret = 12;
    else if (rc == 13)
        ret = 13;
    else if (rc == 14)
        ret = 14;
    else if (rc == 15)
        ret = 15;
    else if (rc == 16)
        ret = 16;
    else if (rc == 17)
        ret = 17;
    else if (rc == 18)
        ret = 18;
    else if (rc == 19)
        ret = 19;
    else if (rc == 20)
        ret = 20;
    else if (rc == 21)
        ret = 21;
    else if (rc == 22)
        ret = 22;
    else if (rc == 23)
        ret = 23;
    else if (rc == 24)
        ret = 24;
    else if (rc == 25)
        ret = 25;
    else if (rc == 26)
        ret = 26;
    else if (rc == 100)
        ret = 100;
    else if (rc == 101)
        ret = 101;
    else
        ret = 200;
    return ret;
}
