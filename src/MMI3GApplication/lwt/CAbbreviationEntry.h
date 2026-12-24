#ifndef CABBREVIATIONENTRY_H
#define CABBREVIATIONENTRY_H

#pragma interface

class CAbbreviationEntry {
public:
    enum { MaximumAmount = 4 };

    void initialize() __asm__("FUN_09385658");
    void clear() __asm__("FUN_09384084");
    void addRule(int rule, int value) __asm__("FUN_093856f4");
    int getRule(int rule) const __asm__("FUN_09385760");
    int getText(unsigned index) __asm__("FUN_093857ae");
    void removeText(unsigned index) __asm__("FUN_09385854");

private:
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_rules[MaximumAmount];
    int m_values[MaximumAmount];
    int m_texts[MaximumAmount];
    unsigned m_sizes[MaximumAmount];
    unsigned m_textAmount;
    unsigned m_ruleAmount;
    int m_isSorted;
};

#endif
