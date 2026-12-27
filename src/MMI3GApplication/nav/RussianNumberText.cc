/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CRussianTextC1EPKc=0x082cdcbc */
#pragma interface

struct CRussianText {
    CRussianText() {}
    CRussianText(const char *words);
    CRussianText &operator=(const CRussianText &other) __asm__("FUN_082cdc18");

    char m_text[150];
};

extern const char s_outOfRange[] __asm__("s_09469ce0");

class CRussianNumber {
public:
    virtual void v0();
    virtual void v1();
    virtual CRussianText hundredsText();
    virtual CRussianText tensText();
    virtual CRussianText onesText();
    virtual CRussianText joinedText(const CRussianText &hundreds, const CRussianText &tens, const CRussianText &ones);
    virtual void prepare();

    int isValid() __asm__("FUN_082d016c");
    void numberText(CRussianText *out) __asm__("FUN_082d0370");
};

void CRussianNumber::numberText(CRussianText *out)
{
    prepare();
    *out = isValid() ? joinedText(hundredsText(), tensText(), onesText()) : CRussianText(s_outOfRange);
}
