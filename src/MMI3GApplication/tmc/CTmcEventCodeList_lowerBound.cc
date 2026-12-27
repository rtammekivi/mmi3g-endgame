/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-guess-branch-probability */

int lowerBound(const unsigned *codes, int count, const unsigned &code) __asm__("FUN_080dd928");

inline int compareCodes(const unsigned &left, const unsigned &right)
{
    if (left > right)
        return 1;
    if (right > left)
        return -1;
    return 0;
}

int lowerBound(const unsigned *codes, int count, const unsigned &code)
{
    int position = 0;
    while (count > 0) {
        int half = count / 2;
        if (compareCodes(codes[position + half], code) < 0) {
            half++;
            count -= half;
            position += half;
            half = count;
        }
        count = half;
    }
    return position;
}
