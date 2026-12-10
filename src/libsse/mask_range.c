int mask_range(int n)
{
    switch (n) {
    case 9:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        return 1;
    }
    return 0;
}
