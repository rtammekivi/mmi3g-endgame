/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGFaceOrderC1ERKS_=0x092ad08c _ZN7CHBListIP14CGTexturedFaceEixEi=0x092e4228 */
#include "CHBList.h"

class CGTexturedFace;

class CGFaceOrder;

int compareFaces(const CGFaceOrder &order, const CGTexturedFace *a, const CGTexturedFace *b) __asm__("FUN_092ad0a4");

class CGFaceOrder {
public:
    CGFaceOrder(const CGFaceOrder &other);
    int operator()(CGTexturedFace *const &b, CGTexturedFace *const &a) const { return compareFaces(*this, a, b); }

private:
    float m_x;
    float m_y;
};

template <> CGTexturedFace *&CHBList<CGTexturedFace *>::operator[](int index);

void sortFaces(CHBList<CGTexturedFace *> &faces, int first, int last, CGFaceOrder order) __asm__("FUN_092fb6e4");

void sortFaces(CHBList<CGTexturedFace *> &faces, int first, int last, CGFaceOrder order)
{
    if (first == last)
        return;
    int pivot;
    if (first < last) {
        int low = first;
        int high = last;
        pivot = (first + last) >> 1;
        do {
            while (low != pivot && order(faces[pivot], faces[low]) < 0)
                low++;
            while (high != pivot && order(faces[pivot], faces[high]) > 0)
                high--;
            if (low < high) {
                if (order(faces[high], faces[low]) != 0) {
                    CGTexturedFace *face = faces[high];
                    faces[high] = faces[low];
                    faces[low] = face;
                    if (pivot == low)
                        pivot = high;
                    else if (pivot == high)
                        pivot = low;
                }
                low++;
                high--;
            }
        } while (low < high);
        if (low == high) {
            if (low != pivot && order(faces[pivot], faces[low]) > 0)
                high = low - 1;
            else
                low++;
        }
        if (high > first)
            sortFaces(faces, first, high, order);
        if (last > low)
            sortFaces(faces, low, last, order);
    } else {
        int low = last;
        int high = first;
        pivot = (first + last) >> 1;
        do {
            while (low != pivot && order(faces[pivot], faces[low]) > 0)
                low++;
            while (high != pivot && order(faces[pivot], faces[high]) < 0)
                high--;
            if (low < high) {
                if (order(faces[high], faces[low]) != 0) {
                    CGTexturedFace *face = faces[high];
                    faces[high] = faces[low];
                    faces[low] = face;
                    if (pivot == low)
                        pivot = high;
                    else if (pivot == high)
                        pivot = low;
                }
                low++;
                high--;
            }
        } while (low < high);
        if (low == high) {
            if (low != pivot && order(faces[pivot], faces[low]) < 0)
                high = low - 1;
            else
                low++;
        }
        if (high > last)
            sortFaces(faces, high, last, order);
        if (first > low)
            sortFaces(faces, first, low, order);
    }
}
