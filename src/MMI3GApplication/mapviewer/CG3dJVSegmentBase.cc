/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3dJVSegmentBase.h"

void CG3dJVSegmentBase::drawLanes(CG3dPolyline *line, const CGLineStipple *center, const CGLineStipple *lanes,
                                  unsigned short amount, CGLineStipple *border, int hasCenter)
{
    if (hasCenter)
        line->draw(0.0f, center);
    if ((lanes != 0 && amount != 0) != 0) {
        const float parts = amount + 1;
        const float width = center->length();
        const float step = width / parts;
        float offset = step - width * 0.5f;
        for (unsigned short i = 0; i < amount; i++) {
            line->draw(offset, &lanes[i]);
            offset += step;
        }
    }
    if (border) {
        float offset = center->length() * 0.5f;
        border->restart();
        line->draw(offset, border);
        offset = -offset;
        border->restart();
        line->draw(offset, border);
    }
}
