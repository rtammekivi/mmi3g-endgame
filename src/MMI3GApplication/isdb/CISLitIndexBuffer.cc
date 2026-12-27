/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -fno-builtin-strlen -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 strlen=0x0804cc08 strncpy=0x0804b1ac qsort=0x08049718 strcmp=0x0804bcd4 strncmp=0x0804b0cc strchr=0x0804ce00 sscanf=0x0804b4d8 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitDecodeTree.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" int sscanf(const char *text, const char *format, ...);
extern "C" unsigned strlen(const char *text);
extern "C" int strcmp(const char *first, const char *second);
extern "C" int strncmp(const char *first, const char *second, unsigned size);
extern "C" char *strncpy(char *target, const char *source, unsigned size);
extern "C" char *strchr(const char *text, int character);
extern "C" char *strcpy(char *target, const char *source);
extern "C" void qsort(void *data, unsigned amount, unsigned size, int (*compare)(const void *, const void *));
extern CISLitDecodeTree *s_sortTree __asm__("d_09a5a734");
extern const char s_valueFormat[] __asm__("s_09827b4c");
extern const char s_keyFormat[] __asm__("s_09827b50");
extern const char s_keyPattern[] __asm__("s_09827b58");

static inline int isMissing(const void *data) { return data == 0; }
static inline int isPresent(const void *data) { return data != 0; }

int CISLitIndexBuffer::initialise(int size)
{
    int none = 0;
    m_keySize = none;
    m_valueSize = none;
    m_type = none;
    if (m_keys && m_keyAmount >= size)
        return 1;
    delete[] m_keys;
    m_keyAmount = none;
    if ((m_keys = new CISLitIndexEntry[size])) {
        m_keyAmount = size;
        return 1;
    }
    return 0;
}

const char *CISLitIndexBuffer::addText(const char *text)
{
    if (!text || !m_keys)
        return 0;
    int length = strlen(text);
    int needed = m_valueSize + length + 1;
    if (needed > m_valueAmount) {
        int size = m_keyAmount * 20;
        if (size < m_valueAmount * 3 / 2 + 20)
            size = m_valueAmount * 2 + 20;
        if (size <= needed)
            size = needed + length;
        char *values = new char[size];
        if (!values)
            return 0;
        if (m_values) {
            for (int i = 0; i < m_keySize; i++)
                m_keys[i].m_text += values - m_values;
            memcpy(values, m_values, m_valueSize);
            delete[] m_values;
        }
        m_values = values;
        m_valueAmount = size;
        if (needed > size)
            return values;
    }
    if (!m_values)
        return 0;
    char *target = m_values + m_valueSize;
    strcpy(target, text);
    m_valueSize += length + 1;
    return target;
}

void CISLitIndexBuffer::add(const CISLitLocation &start, const CISLitLocation &end, const char *text, int value, const CISLitIndexKey *key)
{
    if (m_keySize >= m_keyAmount)
        return;
    const char *copy = addText(text);
    if (!copy || !m_keys)
        return;
    m_keys[m_keySize].m_start = start;
    m_keys[m_keySize].m_end = end;
    m_keys[m_keySize].m_text = copy;
    m_keys[m_keySize].m_value = value;
    m_keys[m_keySize].m_key.m_first = key->m_first;
    m_keys[m_keySize].m_key.m_second = key->m_second;
    m_keySize++;
}

void CISLitIndexBuffer::sort(CISLitDecodeTree *tree)
{
    if (!m_keys || !m_keySize)
        return;
    s_sortTree = tree;
    qsort(m_keys, m_keySize, sizeof(CISLitIndexEntry), compareLitIndexEntries);
    s_sortTree = 0;
    m_type = 0;
    int i = 0;
    int amount = 0;
    for (; i < m_keySize; i++) {
        if (amount && !compareLitText(m_keys[i].m_text, m_keys[amount - 1].m_text) && m_keys[i].m_key.m_first == m_keys[amount - 1].m_key.m_first && m_keys[i].m_key.m_second == m_keys[amount - 1].m_key.m_second)
            continue;
        if (amount != i)
            memcpy(&m_keys[amount], &m_keys[i], sizeof(CISLitIndexEntry));
        if (m_keys[i].m_key.m_first || m_keys[i].m_key.m_second)
            m_type = 1;
        amount++;
    }
    m_keySize = amount;
}

int compareLitIndexEntries(const void *first, const void *second)
{
    const CISLitIndexEntry *left = (const CISLitIndexEntry *)first;
    const CISLitIndexEntry *right = (const CISLitIndexEntry *)second;
    int result = (const char *)first - (const char *)second;
    if (!(isMissing(left) | isMissing(right))) {
        if (s_sortTree)
            result = s_sortTree->compare((const unsigned char *)left->m_text, (const unsigned char *)right->m_text, -1);
        else
            result = compareLitText(left->m_text, right->m_text);
        if (!result) {
            result = left->m_value - right->m_value;
            if (!result) {
                result = left->m_key.m_first - right->m_key.m_first;
                if (!result)
                    result = left->m_key.m_second - right->m_key.m_second;
            }
        }
    }
    return result;
}

int CISLitIndexBuffer::isAmbiguous(int index) const
{
    int isFound = 0;
    if (index >= 0 && index < m_keySize && m_keys && (m_keys[index].m_key.m_first || m_keys[index].m_key.m_second)) {
        if ((index > 0 && !compareLitText(m_keys[index].m_text, m_keys[index - 1].m_text)) || (index + 1 < m_keySize && !compareLitText(m_keys[index].m_text, m_keys[index + 1].m_text)))
            isFound = true;
    }
    return isFound;
}

const char *CISLitIndexBuffer::getText(int index, int size, char *text) const
{
    const char *source = m_keys[index].m_text;
    int length = strlen(source);
    if (isPresent(source) & isPresent(text)) {
        if (size > length && isAmbiguous(index) && m_keys) {
            char number[40];
            strncpy(text, source, length);
            if (m_keys[index].m_value) {
                sprintf(number, s_valueFormat, m_keys[index].m_value);
                length += copyLitText(text + length, number, size - length);
            }
            sprintf(number, s_keyFormat, m_keys[index].m_key.m_first, m_keys[index].m_key.m_second);
            length += copyLitText(text + length, number, size - length);
            text[length] = 0;
            return text;
        }
    }
    return source;
}

int CISLitIndexBuffer::find(const char *text, int *first, int *second) const
{
    char buffer[200];
    if (!text)
        return 0;
    if (m_type && m_keys) {
        for (int i = 0; i < m_keySize; i++) {
            unsigned len = strlen(m_keys[i].m_text);
            if (strncmp(m_keys[i].m_text, text, len) == 0) {
                if (strcmp(text, getText(i, sizeof(buffer), buffer)) == 0) {
                    if (m_keys[i].m_key.m_first || m_keys[i].m_key.m_second) {
                        *first = m_keys[i].m_key.m_first;
                        *second = m_keys[i].m_key.m_second;
                        return 1;
                    }
                }
            }
        }
    }
    const char *tab = strchr(text, 9);
    if (tab && sscanf(tab, s_keyPattern, first, second) == 2)
        return 1;
    return 0;
}

