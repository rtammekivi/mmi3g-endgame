/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CHBSelectedParameterC1ERKP12CHBParameterRKt=0x08099580 */
class CHBParameter;

struct CHBSelectedParameter {
    CHBSelectedParameter(CHBParameter *const &parameter, const unsigned short &tag);

    CHBParameter *m_parameter;
    unsigned short m_tag;
};

CHBSelectedParameter::CHBSelectedParameter(CHBParameter *const &parameter, const unsigned short &tag)
    : m_parameter(parameter), m_tag(tag)
{
}
