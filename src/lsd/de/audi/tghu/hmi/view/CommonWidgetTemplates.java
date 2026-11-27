/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.ATIPFont;
import de.audi.tghu.hmi.view.ListLineDescription;
import de.audi.tghu.hmi.view.ScreenWidget;
import fi.hybrid.a2dg.SolidPaint;

public class CommonWidgetTemplates {
    private static int[][] defaultLLD1ColAlignment = new int[][]{{1, 0, 0, -1}};
    private static int[][] defaultLLD2ColAlignment = new int[][]{{1, 0, 0, -1}, {1, 0, 0, -1}};
    private static int[][] defaultLLD1ColCellAttributes = new int[][]{{-1, 0, -1, 0, -1, 1, 0, 0}};
    private static int[][] defaultLLD2ColCellAttributes = new int[][]{{-1, 0, -1, 1, -1, 1, 0, 0}, {-1, 1, -1, 0, -1, 1, 0, 0}};

    public static ScreenWidget createDefaultScreen(int n, AbstractScreenFactory abstractScreenFactory, ATIPFont[] aTIPFontArray, SolidPaint[] solidPaintArray) {
        ScreenWidget screenWidget = new ScreenWidget(n);
        screenWidget.setScreenFactory(abstractScreenFactory);
        screenWidget.setFonts(aTIPFontArray);
        screenWidget.setPaints(solidPaintArray);
        return screenWidget;
    }

    public static int[][] getDefault1ColListLineAlignment() {
        return defaultLLD1ColAlignment;
    }

    public static int[][] getDefault2ColListLineAlignment() {
        return defaultLLD2ColAlignment;
    }

    public static int[][] getDefault1ColListLineCellAttributes() {
        return defaultLLD1ColCellAttributes;
    }

    public static int[][] getDefault2ColListLineCellAttributes() {
        return defaultLLD2ColCellAttributes;
    }

    public static ListLineDescription createDefaultLLD(int n, int[] nArray, int[][] nArray2, int[] nArray3, int[] nArray4, int[] nArray5, int[][] nArray6, int[] nArray7) {
        ListLineDescription listLineDescription = new ListLineDescription();
        listLineDescription.evaluationDirection = n;
        listLineDescription.cellTypes = nArray;
        listLineDescription.cellAttributes = nArray2;
        listLineDescription.cellSpaces = nArray3;
        listLineDescription.setBitmapIndex(nArray4);
        listLineDescription.setLabelIndex(nArray5);
        listLineDescription.setAlignment(nArray6);
        listLineDescription.setColumnMapping(nArray7);
        return listLineDescription;
    }
}

