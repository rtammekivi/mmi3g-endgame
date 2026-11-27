/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *DataAccess_GetSmlHandle(void *user) __asm__("FUN_080b39ec");
int DataAccess_SmlCheckUserHandle(void *handle) __asm__("FUN_080d7388");

int DataAccess_SmlUserCallback1(void *id, void *user) __asm__("FUN_080d75e8");
int DataAccess_SmlUserCallback2(void *id, void *user) __asm__("FUN_080d762c");
int DataAccess_SmlUserCallback3(void *id, void *user) __asm__("FUN_080d7670");
int DataAccess_SmlUserCallback4(void **p) __asm__("FUN_080d76b4");

int DataAccess_SmlUserCallback1(void *id, void *user)
{
    int ret = 1;

    if ((id == 0) | (user == 0))
        return 0x12;
    if (DataAccess_SmlCheckUserHandle(DataAccess_GetSmlHandle(id)) != 0)
        ret = 0x12;
    return ret;
}

int DataAccess_SmlUserCallback2(void *id, void *user)
{
    int ret = 1;

    if ((id == 0) | (user == 0))
        return 0x12;
    if (DataAccess_SmlCheckUserHandle(DataAccess_GetSmlHandle(id)) != 0)
        ret = 0x12;
    return ret;
}

int DataAccess_SmlUserCallback3(void *id, void *user)
{
    int ret = 1;

    if ((id == 0) | (user == 0))
        return 0x12;
    if (DataAccess_SmlCheckUserHandle(DataAccess_GetSmlHandle(id)) != 0)
        ret = 0x12;
    return ret;
}

int DataAccess_SmlUserCallback4(void **p)
{
    if (p != 0)
        DataAccess_SmlCheckUserHandle(DataAccess_GetSmlHandle(p[2]));
}
