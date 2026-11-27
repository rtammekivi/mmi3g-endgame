/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpCSDArgs {
    char *device;
    char *number;
    char *username;
    char *password;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
struct DialUpCSDArgs *sDialUp_AllocCSDArgs(int deviceLen, int numberLen, int usernameLen, int passwordLen) __asm__("FUN_08160c88");

struct DialUpCSDArgs *sDialUp_AllocCSDArgs(int deviceLen, int numberLen, int usernameLen, int passwordLen)
{
    struct DialUpCSDArgs *a;

    a = internStarRec_PAL_malloc(deviceLen + numberLen + usernameLen + passwordLen + 20);
    if (a != 0) {
        a->device = (char *)(a + 1);
        a->number = a->device + deviceLen + 1;
        a->username = a->number + numberLen + 1;
        a->password = a->username + usernameLen + 1;
    }
    return a;
}
