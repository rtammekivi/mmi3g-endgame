/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.LineDescription;

public class LineDescriptionCustomHandler {
    public static void formatCustomized(LineDescription lineDescription, AbstractCellWidget[] abstractCellWidgetArray, int n, int n2) {
        switch (lineDescription.customType) {
            case 0: {
                LineDescriptionCustomHandler.formatTMCEU(abstractCellWidgetArray, n2);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "LineDescriptionCustomHandler#formatCustomized no customized formatting done for customtype: %1", (long)lineDescription.customType);
            }
        }
    }

    private static void formatTMCEU(AbstractCellWidget[] abstractCellWidgetArray, int n) {
        int n3;
        int n4;
        int n2 = 3;
        AbstractCellWidget abstractCellWidget = abstractCellWidgetArray[n2];
        if (abstractCellWidget == null) {
            n2 = 2;
            abstractCellWidget = abstractCellWidgetArray[n2];
        }
        if (abstractCellWidget != null && abstractCellWidget.cellType == 1 && abstractCellWidget.getSize() < abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1 && (abstractCellWidget = abstractCellWidgetArray[n2 - 2]) != null && abstractCellWidget.getSize() > abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1) {
            n3 = abstractCellWidget.getLeftPosition();
            n4 = abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1 + (abstractCellWidgetArray[n2].getRightPosition() - abstractCellWidgetArray[n2].getLeftPosition() + 1) - abstractCellWidgetArray[n2].getSize();
            if (abstractCellWidget.getSize() < n4) {
                n4 = abstractCellWidget.getSize();
            }
            abstractCellWidget.setLeftPosition(n3);
            abstractCellWidget.setRightPosition(n3 + n4);
            n3 += n4 + 3;
            abstractCellWidget = abstractCellWidgetArray[n2 - 1];
            if (abstractCellWidget != null) {
                n4 = abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1;
                abstractCellWidget.setLeftPosition(n3);
                abstractCellWidget.setRightPosition(n3 + n4);
            }
            n3 += n4 + 3;
            abstractCellWidget = abstractCellWidgetArray[n2];
            if (abstractCellWidget != null) {
                abstractCellWidget.setLeftPosition(n3);
                abstractCellWidget.setRightPosition(n);
            }
        }
    }
}

