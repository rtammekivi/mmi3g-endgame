int field_ptr_168(void *o, void **out);

int get_field_ptr2(char *p, void **out, unsigned short type)
{
    int ret = 0;

    if (out == 0)
        ret = 0x101;
    else if (p == 0)
        ret = 0x102;
    else
        switch (type) {
        case 0x3000:
            *out = p + 0xdc;
            break;
        case 0x4000:
            ret = field_ptr_168(*(void **)(p + 0xd8), out);
            break;
        default:
            ret = 0x201;
        }
    return ret;
}
