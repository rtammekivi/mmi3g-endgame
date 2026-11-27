/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");

unsigned int GPhoneTimer_Now(void) __asm__("FUN_0815cdd0");
unsigned int GPhoneTimer_Deadline(unsigned int ms) __asm__("FUN_0815cde4");
int GPhoneTimer_Pending(unsigned int deadline) __asm__("FUN_0815ce04");

unsigned int GPhoneTimer_Now(void)
{
    return StarRec_PAL_GetTickCount();
}

unsigned int GPhoneTimer_Deadline(unsigned int ms)
{
    return GPhoneTimer_Now() + ms;
}

int GPhoneTimer_Pending(unsigned int deadline)
{
    if (GPhoneTimer_Now() >= deadline)
        return 0;
    return 1;
}
