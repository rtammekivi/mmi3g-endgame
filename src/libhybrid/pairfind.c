int hgPairFind(const unsigned short *t, int n, int key)
{
    int i = n - 1;

    do {
        if (t[i * 2 + 1] == key)
            return t[i * 2];
        i--;
    } while (i >= 0);
    return -1;
}
