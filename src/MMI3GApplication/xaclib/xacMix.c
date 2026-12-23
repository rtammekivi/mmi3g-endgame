/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacMix.h"

int xacInitMix(SXacMix *mix)
{
    short i;

    if (!mix) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 76);
        return -1;
    }
    mix->m_current = -1;
    mix->m_count = 0;
    mix->m_isFirst = 1;
    mix->m_center = XAC_NO_NAME;
    for (i = 0; i < XAC_MIX_ENTRIES; i++) {
        mix->m_entries[i].m_number = -1;
        mix->m_entries[i].m_area = XAC_NO_NAME;
        mix->m_entries[i].m_name = XAC_NO_NAME;
        mix->m_entries[i].m_text[0] = 0;
    }
    return 0;
}

int xacAddMixName(SXacMix *mix, unsigned name)
{
    if (!mix) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 138);
        return -1;
    }
    if (!xacIsNameId(name))
        return -1;
    if (mix->m_count >= XAC_MIX_ENTRIES)
        return -1;
    mix->m_entries[mix->m_count].m_area = name;
    mix->m_entries[mix->m_count].m_number = xacGetNumber(name);
    mix->m_count++;
    return 0;
}

int xacSetMixPath(SXacMix *mix, SXacMixPath *path)
{
    short i;
    unsigned name;

    XAC_ASSERT(mix, 177);
    XAC_ASSERT(path, 178);
    if (!mix)
        return -1;
    if (!path)
        return -1;
    if (xacInitMix(mix))
        return -1;
    if (path->m_count <= 0)
        return -1;
    if (!xacIsNameId(path->m_area))
        return -1;
    if ((mix->m_center = path->m_area) & 0xf0000000)
        return -1;
    for (i = 0; i < XAC_MIX_ENTRIES; i++) {
        if (path->m_numbers[i] == -1)
            break;
        if (xacFindNamePath(path, path->m_numbers[i], &name))
            return -1;
        if (xacIsNameId(name)) {
            if (xacAddMixName(mix, name))
                return -1;
        }
    }
    return 0;
}

int xacSetMixNumbers(SXacMix *mix, const short *numbers, int count)
{
    short i;

    XAC_ASSERT(mix, 230);
    XAC_ASSERT(numbers, 231);
    if (!mix)
        return -1;
    if (!numbers)
        return -1;
    if (xacInitMix(mix))
        return -1;
    for (i = 0; i < count; i++)
        if (xacAddMixNumber(mix, numbers[i]))
            return -1;
    return 0;
}

int xacSetMixNames(SXacMix *mix, const unsigned *names, int count)
{
    short i;

    XAC_ASSERT(mix, 263);
    XAC_ASSERT(names, 264);
    XAC_ASSERT(count <= XAC_MIX_ENTRIES, 265);
    if (!mix)
        return -1;
    if (!names)
        return -1;
    if (count > XAC_MIX_ENTRIES)
        count = XAC_MIX_ENTRIES;
    if (xacInitMix(mix))
        return -1;
    for (i = 0; i < count; i++) {
        if (xacIsNameId(names[i])) {
            if (xacAddMixName(mix, names[i]))
                return -1;
        } else {
            if (xacAddMixNumber(mix, xacGetNumber(names[i])))
                return -1;
        }
    }
    return 0;
}

int xacGetMixNames(SXacMix *mix, unsigned *names, short *count)
{
    int i;

    XAC_ASSERT(mix, 306);
    XAC_ASSERT(names, 307);
    XAC_ASSERT(count, 308);
    if (!mix)
        return -1;
    if (!names)
        return -1;
    if (!count)
        return -1;
    *count = mix->m_count;
    for (i = 0; i < mix->m_count; i = (short)(i + 1)) {
        if (xacIsNameId(mix->m_entries[i].m_area))
            names[i] = mix->m_entries[i].m_area;
        else
            names[i] = xacNameId(0x80000000, mix->m_entries[i].m_number, XAC_NO_NAME);
    }
    if (i < XAC_MIX_ENTRIES)
        names[i] = XAC_NO_NAME;
    return 0;
}

char *xacGetMixText(SXacMix *mix)
{
    if (!mix)
        return 0;
    if (mix->m_current < 0)
        return 0;
    if (mix->m_current >= mix->m_count)
        return 0;
    if (mix->m_current >= XAC_MIX_ENTRIES)
        return 0;
    return mix->m_entries[mix->m_current].m_text;
}
