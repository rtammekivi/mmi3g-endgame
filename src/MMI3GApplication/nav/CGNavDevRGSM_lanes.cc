/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGNavDevLaneC1Ev=0x0833a9e0 _ZN13CGNavDevLanesC1Ev=0x080c1658 _ZN13CGNavDevLanesD1Ev=0x080bbe80 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGNavDevCtrl.h"
#include "CGNavDevRGSM.h"

extern const char s_warnEnteringFallbackFoundNoContinuationLane[] __asm__("s_09840748");
extern const char s_fillDividerInLaneHasLeftLeftShapeHasRightRightShapeResulting[] __asm__("s_09840780");
extern const CHBTraceInfo traceTopicRGGuidanceInfo __asm__("d_09d0f504");

void CGNavDevRGSM::updateLanes(const CGNavDevLaneInfos &infos)
{
    CHBTrace trace(&traceTopicRGGuidanceInfo);
    CGNavDevLane lanes[64];
    int isEnd = 0;
    for (int i = 0; i < infos.m_lanes.count() && i < 64; i++) {
        lanes[i].m_type = infos.m_lanes.at(i).m_type;
        if ((int)(infos.m_lanes.at(i).m_flags & 1) > 0)
            lanes[i].m_status = 0;
        else if ((int)(infos.m_lanes.at(i).m_flags & 2) > 0)
            lanes[i].m_status = 2;
        else
            lanes[i].m_status = 1;
        isEnd = 0;
        if (infos.m_lanes.at(i).m_directions.count() > 0 && infos.m_lanes.at(i).m_directions.at(0) != -1) {
            lanes[i].m_isRecommended1 = infos.m_lanes.at(i).m_directions.at(0) & 1;
            lanes[i].m_direction1 = (unsigned char)infos.m_lanes.at(i).m_directions.at(0) >> 4;
        } else {
            lanes[i].m_isRecommended1 = 0;
            lanes[i].m_direction1 = 255;
            isEnd = 1;
        }
        if (infos.m_lanes.at(i).m_directions.count() > 1 && infos.m_lanes.at(i).m_directions.at(1) != -1 && !isEnd) {
            lanes[i].m_isRecommended2 = infos.m_lanes.at(i).m_directions.at(1) & 1;
            lanes[i].m_direction2 = (unsigned char)infos.m_lanes.at(i).m_directions.at(1) >> 4;
        } else {
            lanes[i].m_isRecommended2 = 0;
            lanes[i].m_direction2 = 255;
            isEnd = 1;
        }
        if (infos.m_lanes.at(i).m_directions.count() > 2 && infos.m_lanes.at(i).m_directions.at(2) != -1 && !isEnd) {
            lanes[i].m_isRecommended3 = infos.m_lanes.at(i).m_directions.at(2) & 1;
            lanes[i].m_direction3 = (unsigned char)infos.m_lanes.at(i).m_directions.at(2) >> 4;
        } else {
            lanes[i].m_isRecommended3 = 0;
            lanes[i].m_direction3 = 255;
            isEnd = 1;
        }
        if (infos.m_lanes.at(i).m_directions.count() > 3 && infos.m_lanes.at(i).m_directions.at(3) != -1 && !isEnd) {
            lanes[i].m_isRecommended4 = infos.m_lanes.at(i).m_directions.at(3) & 1;
            lanes[i].m_direction4 = (unsigned char)infos.m_lanes.at(i).m_directions.at(3) >> 4;
        } else {
            lanes[i].m_isRecommended4 = 0;
            lanes[i].m_direction4 = 255;
            isEnd = 1;
        }
        if (infos.m_lanes.at(i).m_directions.count() > 4 && infos.m_lanes.at(i).m_directions.at(4) != -1 && !isEnd) {
            lanes[i].m_isRecommended5 = infos.m_lanes.at(i).m_directions.at(4) & 1;
            lanes[i].m_direction5 = (unsigned char)infos.m_lanes.at(i).m_directions.at(4) >> 4;
        } else {
            lanes[i].m_isRecommended5 = 0;
            lanes[i].m_direction5 = 255;
            isEnd = 1;
        }
        if (infos.m_lanes.at(i).m_directions.count() > 5 && infos.m_lanes.at(i).m_directions.at(5) != -1 && !isEnd) {
            lanes[i].m_isRecommended6 = infos.m_lanes.at(i).m_directions.at(5) & 1;
            lanes[i].m_direction6 = (unsigned char)infos.m_lanes.at(i).m_directions.at(5) >> 4;
        } else {
            lanes[i].m_isRecommended6 = 0;
            lanes[i].m_direction6 = 255;
        }
    }
    if (infos.m_lanes.count() > 0) {
        int isContinuationFound = 0;
        for (int i = 0; i < infos.m_lanes.count(); i++) {
            if (infos.m_lanes.at(i).m_flags >> 3 == 0) {
                isContinuationFound = 1;
                break;
            }
        }
        if (isContinuationFound) {
            int isBehind = 0;
            int hasNeighbour = 0;
            for (int i = 0; i < infos.m_lanes.count(); i++) {
                if (infos.m_lanes.at(i).m_type != 128 && infos.m_lanes.at(i).m_type != 129 && infos.m_lanes.at(i).m_type != 130 && infos.m_lanes.at(i).m_type != 131) {
                    int distance = infos.m_lanes.at(i).m_flags >> 3;
                    if (distance == 0) {
                        isBehind = 1;
                        lanes[i].m_shape = 0;
                    } else if (isBehind == 1) {
                        switch (distance) {
                        case 0:
                        case 1:
                            if (hasNeighbour)
                                lanes[i].m_shape = 4;
                            else
                                lanes[i].m_shape = 5;
                            break;
                        case 2:
                            if (!hasNeighbour)
                                lanes[i].m_shape = 7;
                            else
                                lanes[i].m_shape = 6;
                            break;
                        }
                        if (i + 2 >= infos.m_lanes.count()) {
                            if (!hasNeighbour)
                                lanes[i].m_shape = 7;
                            else
                                lanes[i].m_shape = 6;
                            break;
                        }
                        hasNeighbour = 1;
                    }
                }
            }
            int isBefore = 0;
            int hasFollower = 0;
            for (int i = infos.m_lanes.count() - 1; i >= 0; i--) {
                if (infos.m_lanes.at(i).m_type != 128 && infos.m_lanes.at(i).m_type != 129 && infos.m_lanes.at(i).m_type != 130 && infos.m_lanes.at(i).m_type != 131) {
                    int distance = infos.m_lanes.at(i).m_flags >> 3;
                    if (distance == 0) {
                        lanes[i].m_shape = 0;
                        isBefore = 1;
                    } else if (isBefore == 1) {
                        switch (distance) {
                        case 0:
                        case 1:
                            if (hasFollower)
                                lanes[i].m_shape = 4;
                            else
                                lanes[i].m_shape = 3;
                            break;
                        case 2:
                            if (!hasFollower)
                                lanes[i].m_shape = 1;
                            else
                                lanes[i].m_shape = 2;
                            break;
                        }
                        if (i <= 1) {
                            if (!hasFollower)
                                lanes[i].m_shape = 1;
                            else
                                lanes[i].m_shape = 2;
                            break;
                        }
                        hasFollower = 1;
                    }
                }
            }
        } else {
            trace.warning(s_warnEnteringFallbackFoundNoContinuationLane);
            int isFirst = 1;
            for (int i = 0; i < infos.m_lanes.count(); i++) {
                if (infos.m_lanes.at(i).m_type != 128 && infos.m_lanes.at(i).m_type != 129 && infos.m_lanes.at(i).m_type != 130 && infos.m_lanes.at(i).m_type != 131) {
                    const int isLast = i + 2 >= infos.m_lanes.count();
                    if (isFirst) {
                        if (!isLast)
                            lanes[i].m_shape = 5;
                    }
                    if (isFirst) {
                        if (isLast)
                            lanes[i].m_shape = 7;
                    }
                    if (!isFirst) {
                        if (!isLast)
                            lanes[i].m_shape = 5;
                    }
                    if (!isFirst) {
                        if (isLast)
                            lanes[i].m_shape = 6;
                    }
                    isFirst = 0;
                }
            }
        }
    }
    for (int i = 0; i < infos.m_lanes.count(); i++) {
        if (infos.m_lanes.at(i).m_type == 128 || infos.m_lanes.at(i).m_type == 129 || infos.m_lanes.at(i).m_type == 130 || infos.m_lanes.at(i).m_type == 131) {
            int hasLeft = 0;
            int hasRight = 0;
            int leftShape = 0;
            int rightShape = 0;
            if (i > 0) {
                hasLeft = 1;
                leftShape = lanes[i - 1].m_shape;
            }
            if (i < infos.m_lanes.count() - 1) {
                hasRight = 1;
                rightShape = lanes[i + 1].m_shape;
            }
            lanes[i].m_shape = 0;
            do {
                if (hasLeft) {
                    if (hasRight) {
                        if (leftShape || rightShape) {
                            if (rightShape == 3)
                                lanes[i].m_shape = 4;
                            else
                                lanes[i].m_shape = 5;
                        }
                        break;
                    }
                }
                if (!hasLeft) {
                    if (rightShape)
                        lanes[i].m_shape = 6;
                } else {
                    if (leftShape)
                        lanes[i].m_shape = 6;
                }
            } while (0);
            if (trace.isEnabled(64))
                trace.debug(s_fillDividerInLaneHasLeftLeftShapeHasRightRightShapeResulting, i, hasLeft, leftShape, hasRight, rightShape, lanes[i].m_shape);
        }
    }
    CGNavDevLanes laneList;
    for (int i = 0; i < infos.m_lanes.count(); i++)
        laneList.append(lanes[i]);
    controller()->setRG_LaneRecommendation(laneList);
}
