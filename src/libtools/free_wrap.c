extern void internStarRec_PAL_free(void *p);

void free_ptr(void *p) __asm__("FUN_00024ae0");

void free_ptr(void *p)
{
    internStarRec_PAL_free(p);
}
