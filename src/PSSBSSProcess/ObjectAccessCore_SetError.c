/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OAItem {
    int f0;
    int f4;
    int f8;
    int fc;
    char *error;
};

void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");

void ObjectAccessCore_SetError(struct OAItem *it, const char *msg) __asm__("FUN_080794b0");

void ObjectAccessCore_SetError(struct OAItem *it, const char *msg)
{
    char *p;

    if (it == 0)
        return;
    if (it->error != 0) {
        StarRec_PAL_free(it->error);
        it->error = 0;
    }
    if (msg == 0)
        return;
    p = internStarRec_PAL_calloc(StarRec_PAL_strlen(msg) + 1, 1);
    it->error = p;
    if (p != 0)
        StarRec_PAL_strcpy(p, msg);
}
