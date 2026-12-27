/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CHBParameterArrayC1ERKS_=0x080994dc _ZN17CHBParameterArrayD1Ev=0x08099528 */
#include "CHBFunctionPropDynamicArrayOfRecord.h"

void CHBFunctionPropDynamicArrayOfRecord::writeRecords(CHBMessageStream *stream, unsigned short tag, unsigned char position)
{
    if (tag == 0) {
        if (position == 0) {
            int i = 0;
            for (i = position; i < m_records.count(); i++) {
                unsigned short recordTag = m_records[i].m_tag;
                CHBParameterArray parameters(m_records[i].m_parameters);
                if (m_tags.indexOf(recordTag) != -1)
                    for (int j = 0; j < m_232; j++)
                        parameters[j]->writeToStream(stream);
                if (i == m_records.count() - 1 && i == m_tags.count())
                    for (int j = 0; j < m_232; j++)
                        parameters[j]->writeToStream(stream);
            }
        }
    } else if (position == 0) {
        CHBParameterArray parameters(m_records[indexOfTag(tag)].m_parameters);
        int i = 0;
        for (i = position; i < m_232; i++)
            parameters[i]->writeToStream(stream);
    } else if (position <= m_232) {
        CHBParameterArray parameters(m_records[indexOfTag(tag)].m_parameters);
        parameters[position - 1]->writeToStream(stream);
    }
}
