/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CPMMEMediaRecorderDMS {
public:
    int mapA(const int &v) __asm__("FUN_087a5970");
    int mapB(const int &v) __asm__("FUN_087a59aa");
};

int CPMMEMediaRecorderDMS::mapA(const int &v)
{
    int r = 0;
    if (v == 7)
        r = 1;
    else if (v == 8)
        r = 2;
    else if (v == 9)
        r = 3;
    else if (v == 6)
        r = 5;
    else if (v == 11)
        r = 10;
    return r;
}

int CPMMEMediaRecorderDMS::mapB(const int &v)
{
    int r = 0;
    int a = v == 7 || v == 1;
    if (a || v == 11 || v == 10) {
        r = 1;
    } else {
        int b = v == 8 || v == 2;
        if (b) {
            r = 2;
        } else {
            int c = v == 9 || v == 3;
            if (c)
                r = 4;
        }
    }
    return r;
}
