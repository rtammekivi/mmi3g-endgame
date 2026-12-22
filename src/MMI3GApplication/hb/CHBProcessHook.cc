/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV14CHBProcessHook=0x093d3fc0 _ZN14CHBProcessHookD1Ev=0x08069ffc _ZN14CHBProcessHookD0Ev=0x0806a024 _ZdlPv=0x0807e414 */
#pragma interface

class CHBProcessHook {
public:
    CHBProcessHook();
    virtual ~CHBProcessHook();

    static CHBProcessHook *s_instance __asm__("d_09a31264");
};

CHBProcessHook::~CHBProcessHook()
{
    if (s_instance == this)
        s_instance = 0;
}
