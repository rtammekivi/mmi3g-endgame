extern const char g_hex[] __asm__("d_0003b1f4") __attribute__((visibility("hidden")));

char *int_to_text(char *out, unsigned int value, int is_signed)
{
    char digits[12];
    char *p = out;

    if (value == 0)
        *p++ = '0';
    else {
        int n = 0;

        if (is_signed && (int)value < 0) {
            value = -value;
            *p++ = '-';
        }
        while (value != 0) {
            const unsigned int q = value / 10;

            digits[n++] = g_hex[value - q * 10];
            value = q;
        }
        while (n-- > 0)
            *p++ = digits[n];
    }
    *p = 0;
    return out;
}

char *byte_to_hex(char *out, unsigned char value)
{
    char *p = out;

    *p++ = g_hex[value >> 4];
    *p++ = g_hex[value & 15];
    *p = 0;
    return out;
}
