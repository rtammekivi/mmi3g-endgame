/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "CHRINode.h"

void CHRIPendingNode::init(const CHRISegmentId &parent)
{
    setParent(parent);
    m_id.set(0, -1, -1, -1, 0, 4, 0);
    validate();
}

void CHRIPendingNode::visit(CHRINodeRequest *request)
{
    switch (request->m_selection) {
    case 0:
        request->visitPending(this);
        break;
    case 1:
    case 6:
        request->visitPending(this);
        break;
    }
}

void CHRIPendingNode::update()
{
    ((CHRINode *)this)->changeStatus();
}
