/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
extern "C" void *memset(void *target, int value, unsigned size);

class CWordChoice {
public:
    void getChoices(int *choices) const __asm__("FUN_09384618");

private:
    enum { MaximumAmount = 4 };

    char m_0[296];
    unsigned m_amount;
    int m_words[MaximumAmount];
    int m_choices[MaximumAmount];
};

void CWordChoice::getChoices(int *choices) const
{
    if (choices) {
        memset(choices, 0, MaximumAmount * sizeof *choices);
        for (unsigned i = 0; i < m_amount; i++)
            if (m_words[i] != -1)
                choices[m_words[i]] = m_choices[i];
    }
}
