/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CAbbreviationEntry.h"

void CAbbreviationEntry::initialize()
{
    m_textAmount = 0;
    m_ruleAmount = 0;
    m_isSorted = 0;
    m_0 = 0;
    m_4 = 0;
    m_8 = 0;
    m_12 = 0;
    int i;
    for (i = 0; i < MaximumAmount; i++) {
        m_rules[i] = 0;
        m_values[i] = 0;
    }
    for (i = 0; i < MaximumAmount; i++) {
        m_texts[i] = 0;
        m_sizes[i] = 0;
    }
}

void CAbbreviationEntry::clear()
{
    m_isSorted = 0;
    m_12 = 0;
    m_8 = 0;
    m_4 = 0;
    unsigned i;
    for (i = 0; i < m_ruleAmount; i++) {
        m_rules[i] = 0;
        m_values[i] = 0;
    }
    for (i = 0; i < m_textAmount; i++) {
        m_texts[i] = 0;
        m_sizes[i] = 0;
    }
    m_textAmount = 0;
    m_ruleAmount = 0;
}

void CAbbreviationEntry::addRule(int rule, int value)
{
    if (rule && m_ruleAmount < MaximumAmount) {
        m_rules[m_ruleAmount] = rule;
        m_values[m_ruleAmount] = value;
        m_ruleAmount++;
    }
}

int CAbbreviationEntry::getRule(int rule) const
{
    int value = 0;
    for (unsigned i = 0; i < m_ruleAmount; i++)
        if (m_rules[i] == rule)
            value = m_values[i];
    return value;
}

int CAbbreviationEntry::getText(unsigned index)
{
    if (index >= m_textAmount)
        return 0;
    if (!m_isSorted) {
        for (unsigned i = 1; i < m_textAmount; i++) {
            int text = m_texts[i];
            unsigned size = m_sizes[i];
            int target = i - 1;
            while (target >= 0 && m_sizes[target] < size) {
                m_texts[target + 1] = m_texts[target];
                m_sizes[target + 1] = m_sizes[target];
                target--;
            }
            m_texts[target + 1] = text;
            m_sizes[target + 1] = size;
        }
        m_isSorted = 1;
    }
    return m_texts[index];
}

void CAbbreviationEntry::removeText(unsigned index)
{
    if (index >= m_textAmount)
        return;
    for (unsigned i = index; i < m_textAmount - 1; i++) {
        m_texts[i] = m_texts[i + 1];
        m_sizes[i] = m_sizes[i + 1];
    }
    m_texts[m_textAmount] = 0;
    m_sizes[m_textAmount] = 0;
    m_textAmount--;
}
