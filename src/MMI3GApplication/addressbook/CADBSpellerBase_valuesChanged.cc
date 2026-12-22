/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CADBSpellerBase.h"

void CADBSpellerBase::valuesChanged(CHBDmsSqlView *view)
{
    if (view) {
        if (view == m_view && view->state() == 2) {
            switch (m_requestKind) {
            case FirstCharacterRequest:
                firstCharactersChanged();
                break;
            case LikeRequest:
                likeChanged();
                break;
            case CountRequest:
                countChanged();
                break;
            }
        } else if (m_requestKind) {
            m_requestKind = NoRequest;
            notifyAboutSpellerResult(2);
        }
    } else if (m_requestKind) {
        m_requestKind = NoRequest;
        notifyAboutSpellerResult(3);
    }
}
