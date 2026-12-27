#include "framework/core/tscontainers/CHBString.hpp"

CHBString::const_iterator CHBString::const_iterator::operator--(int)
{
    const_iterator previous(*this);
    incrementSteps(&mChar, -1);
    return previous;
}
