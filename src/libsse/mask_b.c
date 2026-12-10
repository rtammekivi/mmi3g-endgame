int mask_b(int n)
{
    int r = 0;

    switch (n) {
    case 1:
        r = 8;
        break;
    case 2:
    case 3:
    case 4:
    case 12:
    case 13:
    case 14:
        r = 4;
        break;
    case 5:
    case 6:
    case 15:
    case 16:
        r = 2;
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 17:
    case 18:
        r = 1;
        break;
    }
    return r;
}
