#ifndef KDVNAVOPTIONS_H
#define KDVNAVOPTIONS_H

#include "kdvData.h"

enum { NAV_OPTION_COUNT = 60 };

SKdvNavOption *navOptionOf(int number) __asm__("FUN_08ed60c8");
void initNavOption(SKdvNavOption *option) __asm__("FUN_08ed34a8");
int writeNavOption(int number, const SKdvNavOption *option) __asm__("FUN_08ed35b8");
int readNavOption(int number, SKdvNavOption *option) __asm__("FUN_08ed3664");

#endif
