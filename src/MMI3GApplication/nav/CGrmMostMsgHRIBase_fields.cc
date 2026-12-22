/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-strength-reduce */
/* asmtree-syms: memcpy=0x08049910 _ZN10CFieldTextC1EPKc=0x08e9d280 */
#include "CGrmMostMsg.h"

unsigned textLength(const char *text) __asm__("FUN_0804cc08");

class CFieldText {
public:
    CFieldText(const char *text);

private:
    char m_text[264];
};

struct SManeuverSymbol {
    int m_data[67];
};

class CTmcTexts {
public:
    unsigned count() const __asm__("FUN_0820536c");
    const CNavFieldText *at(unsigned index) const __asm__("FUN_0820537c");
};

int textSize(const CNavFieldText *text) __asm__("FUN_08206160");

int CGrmMostMsgHRIBase::writeFields(CGrmFieldWriter *writer, const CGrmNodeInfo *node)
{
    writer->writeInt(1, node->start());
    writer->writeInt(2, node->end());
    writer->writeByte(12, node->m_id.kind());
    writer->writeText(3, CFieldText(node->m_street));
    writer->writeText(5, CFieldText(node->m_direction));
    writer->writeText(4, CFieldText(node->m_exit));
    writer->writeText(17, CFieldText(node->m_sign));
    if (node->m_id.level() == 8)
        writer->writeText(6, 1, node->m_text);
    else
        writer->writeText(6, 0, node->m_text);
    writer->writePosition(7, toNavigationPoint((const SNavPoint &)node->m_destination));
    for (unsigned i = 0; i < CGrmNodeInfo::eNames; i++) {
        const char *name = node->m_names[i];
        if (!textLength(name))
            break;
        writer->writeText(11, CFieldText(name));
    }
    writer->writeFlag(10);
    writer->writeShort(9, node->flags());
    writer->writeState(13, node->m_state);
    writer->writeNumber(15, node->startTime());
    writer->writeNumber(16, node->endTime());
    writer->writeByte(18, node->side());
    writer->writeByte(27, node->startType());
    writer->writeByte(28, node->endType());
    writer->writeByte(33, node->type());
    writer->writeShort(14, node->roadType());
    writer->writeInt(37, node->junctionDistance());
    writer->writeInt(38, node->maneuverDistance());
    writer->writeInt(25, node->length());
    writer->writeRectangle(22, node->m_bounds.toWgs());
    writer->writeNumber(26, node->timeZone());
    writer->writeNumber(31, node->value3916());
    writer->writeNumber(32, node->value3920());
    writer->writePosition(20, toNavigationPoint((const SNavPoint &)node->m_start));
    writer->writePosition(21, toNavigationPoint((const SNavPoint &)node->m_destination));
    if (isSelected(&node->m_options, 19)) {
        SManeuverSymbol symbol;
        readSymbol(node->m_maneuver, &symbol);
        writer->writeSymbol(19, symbol);
    }
    writer->writeTrail(35, node->m_id.trailId());
    writer->writeLanes(36, node->m_4552);
    writer->writeInt(130, node->country());
    writer->writeInt(131, node->region());
    writer->writePositionPair(135, pointPair((const SNavPoint &)node->m_start));
    writer->writePositionPair(136, pointPair((const SNavPoint &)node->m_4048));
    writer->writePositionPair(138, pointPair((const SNavPoint &)node->m_4108));
    writer->writePositionPair(139, pointPair((const SNavPoint &)node->m_4096));
    writer->writePositionPair(141, pointPair((const SNavPoint &)node->m_4084));
    writer->writePositionPair(142, pointPair((const SNavPoint &)node->m_destination));
    writer->writePositionPair(137, pointPair((const SNavPoint &)node->m_4060));
    writer->writeShort(128, node->trip());
    writer->writeSegment(129, node->m_id);
    writer->writeInt(134, node->m_4124);
    writer->writeNumber(132, node->m_4128);
    writer->writeNumber(133, node->m_4132);
    writer->writeByte(140, node->m_roadAttribute);
    writer->writeSegment(39, node->m_previous);
    writer->writeSegment(40, node->m_next);
    writer->writeRoute(41, node->m_4000);
    writer->writeRectangle(42, node->m_routeBounds.toWgs());
    if (node->m_tour.m_texts) {
        for (unsigned short i = 0; i < node->m_tour.m_texts->count(); i++) {
            if (textSize(node->m_tour.m_texts->at(i)) > 0) {
                if (isSelected(&node->m_options, 44))
                    writer->writeText(44, node->m_tour.m_texts->at(i));
                else if (isSelected(&node->m_options, 43))
                    writer->writeText(43, node->m_tour.m_texts->at(i));
            }
        }
    }
    writer->writeInt(145, node->m_tour.m_destination);
    writer->writeInt(146, node->m_tour.m_id);
    writer->writeFlag(147);
    writer->writeInt(148, node->m_tour.m_count);
    writer->writeText(149, CFieldText(node->m_tour.m_name));
    writer->writeInt(150, node->m_5812[0]);
    writer->writeInt(151, node->m_5812[1]);
    writer->writeInt(153, node->m_5812[2]);
    writer->writeInt(152, node->m_5812[3]);
    writer->writeByte(45, node->tourKind());
    traceNode(node);
    return writer->isWritten();
}
