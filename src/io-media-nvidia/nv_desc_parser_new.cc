/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct INvDescriptorListener;

struct CNvDescriptorParser {
    CNvDescriptorParser(INvDescriptorListener *l);
    char d[0x80c];
};

CNvDescriptorParser *nv_desc_parser_new(INvDescriptorListener *l) __asm__("FUN_08113bc0");

CNvDescriptorParser *nv_desc_parser_new(INvDescriptorListener *l)
{
    return new CNvDescriptorParser(l);
}
