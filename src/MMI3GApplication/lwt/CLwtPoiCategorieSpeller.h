#ifndef CLWTPOICATEGORIESPELLER_H
#define CLWTPOICATEGORIESPELLER_H

#pragma interface

#include "CLwtSpellChars.h"

struct CLwtPoiCategorie {
    enum { TextSize = 120 };

    const char *getName() const __asm__("FUN_08f1aa40");

    char m_name[TextSize];
    int m_number;
    int m_reserved[5];
};

class CLwtPoiCategorieSpeller : public CLwtJobBase {
public:
    CLwtPoiCategorie **getList(CISLitColumns *columns, unsigned short *amount, int isComplete) __asm__("FUN_08f1b83c");
    CLwtPoiCategorie *getCategories() const __asm__("FUN_08f1aa84");
};

#endif
