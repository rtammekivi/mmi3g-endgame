/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc */
void *memset(void *target, int value, unsigned size);

typedef struct {
    unsigned short m_first;
    unsigned short m_last;
} SGMapTextRange;

enum { MaximumSeparators = 5 };

unsigned char splitText(const int *text, SGMapTextRange *ranges, unsigned maximalCount) __asm__("FUN_0935c318");

unsigned char splitText(const int *text, SGMapTextRange *ranges, unsigned maximalCount)
{
    unsigned char count = 0;
    if (text && ranges) {
        unsigned i;
        ranges[0].m_first = 0;
        i = 0;
        if (maximalCount == 1) {
            while (text[i])
                i++;
            ranges[0].m_last = i - 1;
            count = 1;
        } else if (maximalCount == 2) {
            unsigned short separators[MaximumSeparators];
            unsigned short amount;
            memset(separators, 0, sizeof separators);
            amount = 0;
            while (text[i]) {
                if ((text[i] == ' ' || text[i] == '(' || text[i] == ',' || text[i] == '-') && amount < MaximumSeparators) {
                    separators[amount] = i;
                    amount++;
                }
                i++;
            }
            if (amount == 0) {
                ranges[0].m_first = 0;
                ranges[0].m_last = i - 1;
                count = 1;
            } else {
                unsigned short split = separators[0];
                unsigned short j = 1;
                unsigned short middle = (int)i / 2;
                unsigned short distance = middle > split ? middle - split : split - middle;
                for (; j < amount; j++) {
                    unsigned short other = middle > separators[j] ? middle - separators[j] : separators[j] - middle;
                    if (other < distance)
                        split = separators[j];
                }
                ranges[0].m_first = 0;
                if (text[split] == '(') {
                    ranges[0].m_last = split - 1;
                    while (text[ranges[0].m_last] == ' ' && ranges[0].m_last)
                        ranges[0].m_last--;
                    ranges[1].m_first = split;
                } else {
                    ranges[0].m_last = split - 1;
                    ranges[1].m_first = split + 1;
                }
                ranges[1].m_last = i - 1;
                if (ranges[1].m_last - ranges[1].m_first > 0) {
                    count = 2;
                } else {
                    ranges[0].m_last = i - 1;
                    count = 1;
                }
            }
        } else {
            while ((text[i] != 0) & (count < maximalCount)) {
                if (text[i] == ' ' || text[i] == ',' || text[i] == '-') {
                    ranges[count].m_last = i - 1;
                    count++;
                    if (count < maximalCount) {
                        ranges[count].m_first = i + 1;
                    } else {
                        while (text[i]) {
                            ranges[count - 1].m_last = i;
                            i++;
                        }
                        break;
                    }
                }
                if (text[i] == '(' && ranges[count].m_first != i) {
                    ranges[count].m_last = i - 1;
                    count++;
                    if (count < maximalCount) {
                        ranges[count].m_first = i;
                    } else {
                        while (text[i]) {
                            ranges[count - 1].m_last = i;
                            i++;
                        }
                        break;
                    }
                }
                i++;
            }
            if (count < maximalCount) {
                ranges[count].m_last = i - 1;
                int isLastEmpty = (ranges[1].m_last - ranges[1].m_first <= 0) & (count != 0);
                if (isLastEmpty)
                    ranges[count - 1].m_last = i - 1;
                else
                    count++;
            }
        }
    }
    return count;
}
