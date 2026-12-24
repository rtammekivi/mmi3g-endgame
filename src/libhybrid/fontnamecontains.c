static __inline__ int hgSameLetter(unsigned short a, unsigned short b)
{
    int x = (unsigned short)(a - 'a') <= 'z' - 'a' ? (unsigned short)(a - 32) : a;
    int y = (unsigned short)(b - 'a') <= 'z' - 'a' ? (unsigned short)(b - 32) : b;

    return x == y;
}

int hgFontNameContains(const unsigned short *word, const unsigned short *name)
{
    int i = 0;
    int j;

    if (word == 0 || name == 0)
        return 0;
    while (name[i] != 0) {
        if (hgSameLetter(name[i], word[0])) {
            j = 1;
            while (word[j] != 0) {
                if (name[i + j] == 0)
                    return 0;
                if (!hgSameLetter(name[i + j], word[j]))
                    break;
                j++;
            }
            if (word[j] == 0)
                return 1;
        }
        i++;
    }
    return 0;
}
