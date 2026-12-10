int field_ptr_5c(void *o, void **out);

int get_field_ptr(char *p, void **out, unsigned short type)
{
    int ret = 0;

    if (p == 0)
        ret = 0x102;
    else
        switch (type) {
        case 0x1000:
            *out = p + 100;
            break;
        case 0x4800:
            ret = field_ptr_5c(*(void **)(p + 72), out);
            break;
        default:
            ret = 0x201;
        }
    return ret;
}
