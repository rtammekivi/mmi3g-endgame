/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBLogDevAdmin.h"

struct CHBMOSTNodeOrder {
    int compare(const CHBMOSTNodeEntry &a, const CHBMOSTNodeEntry &b) const __asm__("FUN_080670c8");
};

int lowerBound(const CHBMOSTNodeEntry *first, int count, const CHBMOSTNodeEntry &key, const CHBMOSTNodeOrder &order)
    __asm__("FUN_080670e8");
int upperBound(const CHBInstChangesEntry *first, int count, const CHBInstChangesEntry &key,
               const CHBInstChangesOrder &order) __asm__("FUN_080674b0");
int lowerBound(const CHBMOSTDevice &key, const CHBMOSTDevices &devices, const CHBMOSTDeviceOrder &order)
    __asm__("FUN_08065b20");
int lowerBound(const CHBLogDevKey &key, const CHBLogDevs &devices, const CHBLogDevOrder &order) __asm__("FUN_08066078");

int lowerBound(const CHBMOSTNodeEntry *first, int count, const CHBMOSTNodeEntry &key, const CHBMOSTNodeOrder &order)
{
    int position = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (order.compare(first[position + half], key) > 0) {
            rest++;
            count -= rest;
            position += rest;
            rest = count;
        }
        count = rest;
    }
    return position;
}

int upperBound(const CHBInstChangesEntry *first, int count, const CHBInstChangesEntry &key,
               const CHBInstChangesOrder &order)
{
    int position = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (order.compare(first[position + half], key) >= 0) {
            rest++;
            count -= rest;
            position += rest;
            rest = count;
        }
        count = rest;
    }
    return position;
}

int lowerBound(const CHBMOSTDevice &key, const CHBMOSTDevices &devices, const CHBMOSTDeviceOrder &order)
{
    int first = 0;
    int count = devices.count();
    while (count > 0) {
        int half = count / 2;
        int middle = first + half;
        bool before = order.compare(key, devices.at(middle)) < 0;
        if (before) {
            first = middle + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return first;
}

int lowerBound(const CHBLogDevKey &key, const CHBLogDevs &devices, const CHBLogDevOrder &order)
{
    int first = 0;
    int count = devices.count();
    while (count > 0) {
        int half = count / 2;
        int middle = first + half;
        bool before = order.compare(key, devices.at(middle)) < 0;
        if (before) {
            first = middle + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return first;
}
