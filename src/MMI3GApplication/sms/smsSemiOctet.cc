/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-skip-blocks */
int smsDecodeSemiOctet(unsigned char *value, const unsigned char *octet) __asm__("FUN_08f77810");

int smsDecodeSemiOctet(unsigned char *value, const unsigned char *octet)
{
    unsigned char number = 0;
    int result = 1;
    int low = *octet & 0xf0;
    if (low <= 0xa0)
        number = low >> 4;
    else
        result = 0;
    int high = *octet & 0xf;
    if (high > 10)
        result = 0;
    if (result) {
        number += high * 10;
        *value = number;
    }
    return result;
}
