/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc abs=0x0804cdac */
#include "CRGJunctionCalcTurn.h"

extern "C" void *memset(void *to, int value, unsigned int size);
extern "C" int abs(int value);


void copyTurn(SJunctionTurn *to, const SJunctionTurn *from) __asm__("FUN_082a6e60");
int isArmHidden(const SJunctionArm *arm) __asm__("FUN_0828b1f4");
int isArmBefore(const SJunctionArm *arm, const SJunctionArm *other) __asm__("FUN_0828b1d4");
void removeArms(SArmList *arms, int (*isHidden)(const SJunctionArm *arm)) __asm__("FUN_082ec6a8");
void sortArms(SArmList *arms, int (*isBefore)(const SJunctionArm *arm, const SJunctionArm *other)) __asm__("FUN_082c0f44");
const SJunctionArm *sortedArm(const SArmList *arms, int index) __asm__("FUN_0828ccec");
void destroyArms(SArmList *arms) __asm__("FUN_0821e9f4");

void CRGJunctionCalcTurn::turnArmsByAngle(int kind, int side, CRGJunctionArms8 &arms)
{
    arms.m_sectors[4] = 1;
    int turn = arms.turnSector(kind);
    if (side)
        turn = (unsigned char)(8 - turn);
    arms.m_sectors[turn] = 1;
    for (unsigned int i = 0; i < m_maneuver->getElement()->m_turn.m_arms.count(); i++) {
        short angle = m_maneuver->getElement()->m_turn.m_arms.at(i)->m_angle;
        if (angle < 0)
            angle += 360;
        short sector = ((short)(angle % 360) + 22) / 45;
        sector %= 8;
        if (!arms.m_sectors[sector])
            arms.m_sectors[sector] = 1;
        else {
            int other = angle > sector * 45 ? sector + 1 : sector - 1;
            other %= 8;
            if (!arms.m_sectors[other])
                arms.m_sectors[other] = 1;
            else {
                other = (sector - other + sector) % 8;
                if (!arms.m_sectors[other])
                    arms.m_sectors[other] = 1;
            }
        }
    }
    arms.m_sectors[turn] = 0;
    arms.m_sectors[4] = 0;
    arms.updateMask();
    arms.buildList();
}

void CRGJunctionCalcTurn::turnArmsByType(int kind, int side, CRGJunctionArms8 &arms, int &straight)
{
    short others = 0;
    short turns = 0;
    int angle = 0;
    for (unsigned int i = 0; i < m_maneuver->getElement()->m_turn.m_arms.count(); i++) {
        const SJunctionArm *arm = m_maneuver->getElement()->m_turn.m_arms.at(i);
        if (side) {
            if (arm->m_isRight) {
                turns++;
                angle = arm->m_angle;
            } else if (arm->m_angle < -20)
                others++;
        } else {
            if (!arm->m_isRight) {
                turns++;
                angle = arm->m_angle;
            } else if (arm->m_angle > 20)
                others++;
        }
    }
    switch (kind) {
    case 1:
        if (turns > 1) {
            arms.addMirrored(side, 64);
            arms.addMirrored(side, 96);
        } else if (turns == 1) {
            if (abs(angle) <= 112)
                arms.addMirrored(side, 64);
            else
                arms.addMirrored(side, 96);
        }
        break;
    case 2:
        if (turns)
            arms.addMirrored(side, 96);
        break;
    case 3:
        if (others > 1) {
            arms.addMirrored(side, 32);
            arms.addMirrored(side, 64);
        }
        if (others == 1) {
            if (abs(angle) <= 67)
                arms.addMirrored(side, 32);
            else
                arms.addMirrored(side, 64);
        }
        break;
    }
    arms.buildList();
    straight = turns > 0;
}

void CRGJunctionCalcTurn::squareArms(CRGJunctionArms16 &arms, unsigned char &exit)
{
    unsigned int back = 8;
    arms.clear();
    short turn = m_maneuver->getElement()->m_turn.m_angle;
    if (turn > 180)
        turn = 180;
    else if (turn < -180)
        turn = -180;
    unsigned int end = arms.angleSector(turn);
    for (unsigned int i = 0; i < m_maneuver->getElement()->m_turn.m_arms.count(); i++) {
        const SJunctionArm *arm = m_maneuver->getElement()->m_turn.m_arms.at(i);
        const short &angle = arm->m_angle;
        if (angle < -180 || angle > 180)
            continue;
        unsigned int sector = arms.angleSector(angle);
        if ((sector == 8 || sector == end) != 0)
            continue;
        if (!m_config.m_flags[1].isSet(1)) {
            if (!arm->m_isRight && m_maneuver->isRightHandTraffic())
                continue;
            if (arm->m_isRight && !m_maneuver->isRightHandTraffic())
                continue;
            if (m_maneuver->isRightHandTraffic()) {
                if (end > back) {
                    if ((sector <= back || sector >= end) != 0)
                        continue;
                } else {
                    if ((sector <= back && sector >= end) != 0)
                        continue;
                }
            } else {
                if (end > back) {
                    if ((sector >= back && sector <= end) != 0)
                        continue;
                } else {
                    if ((sector >= back || sector <= end) != 0)
                        continue;
                }
            }
        }
        arms.m_mask |= 1 << sector;
    }
    end <<= 4;
    exit = end;
    arms.buildList();
}

void CRGJunctionCalcTurn::roundaboutArms(CRGJunctionArms16 &arms, unsigned char &exit)
{
    signed char slots[16];
    memset(slots, -1, 16);
    SJunctionTurn turn;
    copyTurn(&turn, &m_maneuver->getElement()->m_turn);
    removeArms(&turn.m_arms, isArmHidden);
    sortArms(&turn.m_arms, isArmBefore);
    int end = positionSector(m_maneuver->isRightHandTraffic(), turn.m_position);
    slots[end] = 127;
    exit = sectorDirection(end);
    int i;
    for (i = 0; i < (int)turn.m_arms.count(); i++) {
        if (sortedArm(&turn.m_arms, i)->m_isClosed && !m_config.m_allArms)
            continue;
        int sector = positionSector(m_maneuver->isRightHandTraffic(), sortedArm(&turn.m_arms, i)->m_position);
        if (slots[sector] == 127) {
            if (sortedArm(&turn.m_arms, i)->m_position < turn.m_position)
                sector = (short)(sector - 1);
            else
                sector = (short)(sector + 1);
        } else if (slots[sector] >= 0) {
            if (i > 1 && slots[sector - 1] < 0)
                slots[sector - 1] = slots[sector];
            else {
                sector = (short)(sector + 1);
                if (sector > 15)
                    sector = 0;
            }
        }
        if (slots[sector] < 0)
            slots[sector] = i;
    }
    arms.clear();
    for (i = 0; i <= 15; i++) {
        if (m_config.m_flags[0].isSet(1) || i < end) {
            int slot = slots[i];
            if ((slot >= 0 && slot != 127) != 0) {
                unsigned char direction = sectorDirection((short)i);
                arms.m_list.append(direction);
            }
        }
    }
    destroyArms(&turn.m_arms);
}
