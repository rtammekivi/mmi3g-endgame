unsigned id_list_build(char *buf, unsigned size, uint64_t *ids, unsigned n)
{
    char tmp[24];
    char *p;
    unsigned i;
    int len;

    p = buf;
    i = 0;
    if (n) {
        len = sprintf(p, "%llu", ids[i++]);
        p += len;
    }
    for (; i < n; i++) {
        len = snprintf(tmp, sizeof(tmp), "%llu", ids[i]);
        if ((unsigned)(p - (buf - 2) + len) > size)
            break;
        *p++ = ',';
        memcpy(p, tmp, len + 1);
        p += len;
    }
    return i;
}

