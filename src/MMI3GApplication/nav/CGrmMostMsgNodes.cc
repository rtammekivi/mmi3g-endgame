/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-guess-branch-probability */
/* asmtree-syms: _ZN13CNetworkShortC1ERKs=0x08204764 */
#include "CGrmMostMsg.h"

int isSelected(const void *selection, int attribute) __asm__("FUN_08202600");

class CNetworkShort {
public:
    CNetworkShort(const short &value);

private:
    short m_value;
};

int CGrmMostMsgNodes::writeNode(CMostMsgStream *stream, const SGrmNodeInfo *node, int *isRaw)
{
    int result = 1;
    int position = stream->position();
    const int *selection = node->m_selection;
    if (isSelected(selection, 143)) {
        *isRaw = 1;
        result = writeRawNode(stream, node);
    } else {
        *isRaw = 0;
        m_rawNodes.clear();
        setFieldCountData(stream->data());
        if (stream->writeCount(0) != 1) {
            stream->setPosition(position);
            return 0;
        }
        CGrmFieldWriter writer;
        writer.init(stream, selection);
        result = writeFields(&writer, node);
        if (writer.count())
            setFieldCount(writer.count());
    }
    if (!result)
        stream->setPosition(position);
    return result;
}

void CGrmMostMsgMRD::begin()
{
    if (!m_stream.size() && m_stream.hasSpace(5)) {
        m_optionPosition = m_stream.position();
        m_stream.writeByte(0);
        m_countPosition = m_stream.position();
        m_stream.writeCount(0);
    }
}

int CGrmMostMsgMRD::add(const SGrmNodeInfo *node)
{
    if (m_isWritable) {
        begin();
        int position = m_stream.position();
        int isRaw;
        int isWritten = writeNode(&m_stream, node, &isRaw);
        if (isWritten) {
            if (!isRaw) {
                m_count++;
                setEntryCount(m_count);
            }
            if (node->m_hasMore)
                setResultOption(32);
            else
                setResultOption(0);
            return 0;
        }
        m_stream.setPosition(position);
        setResultOption(32);
        m_isWritable = isWritten;
        return -1;
    }
    return -1;
}

void CGrmMostMsgHRI::begin()
{
    if (!m_stream.size() && m_stream.available() > 7) {
        m_nodePosition = m_stream.position();
        m_stream.writeNetworkShort(CNetworkShort(0));
        m_countPosition = m_stream.position();
        m_stream.writeByte(0);
        m_optionPosition = m_stream.position();
        m_stream.writeCount(0);
    }
}

int CGrmMostMsgHRI::add(const SGrmNodeInfo *node)
{
    if (m_count > 499u || !m_isWritable)
        return -1;
    begin();
    setNode(node->m_id);
    int position = m_stream.position();
    int isWritten = writeEntry(&m_stream, node);
    if (isWritten) {
        m_count++;
        if (node->m_hasMore)
            setResultOption(32);
        else
            setResultOption(0);
    } else {
        m_stream.setPosition(position);
        setResultOption(32);
        m_isWritable = isWritten;
        return -1;
    }
    setEntryCount(m_count);
    return 0;
}
