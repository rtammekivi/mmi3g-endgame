/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
class CNvDescriptor;

struct CNvDescriptorParser {
    int OnStuffing(CNvDescriptor *d) __asm__("FUN_081b3900");
};

int CNvDescriptorParser::OnStuffing(CNvDescriptor *)
{
    return 0;
}
