/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListIcEC1Ei=0x08386b84 _ZN7CHBListIcED1Ev=0x0835cd58 __sdivsi3_i4=0x08048e3c */
#include "CRBDiagCollector.h"

enum { StackSize = 20, NoValue = 0xffff };
enum { ModeAdd, ModeSet, ModeNone = 4 };

template <> CHBList<char>::~CHBList();

int operator==(const CHBList<char> &a, const CHBList<char> &b) __asm__("FUN_088cb49c");

static inline unsigned sizeOf(const CHBString &text)
{
    return (*(const unsigned *const *)&text)[1];
}

CDiagParameters *CRBDiagCollector::merge(char *const hasDenial)
{
    int stack[StackSize];
    short top = 0;
    short input = 0;
    char mode = ModeNone;
    int isStopping = 1;
    int savedDenial = m_hasDenial;
    unsigned short i;
    CDiagParameters *result = createParameters(0, 0);
    int isEmpty = m_received == CHBList<char>(0) || !m_values;
    if (isEmpty)
        return result;
    for (i = 0; i < StackSize; i++)
        stack[i] = 0;
    for (i = 0; i < sizeOf(m_text); i++) {
        *hasDenial = 0;
        switch ((unsigned)m_text.charAt(i)) {
        case 'x':
            if (m_received.count() > input) {
                stack[top] = m_values[input]->int32(0);
                top++;
                input++;
            }
            break;
        case '+':
            if (top > 1) {
                stack[top - 2] += stack[top - 1];
                top--;
            }
            break;
        case '*':
            if (top > 1) {
                stack[top - 2] *= stack[top - 1];
                top--;
            }
            break;
        case '-':
            if (top > 1) {
                stack[top - 2] -= stack[top - 1];
                top--;
            }
            break;
        case '/':
            if (top > 1) {
                if (stack[top - 2])
                    stack[top - 2] = stack[top - 2] / stack[top - 1];
                top--;
            }
            break;
        case '&':
            if (m_text.charAt(i + 1) == '&') {
                if (top > 1) {
                    stack[top - 2] = stack[top - 2] > 0 && stack[top - 1] > 0 ? 1 : 0;
                    *hasDenial = stack[top - 2] ? 0 : m_hasDenial;
                }
                i++;
            } else if (top > 1)
                stack[top - 2] &= stack[top - 1];
            top--;
            break;
        case '|':
            if (m_text.charAt(i + 1) == '|') {
                if (top > 1) {
                    stack[top - 2] = stack[top - 2] > 0 || stack[top - 1] > 0 ? 1 : 0;
                    *hasDenial = stack[top - 2] ? 0 : m_hasDenial;
                }
                i++;
            } else if (top > 1)
                stack[top - 2] |= stack[top - 1];
            if (top > 0)
                top--;
            break;
        case '%':
            if (top > 1) {
                stack[top - 2] = stack[top - 2] % stack[top - 1];
                top--;
            }
            break;
        case '=':
            if (top > 1) {
                int value = stack[top - 2];
                stack[top - 2] = value == stack[top - 1];
                *hasDenial = count(stack[top - 2], value, &mode);
                top--;
            }
            break;
        case '>':
            switch (m_text.charAt(i + 1)) {
            case '=':
                if (top > 1) {
                    int value = stack[top - 2];
                    stack[top - 2] = value >= stack[top - 1];
                    *hasDenial = count(stack[top - 2], value, &mode);
                }
                i++;
                break;
            case '>':
                if (top > 1)
                    stack[top - 2] = stack[top - 2] >> stack[top - 1];
                i++;
                break;
            default:
                if (top > 1) {
                    int value = stack[top - 2];
                    stack[top - 2] = value > stack[top - 1];
                    *hasDenial = count(stack[top - 2], value, &mode);
                }
                break;
            }
            if (top > 0)
                top--;
            break;
        case '<':
            switch (m_text.charAt(i + 1)) {
            case '=':
                if (top > 1) {
                    int value = stack[top - 2];
                    stack[top - 2] = value <= stack[top - 1];
                    *hasDenial = count(stack[top - 2], value, &mode);
                }
                i++;
                break;
            case '<':
                if (top > 1)
                    stack[top - 2] = stack[top - 2] << stack[top - 1];
                i++;
                break;
            default:
                if (top > 1) {
                    int value = stack[top - 2];
                    stack[top - 2] = value < stack[top - 1];
                    *hasDenial = count(stack[top - 2], value, &mode);
                }
                break;
            }
            if (top > 0)
                top--;
            break;
        case '?':
            if (top > 2) {
                int value = stack[top - 3];
                stack[top - 3] = !value ? stack[top - 1] : stack[top - 2];
                *hasDenial = count(stack[top - 3], value, &mode);
                top -= 2;
            }
            break;
        case '^':
            if (top > 1) {
                stack[top - 2] ^= stack[top - 1];
                top--;
            }
            break;
        case '!':
            if (top > 0)
                stack[top - 1] = !stack[top - 1];
            break;
        case '~':
            if (top > 0)
                stack[top - 1] = ~stack[top - 1];
            break;
        case 'i':
            switch (m_text.charAt(i + 1)) {
            case '/':
                if (top > 1) {
                    if (stack[top - 2])
                        stack[top - 2] = stack[top - 1] / stack[top - 2];
                    top--;
                }
                i++;
                break;
            case '-':
                if (top > 1) {
                    stack[top - 2] = stack[top - 1] - stack[top - 2];
                    top--;
                }
                i++;
                break;
            default:
                if (top > 2) {
                    int value = stack[top - 3];
                    stack[top - 3] = stack[top - 2] <= value && stack[top - 1] >= value ? 1 : 0;
                    *hasDenial = count(stack[top - 3], value, &mode);
                    top -= 2;
                }
                break;
            }
            break;
        case 'o':
            if (top > 2) {
                int value = stack[top - 3];
                stack[top - 3] = stack[top - 2] > value || stack[top - 1] < value ? 1 : 0;
                *hasDenial = count(stack[top - 3], value, &mode);
                top -= 2;
            }
            break;
        case 'r': {
            int mask = 0;
            switch (m_text.charAt(i + 1)) {
            case '>':
                if (top > 2) {
                    for (unsigned short bit = 0; bit < stack[top - 1]; bit++)
                        mask = mask * 2 + 1;
                    stack[top - 3] = ((stack[top - 3] << (stack[top - 1] - stack[top - 2])) & mask) | (stack[top - 3] >> stack[top - 2]);
                    top--;
                }
                i++;
                break;
            case '<':
                if (top > 2) {
                    for (unsigned short bit = 0; bit < stack[top - 1]; bit++)
                        mask = mask * 2 + 1;
                    stack[top - 3] = ((stack[top - 3] << stack[top - 2]) & mask) | (stack[top - 3] >> (stack[top - 1] - stack[top - 2]));
                    top--;
                }
                i++;
                break;
            }
            break;
        }
        case 'D':
            isStopping = 1;
            m_hasDenial = 1;
            break;
        case 'd':
            isStopping = 0;
            m_hasDenial = 0;
            break;
        case 'a':
            if (top > 0)
                stack[top - 1] = absValue(stack[top - 1]);
            i += 2;
            break;
        case 'A': {
            int sum = 0;
            unsigned short number = 0;
            top++;
            if (i == sizeOf(m_text) - 1 || (i == sizeOf(m_text) - 2 && m_text.charAt(sizeOf(m_text) - 1) == '\'')) {
                top--;
                while (top > 0) {
                    sum += stack[top - 1];
                    top--;
                    number++;
                }
                top++;
            }
            while (m_received.count() > input) {
                sum += m_values[input]->int32(0);
                input++;
                number++;
            }
            if (top > 0)
                stack[top - 1] = sum / number;
            break;
        }
        case 'm':
            if (m_text.charAt(i + 1) == '+') {
                mode = ModeAdd;
                i++;
            } else
                mode = ModeSet;
            break;
        case 'M':
            switch (m_text.charAt(i + 1)) {
            case '+':
                if (top > 0)
                    m_value += stack[top - 1];
                i++;
                break;
            case 'R':
                stack[top] = m_value;
                top++;
                i++;
                break;
            default:
                if (top > 0)
                    m_value = stack[top - 1];
                break;
            }
            break;
        }
        if (top == 0)
            break;
        if (*hasDenial) {
            if (isStopping)
                break;
        }
    }
    if (top > 0)
        result->append(stack[top - 1]);
    else
        result->append(NoValue);
    m_hasDenial = savedDenial;
    return result;
}
