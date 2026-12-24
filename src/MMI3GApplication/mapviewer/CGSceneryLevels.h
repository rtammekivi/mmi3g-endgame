#ifndef CGSCENERYLEVELS_H
#define CGSCENERYLEVELS_H

#pragma interface

#include "CHBList.h"

extern template class CHBList<int>;

struct CGSceneryLevels : CHBList<int> {
    CGSceneryLevels();
    ~CGSceneryLevels();
    void append(int level) { insert(m_count, 1, &level); }
};

#endif
