/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
struct SHouseNumbers {
    char m_unknown0[56];
    unsigned char m_leftKind;
    unsigned char m_rightKind;
    int m_leftFrom;
    int m_leftTo;
    int m_rightFrom;
    int m_rightTo;
};

int houseNumberSide(const SHouseNumbers *way, int number) __asm__("FUN_08ed7fb4");

int houseNumberSide(const SHouseNumbers *way, int number)
{
    int side = 0;
    if (!way)
        return 0;
    switch (way->m_rightKind) {
    case 1:
    case 5:
        if (way->m_rightFrom == number)
            side = 1;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
        if ((way->m_rightFrom <= number && number <= way->m_rightTo && way->m_rightTo - way->m_rightFrom > 0)
            || (way->m_rightFrom >= number && number >= way->m_rightTo && way->m_rightFrom - way->m_rightTo > 0))
            side = 1;
        break;
    case 3:
    case 7:
    case 9:
    case 11:
    case 13:
    case 15:
        if ((way->m_rightFrom <= number && number <= way->m_rightTo && (number & 1) == (way->m_rightFrom & 1) && way->m_rightTo - way->m_rightFrom > 0)
            || (way->m_rightFrom >= number && number >= way->m_rightTo && (number & 1) == (way->m_rightFrom & 1)
                && way->m_rightFrom - way->m_rightTo > 0))
            side = 1;
        break;
    }
    switch (way->m_leftKind) {
    case 1:
    case 5:
        if (way->m_leftFrom == number)
            side--;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
        if ((way->m_leftFrom <= number && number <= way->m_leftTo && way->m_leftTo - way->m_leftFrom > 0)
            || (way->m_leftFrom >= number && number >= way->m_leftTo && way->m_leftFrom - way->m_leftTo > 0))
            side--;
        break;
    case 3:
    case 7:
    case 9:
    case 11:
    case 13:
    case 15:
        if ((way->m_leftFrom <= number && number <= way->m_leftTo && (number & 1) == (way->m_leftFrom & 1) && way->m_leftTo - way->m_leftFrom > 0)
            || (way->m_leftFrom >= number && number >= way->m_leftTo && (number & 1) == (way->m_leftFrom & 1)
                && way->m_leftFrom - way->m_leftTo > 0))
            side--;
        break;
    }
    return side;
}
