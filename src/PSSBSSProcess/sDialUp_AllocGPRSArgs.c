/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpGPRSArgs {
    char *device;
    char *apn;
    char *username;
    char *password;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
struct DialUpGPRSArgs *sDialUp_AllocGPRSArgs(int deviceLen, int apnLen, int usernameLen, int passwordLen) __asm__("FUN_08160cd4");

struct DialUpGPRSArgs *sDialUp_AllocGPRSArgs(int deviceLen, int apnLen, int usernameLen, int passwordLen)
{
    struct DialUpGPRSArgs *a;

    a = internStarRec_PAL_malloc(deviceLen + apnLen + usernameLen + passwordLen + 20);
    if (a != 0) {
        a->device = (char *)(a + 1);
        a->apn = a->device + deviceLen + 1;
        a->username = a->apn + apnLen + 1;
        a->password = a->username + usernameLen + 1;
    }
    return a;
}
