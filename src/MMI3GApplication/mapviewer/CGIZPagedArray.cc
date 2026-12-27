/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c */
#include "CGIZPagedArray.h"

static inline int isNew(int page, int oldCount)
{
    return page >= oldCount;
}

CGIZIndex *CGIZPagedArray::at(unsigned short index) const
{
    CGIZIndex *result = 0;
    if (index < m_size && m_pages) {
        unsigned short page = index >> 5;
        if (m_pages[page])
            result = &m_pages[page]->m_values[index & 31];
    }
    return result;
}

int CGIZPagedArray::set(unsigned short index, const CGIZIndex &value)
{
    int result = 0;
    if (index < m_size && m_pages) {
        unsigned short page = index >> 5;
        if (m_pages[page]) {
            m_pages[page]->m_values[index & 31] = value;
            result = 1;
        }
    }
    return result;
}

void CGIZPagedArray::resize(unsigned int size)
{
    int oldCount = (m_size + PageSize - 1) >> 5;
    int newCount = (int)(size + PageSize - 1) >> 5;
    if (newCount > oldCount) {
        Page **pages = new Page *[newCount];
        if (pages) {
            int isComplete = 1;
            int i;
            for (i = newCount - 1; i >= 0 && isNew(i, oldCount); i--) {
                pages[i] = new Page;
                isComplete = isComplete && pages[i];
            }
            if (isComplete) {
                if (m_pages) {
                    for (i = oldCount - 1; i >= 0; i--)
                        pages[i] = m_pages[i];
                }
                m_size = size;
                delete[] m_pages;
                m_pages = pages;
            } else {
                for (i = newCount - 1; i >= 0 && isNew(i, oldCount); i--) {
                    delete pages[i];
                }
                delete[] pages;
            }
        }
    } else if (m_size < size) {
        m_size = size;
    }
}
