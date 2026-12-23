/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STextEncoding;

struct STextEncodingFunctions {
    void *m_slots0[8];
    int (*getCategory)(const struct STextEncoding *encoding, int first, int second, int third, int fourth);
    void *m_slots9[6];
    int (*convert)(const struct STextEncoding *encoding, int first, int second, int third, int fourth);
};

struct STextEncoding {
    const struct STextEncodingFunctions *m_functions;
};

struct STextEncodingSelector {
    int m_kind;
    int m_4;
    struct STextEncoding m_byteEncoding;
    struct STextEncoding m_latinEncoding;
    int m_language;
    struct STextEncoding m_utf8Encoding;
    struct STextEncoding *m_encoding;
    const int *m_categories;
};

extern const int byteCategories[] __asm__("d_0986f718");
extern const int latinCategories[] __asm__("d_0986f6f4");
extern const int utf8Categories[] __asm__("d_0986f6d0");

void selectTextEncoding(struct STextEncodingSelector *selector, int kind) __asm__("FUN_08e7e0fc");
int getTextCategory(const struct STextEncodingSelector *selector, int first, int second, int third, int fourth) __asm__("FUN_08e7e1dc");
int convertText(const struct STextEncodingSelector *selector, int first, int second, int third, int fourth) __asm__("FUN_08e7e23e");

void selectTextEncoding(struct STextEncodingSelector *selector, int kind)
{
    selector->m_kind = kind;
    switch (kind) {
    case 1:
        selector->m_encoding = &selector->m_byteEncoding;
        selector->m_categories = byteCategories;
        break;
    case 2:
        selector->m_encoding = &selector->m_latinEncoding;
        selector->m_categories = latinCategories;
        break;
    case 4:
        selector->m_encoding = &selector->m_utf8Encoding;
        selector->m_categories = utf8Categories;
        break;
    default:
        selector->m_encoding = &selector->m_latinEncoding;
        selector->m_categories = latinCategories;
        break;
    }
}

int getTextCategory(const struct STextEncodingSelector *selector, int first, int second, int third, int fourth)
{
    return selector->m_categories[selector->m_encoding->m_functions->getCategory(selector->m_encoding, first, second,
                                                                                 third, fourth)];
}

int convertText(const struct STextEncodingSelector *selector, int first, int second, int third, int fourth)
{
    return selector->m_encoding->m_functions->convert(selector->m_encoding, first, second, third, fourth);
}
