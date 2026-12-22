/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGHeapObjectC2EiP12CGHeapHandle=0x080b6a3c _ZN12CGHeapHandleC1Ev=0x080b8be0 _ZN15CGdbTileContentC1Ev=0x0924fc4c _ZN8CGdbTileC1EPK15SGdbClusterTileP12CGdbDatabaseP12CGHeapHandleiiiiii=0x08cabdb8 _ZN8CGdbTile7object7EP13CGHeapRequest=0x08cac054 _ZTV8CGdbTile=0x0981d2f0 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbDatabase.h"
#include "CGdbTile.h"
#include "gdbCheck.h"

extern const CGTraceInfo createInfo __asm__("d_0981d828");
extern const char sizeCondition[] __asm__("s_0981d374");
extern const char overflowText[] __asm__("s_0981d394");

CGdbTile::CGdbTile(const SGdbClusterTile *source, CGdbDatabase *database, CGHeapHandle *handle, int left, int bottom, int right, int top, int isShared, int isReplaced)
    : CGHeapObject(isShared ? 10 : 9, handle), m_database(database)
{
    CGTraceScope scope(&createInfo);
    m_content.m_column = source->m_column;
    m_content.m_row = source->m_row;
    m_content.m_isLocal = source->m_isLocal;
    m_id = source->m_id;
    m_position = source->m_position;
    m_size = source->m_size;
    if (source->m_size > 0xffff)
        CGCHECK(2, &createInfo, 56, sizeCondition, (overflowText));
    int kind = reinterpret_cast<const char *>(this)[15] == 10 ? 29 : static_cast<unsigned char>(m_database->tileKind());
    m_content.m_left = left;
    m_content.m_bottom = bottom;
    m_content.m_right = right;
    m_content.m_top = top;
    m_content.m_x = left;
    m_content.m_y = bottom;
    m_content.attach(this + 1, kind, database->version());
    m_isReplaced = isReplaced;
    m_userLocks = 0;
    m_content.m_isPacked = m_database->isPacked();
}

void CGdbTile::object7(CGHeapRequest *request)
{
    CGTraceMark mark;
    m_content.open();
    if (reinterpret_cast<const char *>(this)[15] != 10)
        return;
    const SGdbTileRequest *tileRequest = reinterpret_cast<const SGdbTileRequest *>(request);
    const char *data = m_content.data();
    if (data == reinterpret_cast<const char *>(this + 1) && tileRequest->m_data == data)
        shrink(tileRequest->m_size + sizeof(CGdbTile), m_database->owner());
    if (tileRequest->m_column) {
        m_content.m_x = tileRequest->m_x;
        m_content.m_y = tileRequest->m_y;
        m_content.m_column = tileRequest->m_column;
        m_content.m_row = tileRequest->m_row;
        m_content.m_isLocal = 1;
    }
}
