/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_dvd_obj;
extern "C" int atexit(void (*f)(void));
void nv_dvd_obj_ctor(nv_dvd_obj *o) __asm__("FUN_080c70c0");
void nv_dvd_obj_tcf(void) __asm__("FUN_080ca4c0");

nv_dvd_obj *nv_dvd_obj_get(void) __asm__("FUN_080c6f60");
nv_dvd_obj *nv_dvd_obj_get(void)
{
    if (!*(char *)0x08381364) {
        nv_dvd_obj_ctor((nv_dvd_obj *)0x0838136c);
        *(char *)0x08381364 = 1;
        atexit(nv_dvd_obj_tcf);
    }
    return (nv_dvd_obj *)0x0838136c;
}
