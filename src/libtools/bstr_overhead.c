int StarRec_BStrGetStreamOverhead(int a, int b, int c, int *out)
{
    int rc = 0;
    if (out == 0)
        rc = 2;
    else {
        a <<= 3;
        a += 40;
        a += b * 2;
        a += c * 6;
        *out = a;
    }
    return rc;
}
