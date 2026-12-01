/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
class CNvDescriptor;

struct CNvDescriptorParser {
    int OnLinkage(CNvDescriptor *d) __asm__("FUN_081b55e0");
};

int CNvDescriptorParser::OnLinkage(CNvDescriptor *)
{
    return 0;
}
