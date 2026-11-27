/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.WidgetConstants;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;

public class LayoutCombi
implements Layout,
WidgetConstants {
    private static final int MENU_LINE_WIDTH = 505;
    private static final int DISPLAY_WIDTH = 800;
    private static final int DISPLAY_HEIGHT = 480;
    private static final int MENU_CLIPPING_WIDTH = 650;
    private static final int FISHCAN_SUBTITLE_LINE_X_OFFSET = 0;
    private static final int FISHCAN_SUBTITLE_LINE_Y_OFFSET = 59;
    private static final int FISHCAN_SPELLER_SUBTITLE_LINE_X_OFFSET = 0;
    private static final int FISHCAN_SPELLER_SUBTITLE_LINE_Y_OFFSET = 12;
    private static final int ROW_HEIGHT = 40;
    private static final int ROW_OVERALL = 50;
    private static final int ROW_HEIGHT_TOOLTIP = 40;
    private static final int ROW_OVERALL_TOOLTIP = 50;
    private static final int DESCRIPTION_STANDARD = 0;
    private static LineDescription[][] lineDescriptions = null;
    private static final int[][] staticBitmapParameters = new int[3][3];
    private static final int[][] staticCompositeParameters = new int[15][2];

    private static void initializeStaticBitmapParameters() {
        LayoutCombi.staticBitmapParameters[0] = new int[]{3, 22, 22};
        LayoutCombi.staticBitmapParameters[1] = new int[]{3, 22, 22};
        LayoutCombi.staticBitmapParameters[2] = new int[]{3, 85, 1};
    }

    private static void initializeStaticCompositeParameters() {
        LayoutCombi.staticCompositeParameters[8] = new int[]{75, 272};
        LayoutCombi.staticCompositeParameters[9] = new int[]{100, 25};
        LayoutCombi.staticCompositeParameters[13] = new int[]{26, 24};
        LayoutCombi.staticCompositeParameters[12] = new int[]{26, 24};
    }

    public Composite buildStaticCompositeSKNW(HWGManager hWGManager) {
        return hWGManager.getComposite(110, 169);
    }

    public Composite buildStaticCompositeSKNE(HWGManager hWGManager) {
        return hWGManager.getComposite(110, 169);
    }

    public Composite buildStaticCompositeSKSW(HWGManager hWGManager) {
        return hWGManager.getComposite(110, 169);
    }

    public Composite buildStaticCompositeSKSE(HWGManager hWGManager) {
        return hWGManager.getComposite(110, 169);
    }

    public Composite buildStaticCompositeSKNWBIG(HWGManager hWGManager) {
        return hWGManager.getComposite(169, 171);
    }

    public Composite buildStaticCompositeSKNEBIG(HWGManager hWGManager) {
        return hWGManager.getComposite(169, 171);
    }

    public Composite buildStaticCompositeSKSWBIG(HWGManager hWGManager) {
        return hWGManager.getComposite(169, 171);
    }

    public Composite buildStaticCompositeSKSEBIG(HWGManager hWGManager) {
        return hWGManager.getComposite(169, 171);
    }

    public Composite buildStaticCompositeTitleLine(HWGManager hWGManager) {
        return hWGManager.getComposite(390, 47);
    }

    public Composite buildStaticCompositeStatusLine(HWGManager hWGManager) {
        return hWGManager.getComposite(390, 47);
    }

    public Composite buildStaticCompositeFishcanNorth(HWGManager hWGManager) {
        return hWGManager.getComposite(635, 5);
    }

    public Composite buildStaticCompositeFishcanSouth(HWGManager hWGManager) {
        return hWGManager.getComposite(635, 5);
    }

    public Composite buildStaticCompositeFishcanEast(HWGManager hWGManager) {
        return hWGManager.getComposite(50, 370);
    }

    public Composite buildStaticCompositeFishcanWest(HWGManager hWGManager) {
        return hWGManager.getComposite(50, 370);
    }

    public Composite buildStaticCompositeFishcanSubtitle(HWGManager hWGManager) {
        return hWGManager.getComposite(635, 5);
    }

    public Composite buildStaticCompositeFishcanSpeller(HWGManager hWGManager) {
        return hWGManager.getComposite(635, 50);
    }

    public Composite buildStaticComposite(HWGManager hWGManager, int n) {
        try {
            return hWGManager.getComposite(staticCompositeParameters[n][0], staticCompositeParameters[n][1]);
        }
        catch (IllegalArgumentException illegalArgumentException) {
            AbstractWidget.logChannel.log(10000, "LayoutCombi#buildStaticComposite invalid parameters for static composite with id %1. Composite was not created.", (long)n);
            return null;
        }
    }

    public Bitmap buildStaticBitmap(HWGManager hWGManager, int n) {
        try {
            return hWGManager.getBitmap(staticBitmapParameters[n][0], staticBitmapParameters[n][1], staticBitmapParameters[n][2]);
        }
        catch (IllegalArgumentException illegalArgumentException) {
            AbstractWidget.logChannel.log(10000, "LayoutCombi#buildStaticBitmap invalid parameters for static bitmap with id %1. Bitmap was not be created.", (long)n);
            return null;
        }
    }

    public Composite buildMenuLine(HWGManager hWGManager) {
        return hWGManager.getComposite(505, 50);
    }

    public int getRowHeight() {
        return 40;
    }

    public int getRowOverall() {
        return 50;
    }

    public int getRowHeightToolTip() {
        return 40;
    }

    public int getRowOverallToolTip() {
        return 50;
    }

    public LineDescription[] getLineDescription(int n) {
        if (lineDescriptions == null) {
            lineDescriptions = new LineDescription[4][];
        }
        if (lineDescriptions[n] == null) {
            LayoutCombi.buildLineDescription(n);
        }
        return lineDescriptions[n];
    }

    private static void buildLineDescription(int n) {
        LayoutCombi.lineDescriptions[n] = new LineDescription[1];
        LayoutCombi.lineDescriptions[n][0] = new LineDescription();
        LineDescription lineDescription = lineDescriptions[n][0];
        lineDescription.evaluationDirection = 1;
        lineDescription.cellSpaces = new int[]{14};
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
                return 650;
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
        }
        AbstractWidget.logChannel.log(1000000, "LayoutClassic#getDistance type: %1 is not supported by this layout", (long)n);
        return 0;
    }

    public int getMenuLineWidth() {
        return 505;
    }

    public int[] getTextPattern(int n) {
        switch (n) {
            case 2: {
                return null;
            }
            case 3: {
                return null;
            }
            case 4: {
                return null;
            }
            case 5: {
                return null;
            }
            case 6: {
                return null;
            }
        }
        AbstractWidget.logChannel.log(10000000, "LayoutClassic#getTextPattern no pattern for noOfRows: %1", (long)n);
        return null;
    }

    public Bitmap getSDSMask(HWGManager hWGManager) {
        return null;
    }

    public int getMappedFontSize(int n, int n2) {
        return 10;
    }

    static {
        LayoutCombi.initializeStaticCompositeParameters();
        LayoutCombi.initializeStaticBitmapParameters();
    }
}

