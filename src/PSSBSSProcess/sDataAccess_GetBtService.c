/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int sDataAccess_GetBtService(unsigned int type, int *service) __asm__("FUN_080646e4");

int sDataAccess_GetBtService(unsigned int type, int *service)
{
    int ret = 0;

    if (service == 0)
        ret = 1;
    else {
        switch (type) {
        case 0:
            *service = 0;
            break;
        case 1:
            *service = 1;
            break;
        case 2:
            *service = 2;
            break;
        case 3:
            *service = 3;
            break;
        case 4:
            *service = 4;
            break;
        case 5:
            *service = 5;
            break;
        case 6:
            *service = 6;
            break;
        case 7:
            *service = 7;
            break;
        default:
            *service = 8;
            break;
        }
    }
    return ret;
}
