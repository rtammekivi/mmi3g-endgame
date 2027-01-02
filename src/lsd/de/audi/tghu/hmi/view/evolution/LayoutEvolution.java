/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.WidgetConstants;
import de.audi.tghu.hmi.view.Theme;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;

public class LayoutEvolution
implements Layout,
WidgetConstants {
    private static final int MAX_FONT_SIZE_IN_POINTS = 100;
    private static final int MAX_FONT_SIZE_IN_PIXELS = 80;
    private static final float FACTOR_MAPPING_FONTSIZES = 1.4f;
    private static final int MENU_LINE_WIDTH = 573;
    private static final int DISPLAY_WIDTH = 800;
    private static final int DISPLAY_HEIGHT = 480;
    private static final int MENU_CLIPPING_WIDTH = 700;
    private static final int MOVE_CURSOR_X_OFFSET = 65;
    private static final int SK_NW_LAMP_X_D3_C6_Q7 = 39;
    private static final int SK_NW_LAMP_Y_D3_C6_Q7 = 58;
    private static final int SK_NE_LAMP_X_D3_C6_Q7 = 30;
    private static final int SK_NE_LAMP_Y_D3_C6_Q7 = 58;
    private static final int SK_SW_LAMP_X_D3_C6_Q7 = 39;
    private static final int SK_SW_LAMP_Y_D3_C6_Q7 = 18;
    private static final int SK_SE_LAMP_X_D3_C6_Q7 = 29;
    private static final int SK_SE_LAMP_Y_D3_C6_Q7 = 18;
    private static final int SK_TEL_Y_OFFSET_D3_C6_Q7 = 0;
    private static final int SK_NW_LAMP_X_B8_Q5 = 0;
    private static final int SK_NW_LAMP_Y_B8_Q5 = 17;
    private static final int SK_NE_LAMP_X_B8_Q5 = 76;
    private static final int SK_NE_LAMP_Y_B8_Q5 = 17;
    private static final int SK_SW_LAMP_X_B8_Q5 = 0;
    private static final int SK_SW_LAMP_Y_B8_Q5 = 150;
    private static final int SK_SE_LAMP_X_B8_Q5 = 75;
    private static final int SK_SE_LAMP_Y_B8_Q5 = 150;
    private static final int SK_TEL_Y_OFFSET_B8_Q5 = -25;
    private static int skNWLampX = 39;
    private static int skNWLampY = 58;
    private static int skNELampX = 30;
    private static int skNELampY = 58;
    private static int skSWLampX = 39;
    private static int skSWLampY = 18;
    private static int skSELampX = 29;
    private static int skSELampY = 18;
    private static int skTelOffsetY = 0;
    private static final int BITMAP_OFFSET_SOFTKEY_D3_C6_Q7 = 0;
    private static final int BITMAP_OFFSET_SOFTKEY_B8_Q5 = 5;
    private static int bitmapOffsetSoftkey = 0;
    private static final int FISHCAN_SUBTITLE_LINE_X_OFFSET = 0;
    private static final int FISHCAN_SUBTITLE_LINE_Y_OFFSET = 59;
    private static final int FISHCAN_SPELLER_SUBTITLE_LINE_X_OFFSET = 0;
    private static final int FISHCAN_SPELLER_SUBTITLE_LINE_Y_OFFSET = 12;
    private static final int ROW_HEIGHT = 45;
    private static final int ROW_OVERALL = 50;
    private static final int ROW_HEIGHT_TOOLTIP = 45;
    private static final int ROW_OVERALL_TOOLTIP = 50;
    private static final int SDS_SYMBOL_WIDTH = 93;
    private static final int SDS_SYMBOL_Y_OFFSET = 5;
    private static final int TOOLTIP_DISTANCE_TO_BORDER_H = 10;
    private static final int TOOLTIP_DISTANCE_TO_BORDER_V = 5;
    private static final int TOOLTIP_DISTANCE_BOTTOM_LINE_Y = 412;
    private static final int TOOLTIP_OFFSET_TOP_LINE_Y = 19;
    public static final int FONT_SIZE_ROADICON = 21;
    private static final int DESCRIPTION_STANDARD = 0;
    private static LineDescription[][] lineDescriptions = new LineDescription[4][];
    private static final int[] TEXT_PATTERN_ONE_ROW = new int[]{0};
    private static final int[] TEXT_PATTERN_TWO_ROWS = new int[]{0, 0};
    private static final int[] TEXT_PATTERN_THREE_ROWS = new int[]{1, 0, 0};
    private static final int[] TEXT_PATTERN_FOUR_ROWS = new int[]{1, 1, 0, 0};
    private static final int[] TEXT_PATTERN_FIVE_ROWS = new int[]{1, 1, 1, 0, 0};
    private static final int[] TEXT_PATTERN_SIX_ROWS = new int[]{2, 2, 1, 1, 0, 0};
    private static final int[] mapFontSizesToPoints = new int[80];
    private static final int[] mapFontSizesToPixels = new int[100];
    private static final int[][] staticBitmapParameters = new int[3][3];
    private static final int[][] staticCompositeParameters = new int[15][2];
    private static final int TEXT_EXPORT_MAX_MENU_ITEM_WIDTH = 506;
    private static final int TEXT_EXPORT_CURSOR_BAR_WIDTH = 85;
    private static final int TEXT_EXPORT_TEXT_GAP = 17;
    private static final int TEXT_EXPORT_DEFAULT_GAP = 11;
    private static final int TEXT_EXPORT_FAKE_VALUE = -3;
    private static final int TEXT_EXPORT_ARROW_WIDTH_COMBOBOX = 26;
    private static final int TEXT_EXPORT_CHECKBOX_WIDTH = 30;
    private static final int TEXT_EXPORT_ROTARY_ACTION_WIDTH = 39;
    private static final int TEXT_EXPORT_ARROW_WIDTH_SUBMENU = 24;
    private static final int TEXT_EXPORT_INNER_TEXTFIELD_GAP = 14;
    private static final int TEXT_EXPORT_MAX_DATE_WIDTH = 200;
    private static final int POPIN_DELTA_TURNOVER = 5;

    private static void computeVehicleDependentParameters() {
        int n = SysConst.getSysConst(30);
        if (Theme.isEnabled()) {
            // the lamps are the same bar in every car
            skNWLampX = 0;
            skNWLampY = 9;
            skNELampX = 76;
            skNELampY = 9;
            skSWLampX = 0;
            skSWLampY = 158;
            skSELampX = 75;
            skSELampY = 158;
            bitmapOffsetSoftkey = 5;
            skTelOffsetY = -25;
        } else if (n == 3 || n == 4) {
            skNWLampX = 0;
            skNWLampY = 17;
            skNELampX = 76;
            skNELampY = 17;
            skSWLampX = 0;
            skSWLampY = 150;
            skSELampX = 75;
            skSELampY = 150;
            bitmapOffsetSoftkey = 5;
            skTelOffsetY = -25;
        } else {
            skNWLampX = 39;
            skNWLampY = 58;
            skNELampX = 30;
            skNELampY = 58;
            skSWLampX = 39;
            skSWLampY = 18;
            skSELampX = 29;
            skSELampY = 18;
            bitmapOffsetSoftkey = 0;
            skTelOffsetY = 0;
        }
    }

    private static void initializeStaticBitmapParameters() {
        LayoutEvolution.staticBitmapParameters[0] = new int[]{3, 22, 22};
        LayoutEvolution.staticBitmapParameters[1] = new int[]{1, 22, 22};
        LayoutEvolution.staticBitmapParameters[2] = new int[]{3, 80, 1};
    }

    private static void initializeStaticCompositeParameters() {
        LayoutEvolution.staticCompositeParameters[8] = new int[]{74, 245};
        LayoutEvolution.staticCompositeParameters[9] = Theme.isEnabled() ? new int[]{624, 46} : new int[]{80, 22};
        LayoutEvolution.staticCompositeParameters[10] = new int[]{22, 22};
        LayoutEvolution.staticCompositeParameters[11] = new int[]{22, 22};
        LayoutEvolution.staticCompositeParameters[14] = new int[]{80, 1};
        LayoutEvolution.staticCompositeParameters[13] = new int[]{30, 13};
        LayoutEvolution.staticCompositeParameters[12] = new int[]{30, 13};
    }

    private static void initializeApplicationInformation() {
        ListCell[] listCellArray = new ListCell[7];
        listCellArray[0] = new IntegerListCell(800);
        listCellArray[1] = new IntegerListCell(480);
        listCellArray[2] = new IntegerListCell(57);
        listCellArray[3] = new IntegerListCell(109);
        listCellArray[4] = new IntegerListCell(140);
        listCellArray[5] = new IntegerListCell(205);
        listCellArray[6] = new IntegerListCell(311);
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractWidget.hmiService.getModel(321));
        if (listModelApp != null) {
            listModelApp.setMaxColumns(7);
            listModelApp.setMaxRows(1);
            listModelApp.addRow(listCellArray);
        }
    }

    public Composite buildStaticCompositeSKNW(HWGManager hWGManager) {
        return hWGManager.getComposite(158, 195);
    }

    public Composite buildStaticCompositeSKNE(HWGManager hWGManager) {
        return hWGManager.getComposite(158, 195);
    }

    public Composite buildStaticCompositeSKSW(HWGManager hWGManager) {
        return hWGManager.getComposite(157, 204);
    }

    public Composite buildStaticCompositeSKSE(HWGManager hWGManager) {
        return hWGManager.getComposite(157, 204);
    }

    public Composite buildStaticCompositeSKNWBIG(HWGManager hWGManager) {
        return hWGManager.getComposite(200, 205);
    }

    public Composite buildStaticCompositeSKNEBIG(HWGManager hWGManager) {
        return hWGManager.getComposite(200, 205);
    }

    public Composite buildStaticCompositeSKSWBIG(HWGManager hWGManager) {
        return hWGManager.getComposite(200, 205);
    }

    public Composite buildStaticCompositeSKSEBIG(HWGManager hWGManager) {
        return hWGManager.getComposite(200, 205);
    }

    public Composite buildStaticCompositeTitleLine(HWGManager hWGManager) {
        return hWGManager.getComposite(390, 47);
    }

    public Composite buildStaticCompositeStatusLine(HWGManager hWGManager) {
        return hWGManager.getComposite(390, 47);
    }

    public Composite buildStaticCompositeFishcanNorth(HWGManager hWGManager) {
        return null;
    }

    public Composite buildStaticCompositeFishcanSouth(HWGManager hWGManager) {
        return null;
    }

    public Composite buildStaticCompositeFishcanEast(HWGManager hWGManager) {
        return null;
    }

    public Composite buildStaticCompositeFishcanWest(HWGManager hWGManager) {
        return null;
    }

    public Composite buildStaticCompositeFishcanSubtitle(HWGManager hWGManager) {
        return hWGManager.getComposite(600, 2);
    }

    public Composite buildStaticCompositeFishcanSpeller(HWGManager hWGManager) {
        return hWGManager.getComposite(600, 50);
    }

    public Composite buildStaticComposite(HWGManager hWGManager, int n) {
        try {
            return hWGManager.getComposite(staticCompositeParameters[n][0], staticCompositeParameters[n][1]);
        }
        catch (IllegalArgumentException illegalArgumentException) {
            AbstractWidget.logChannel.log(10000, "LayoutEvolution#buildStaticComposite invalid parameters for static composite with id %1. Composite was not created.", (long)n);
            return null;
        }
    }

    public Bitmap buildStaticBitmap(HWGManager hWGManager, int n) {
        try {
            return hWGManager.getBitmap(staticBitmapParameters[n][0], staticBitmapParameters[n][1], staticBitmapParameters[n][2]);
        }
        catch (IllegalArgumentException illegalArgumentException) {
            AbstractWidget.logChannel.log(10000, "LayoutEvolution#buildStaticBitmap invalid parameters for static bitmap with id %1. Bitmap was not be created.", (long)n);
            return null;
        }
    }

    public Composite buildMenuLine(HWGManager hWGManager) {
        return hWGManager.getComposite(573, 50);
    }

    public int getRowHeight() {
        return 45;
    }

    public int getRowOverall() {
        return 50;
    }

    public int getRowHeightToolTip() {
        return 45;
    }

    public int getRowOverallToolTip() {
        return 50;
    }

    public LineDescription[] getLineDescription(int n) {
        if (lineDescriptions == null) {
            lineDescriptions = new LineDescription[4][];
        }
        if (lineDescriptions[n] == null) {
            LayoutEvolution.buildLineDescription(n);
        }
        return lineDescriptions[n];
    }

    private static void buildLineDescription(int n) {
        LayoutEvolution.lineDescriptions[n] = new LineDescription[1];
        LayoutEvolution.lineDescriptions[n][0] = new LineDescription();
        LineDescription lineDescription = lineDescriptions[n][0];
        lineDescription.evaluationDirection = 1;
        lineDescription.cellSpaces = new int[]{17};
        lineDescription.cellAttributes = new int[2][8];
        if (n == 2) {
            int[] nArray = lineDescription.cellAttributes[0];
            nArray[0] = -1;
            nArray[1] = 0;
            nArray[2] = 0;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = lineDescription.cellAttributes[1];
            nArray[0] = 3;
            nArray[1] = 3;
            nArray[2] = -1;
            nArray[3] = 0;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray[7] = 3;
            lineDescription.cellTypes = new int[]{1, 6};
        } else {
            int[] nArray = lineDescription.cellAttributes[0];
            nArray[0] = -1;
            nArray[1] = 0;
            nArray[2] = 0;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = lineDescription.cellAttributes[1];
            nArray[0] = 0;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 0;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            switch (n) {
                case 0: {
                    lineDescription.cellTypes = new int[]{1, 9};
                    break;
                }
                case 1: {
                    lineDescription.cellTypes = new int[]{1, 5};
                    break;
                }
                case 3: {
                    lineDescription.cellTypes = new int[]{1, 7};
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "LayoutClassic#buildLineDescription unknown line description type: %1", (long)n);
                }
            }
        }
    }

    public int getDistance(int n) {
        switch (n) {
            case 1: {
                return 800;
            }
            case 2: {
                return 480;
            }
            case 3: {
                return 700;
            }
            case 4: {
                return skNWLampX;
            }
            case 5: {
                return skNWLampY;
            }
            case 6: {
                return skNELampX;
            }
            case 7: {
                return skNELampY;
            }
            case 10: {
                return skSELampX;
            }
            case 11: {
                return skSELampY;
            }
            case 8: {
                return skSWLampX;
            }
            case 9: {
                return skSWLampY;
            }
            case 17: {
                return skTelOffsetY;
            }
            case 16: {
                return bitmapOffsetSoftkey;
            }
            case 12: {
                return 0;
            }
            case 13: {
                return 59;
            }
            case 14: {
                return 0;
            }
            case 15: {
                return 12;
            }
            case 18: {
                return 10;
            }
            case 19: {
                return 5;
            }
            case 21: {
                return 412;
            }
            case 24: {
                return 19;
            }
            case 20: {
                return 21;
            }
            case 22: {
                return 93;
            }
            case 23: {
                return 5;
            }
            case 25: {
                return 65;
            }
            case 31: {
                return 26;
            }
            case 34: {
                return 24;
            }
            case 32: {
                return 30;
            }
            case 27: {
                return 85;
            }
            case 29: {
                return 11;
            }
            case 30: {
                return -3;
            }
            case 35: {
                return 14;
            }
            case 26: {
                return 506;
            }
            case 33: {
                return 39;
            }
            case 28: {
                return 17;
            }
            case 36: {
                return 200;
            }
            case 37: {
                return 5;
            }
        }
        AbstractWidget.logChannel.log(1000000, "LayoutEvolution#getDistance type: %1 is not supported by this layout", (long)n);
        return 0;
    }

    public int getMenuLineWidth() {
        return 573;
    }

    public int[] getTextPattern(int n) {
        switch (n) {
            case 1: {
                return TEXT_PATTERN_ONE_ROW;
            }
            case 2: {
                return TEXT_PATTERN_TWO_ROWS;
            }
            case 3: {
                return TEXT_PATTERN_THREE_ROWS;
            }
            case 4: {
                return TEXT_PATTERN_FOUR_ROWS;
            }
            case 5: {
                return TEXT_PATTERN_FIVE_ROWS;
            }
            case 6: {
                return TEXT_PATTERN_SIX_ROWS;
            }
        }
        AbstractWidget.logChannel.log(10000000, "LayoutEvolution#getTextPattern no pattern for noOfRows: %1", (long)n);
        return null;
    }

    public static void resetVehicleType() {
        LayoutEvolution.computeVehicleDependentParameters();
    }

    public Bitmap getSDSMask(HWGManager hWGManager) {
        Bitmap bitmap = hWGManager.getBitmap(3, 600, 50);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(0);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.fillRect(0, 0, 450, 50);
        graphics2D.releaseTarget();
        return bitmap;
    }

    public int getMappedFontSize(int n, int n2) {
        int[] nArray;
        if (n2 == 1) {
            nArray = mapFontSizesToPoints;
            if (n >= nArray.length) {
                AbstractWidget.logChannel.log(10000, "LayoutEvolution#getMappedFontSize no mapping for font with pixel-size: %1", (long)n);
                return (int)((float)n * 1.4f);
            }
            if (nArray[n] == 0) {
                nArray[n] = (int)((float)n * 1.4f);
            }
        } else {
            nArray = mapFontSizesToPixels;
            if (n >= nArray.length) {
                AbstractWidget.logChannel.log(10000, "LayoutEvolution#getMappedFontSize no mapping for font with point-size: %1", (long)n);
                return (int)((float)n / 1.4f);
            }
            if (nArray[n] == 0) {
                nArray[n] = (int)((float)n / 1.4f);
            }
        }
        return nArray[n];
    }

    private static void initializeFontMapping() {
        LayoutEvolution.mapFontSizesToPoints[8] = 11;
        LayoutEvolution.mapFontSizesToPoints[11] = 15;
        LayoutEvolution.mapFontSizesToPoints[15] = 20;
        LayoutEvolution.mapFontSizesToPoints[16] = 21;
        LayoutEvolution.mapFontSizesToPoints[19] = 27;
        LayoutEvolution.mapFontSizesToPoints[21] = 29;
        LayoutEvolution.mapFontSizesToPoints[23] = 32;
        LayoutEvolution.mapFontSizesToPoints[60] = 86;
        LayoutEvolution.mapFontSizesToPixels[11] = 8;
        LayoutEvolution.mapFontSizesToPixels[15] = 11;
        LayoutEvolution.mapFontSizesToPixels[20] = 15;
        LayoutEvolution.mapFontSizesToPixels[21] = 16;
        LayoutEvolution.mapFontSizesToPixels[27] = 19;
        LayoutEvolution.mapFontSizesToPixels[29] = 21;
        LayoutEvolution.mapFontSizesToPixels[32] = 23;
        LayoutEvolution.mapFontSizesToPixels[86] = 60;
    }

    static {
        LayoutEvolution.computeVehicleDependentParameters();
        LayoutEvolution.initializeFontMapping();
        LayoutEvolution.initializeStaticCompositeParameters();
        LayoutEvolution.initializeStaticBitmapParameters();
        LayoutEvolution.initializeApplicationInformation();
    }
}

