/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "CGInterleavedSoarTerrain.h"

void CGInterleavedSoarTerrain::refine(CGMeshIndexCache &heights, const CGSoarTriangle &triangle, const unsigned short depth,
                                      unsigned char level)
{
    if (level) {
        CGSoarTriangle left;
        CGSoarTriangle right;
        triangle.splitInto(left, right);
        const unsigned char below = level - 1;
        const unsigned short next = depth + 1;
        refine(heights, left, next, below);
        setHeight(heights, triangle.apex());
        refine(heights, right, next, below);
    } else {
        setHeight(heights, triangle.apex());
    }
}

void CGInterleavedSoarTerrain::select(CGSoarTriangle &bottom, CGSoarTriangle &right, CGSoarTriangle &top,
                                      CGSoarTriangle &left, const CGMeshIndex &index)
{
    for (int i = 0; i < index.m_level; i++) {
        int shift = index.m_level - i - 1;
        switch (((index.m_x >> shift) & 1) | (((index.m_y >> shift) & 1) * 2)) {
        case 0: {
            CGSoarTriangle first;
            CGSoarTriangle second;
            bottom.split(first, second);
            CGSoarTriangle third;
            CGSoarTriangle fourth;
            left.split(third, fourth);
            first.split(bottom, right);
            fourth.split(top, left);
            break;
        }
        case 1: {
            CGSoarTriangle first;
            CGSoarTriangle second;
            bottom.split(first, second);
            CGSoarTriangle third;
            CGSoarTriangle fourth;
            right.split(third, fourth);
            second.split(left, bottom);
            third.split(right, top);
            break;
        }
        case 2: {
            CGSoarTriangle first;
            CGSoarTriangle second;
            top.split(first, second);
            CGSoarTriangle third;
            CGSoarTriangle fourth;
            left.split(third, fourth);
            second.split(right, top);
            third.split(left, bottom);
            break;
        }
        case 3: {
            CGSoarTriangle first;
            CGSoarTriangle second;
            top.split(first, second);
            CGSoarTriangle third;
            CGSoarTriangle fourth;
            right.split(third, fourth);
            first.split(top, left);
            fourth.split(bottom, right);
            break;
        }
        }
    }
}
