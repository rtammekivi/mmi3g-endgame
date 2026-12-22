/* asmtree-cflags: -gcc=3.4 -O0 */

int StarRec_MapToolError(unsigned short code) __asm__("FUN_080bca54");

int StarRec_MapToolError(unsigned short code)
{
    int error = -20;

    if (code == 0) {
        error = 0;
    } else if ((code & 127) == 16) {
        error = -3;
    } else if ((code & 0x7f00) == 0x5300) {
        switch (code) {
        case 0x53b0:
            error = -14;
            break;
        case 0x53d0:
            error = -10;
            break;
        case 0x53d1:
            error = -16;
            break;
        case 0x53d2:
            error = -14;
            break;
        case 0xd310:
            error = -3;
            break;
        case 0x53b1:
            error = -1000;
            break;
        case 0x53b2:
            error = -1000;
            break;
        case 0xd3da:
            error = -1000;
            break;
        case 0xd3db:
            error = -1000;
            break;
        case 0xd3c2:
            error = -1000;
            break;
        case 0xd3c0:
            error = -1000;
            break;
        case 0xd3c1:
            error = -1000;
            break;
        case 0xd3dd:
            error = -1000;
            break;
        case 0xd3de:
            error = -1000;
            break;
        case 0xd305:
            error = -10000;
            break;
        case 0xd38d:
            error = -10000;
            break;
        default:
            error = -20;
            break;
        }
    } else if ((code & 0x7f00) == 0x5100) {
        error = -1000;
    } else if ((code & 0x7f00) == 0x5000) {
        error = -1000;
    } else {
        error = -20;
    }
    return error;
}
