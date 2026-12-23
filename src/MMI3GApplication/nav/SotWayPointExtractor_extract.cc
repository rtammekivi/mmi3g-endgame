/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11SotWayPointC1Ev=0x08f35a2c */
#include "SotTrace.h"
#include "SotWayPointExtractor.h"

extern const char s_nullPointer[] __asm__("s_099251b4");
extern const char s_failedCheck[] __asm__("s_09925240");
extern const char s_tooManySteps[] __asm__("s_099252c8");

int SotWayPointExtractor::extractAll()
{
    int steps = 0;
    if (m_source->isEmpty())
        return 0;
    m_target->clear();
    m_source->rewind();
    for (;;) {
        if (steps++ > 1000) {
            sotTrace(&sotError, s_tooManySteps, 294);
            return 0;
        }
        SotWayPoint *point = m_source->next();
        if (!point)
            break;
        if (point->isSelected())
            m_target->append(point);
    }
    m_target->rewind();
    steps = 0;
    for (;;) {
        if (steps++ > 1000) {
            sotTrace(&sotError, s_tooManySteps, 313);
            return 0;
        }
        SotWayPoint *point = m_target->next();
        if (!point)
            break;
        point->setExtracted();
    }
    return 1;
}

int SotWayPointExtractor::extractGeometric()
{
    SotWayPoint corner;
    int end;
    int i;
    int last = m_source->count() - 1;
    m_source->rewind();
    m_target->clear();
    SotWayPoint *point;
    int isFound = 0;
    while ((point = m_source->next()) != 0) {
        if (point->isSelected()) {
            isFound = 1;
            break;
        }
    }
    if (!isFound)
        return 1;
    i = m_source->position();
    int index = i - 1;
    point = m_source->at(index);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 65);
        return 0;
    }
    m_target->append(point);
    m_target->last()->setExtracted();
    setOrigin(index);
    index = i;
    do {
        if (index >= last)
            return 1;
        end = index;
        if (!findCorner(index, &end, 80))
            return 0;
        if (index > end) {
            sotTrace(&sotError, s_failedCheck, 84);
            return 0;
        }
        int isFixed = 0;
        for (i = index; i <= end; i++) {
            point = m_source->at(i);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 90);
                return 0;
            }
            if (point->isMarked() || point->isPinned()) {
                isFixed = 1;
                break;
            }
        }
        if (isFixed)
            end = i;
        if (end == index) {
            corner.reset();
            moveOrigin(index, &corner);
        } else if (end - index <= 7) {
            extractRange(index, end - 1);
            corner.reset();
            moveOrigin(end, &corner);
        } else {
            int start = index + 4;
            int width = 0;
            for (i = start; i <= end && width < m_minLength; i++) {
                fitLine(index, i);
                width = deviation(index, i);
            }
            corner.reset();
            if (i == end && width < m_minLength) {
                moveOrigin(i, &corner);
            } else {
                int before = i - 1;
                if (start == before) {
                    end = before;
                    extractRange(index, before - 1);
                    corner.reset();
                    moveOrigin(end, &corner);
                } else {
                    end = before;
                    fitLine(index, before);
                    project(end, &corner);
                }
            }
        }
        corner.setExtracted();
        m_target->append(&corner);
        index = end + 1;
        if (index < last)
            setOrigin(end);
        else
            return 1;
    } while (1);

}

void SotWayPointExtractor::mergePinned()
{
    int position = 0;
    int count = m_target->count();
    if (!m_isMerging)
        return;
    if (m_target->count() == m_source->count())
        return;
    m_source->rewind();
    SotWayPoint *point;
    do {
        point = m_source->next();
        if (!point)
            return;
    } while (!point->isSelected());
    for (int i = 0; i < count; i++) {
        int time;
        if (i == 0) {
            position = 0;
            time = m_target->first()->time();
        } else {
            SotWayPoint *target = m_target->at(position);
            if (!target)
                return;
            time = target->time();
        }
        while (point->time() < time) {
            if (point->isMarked() || point->isSelected())
{
                m_target->insert(position, point);
                position++;
            }
            point = m_source->next();
            if (!point)
                return;
        }
        if (point->time() == time) {
            point = m_source->next();
            if (!point)
                return;
            position++;
        }
    }
}
