int map_type(unsigned n);
int mask_a(int n);

void set_type_ext(int i, int type, int val, char *types, int *vals)
{
    int r = map_type(type);
    int t = r;

    switch (r) {
    case 2:
        t = 12;
        break;
    case 3:
        t = 13;
        break;
    case 4:
        t = 14;
        break;
    case 5:
        t = 15;
        break;
    case 6:
        t = 16;
        break;
    case 7:
        t = 17;
        break;
    case 8:
        t = 18;
        break;
    case 9:
        break;
    default:
        t = 0;
        break;
    }
    types[i] = t;
    vals[i] = val;
}

void set_type(int i, int type, int val, char *types, int *vals)
{
    types[i] = map_type(type);
    vals[i] = val;
}

int type_mask(int type)
{
    int ret = 0, t;

    t = map_type(type);
    if (t != 0)
        ret = mask_a(t);
    return ret;
}
