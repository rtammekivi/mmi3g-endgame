#ifndef TMCLOGIC_H
#define TMCLOGIC_H

static inline int isBoth(int first, int second)
{
    return first & second;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

#endif
