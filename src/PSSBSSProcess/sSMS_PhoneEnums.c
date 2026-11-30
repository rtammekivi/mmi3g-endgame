/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
int sSMS_MemStateFromPhone(unsigned int state) __asm__("FUN_08090f1c");
int sSMS_StorageFromPhone(unsigned int storage) __asm__("FUN_08090f46");
int sSMS_PropertyFromPhone(unsigned int prop) __asm__("FUN_08090f6c");

int sSMS_MemStateFromPhone(unsigned int state)
{
    int ret;

    switch (state) {
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 3;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

int sSMS_StorageFromPhone(unsigned int storage)
{
    int ret;

    switch (storage) {
    case 0:
        ret = 0;
        break;
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 2;
        break;
    default:
        ret = 6;
        break;
    }
    return ret;
}

int sSMS_PropertyFromPhone(unsigned int prop)
{
    int ret;

    switch (prop) {
    case 0:
        ret = 0;
        break;
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 2;
        break;
    default:
        ret = 4;
        break;
    }
    return ret;
}
