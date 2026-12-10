int map_type(unsigned n)
{
    switch (n) {
    case 0:
        return 7;
    case 1:
        return 8;
    case 2:
        return 5;
    case 3:
        return 6;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 2;
    case 7:
        return 1;
    case 25:
        return 9;
    }
    return 0;
}
