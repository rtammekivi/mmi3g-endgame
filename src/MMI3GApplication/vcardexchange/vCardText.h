#ifndef VCARDTEXT_H
#define VCARDTEXT_H

#include "../addressbook/CAddressbookEntry.h"

#pragma interface

CHBString phoneTypeText(unsigned type, bool preferred) __asm__("FUN_088a6fe0");
CHBString escapeText(const CHBString &text) __asm__("FUN_088a7250");
int decodeNaviLocation(const CHBString &text, CNaviContainer &container) __asm__("FUN_088a7320");
void encodeNaviLocation(const CNaviContainer &container, CHBString &text) __asm__("FUN_088a7444");
void writeVCard(const CAddressbookEntry &entry, CHBString &text) __asm__("FUN_088a75f0");

#endif
