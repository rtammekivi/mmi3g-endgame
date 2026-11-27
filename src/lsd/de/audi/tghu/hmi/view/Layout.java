/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.LineDescription;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;

public interface Layout {
    public static final int TEXT_EXPORT_NO_DESIRED_VALUE = -1;
    public static final int MAP_FONT_SIZE_POINTS_TO_PIXELS = 0;
    public static final int MAP_FONT_SIZE_PIXELS_TO_POINTS = 1;
    public static final int LINE_DESCRIPTION_SUBMENU = 0;
    public static final int LINE_DESCRIPTION_CHECK_BOX = 1;
    public static final int LINE_DESCRIPTION_COMBO_BOX = 2;
    public static final int LINE_DESCRIPTION_ROTARY_ACTION = 3;
    public static final int LINE_DESCRIPTION_MAX = 4;
    public static final int DISTANCE_DISPLAY_WIDTH = 1;
    public static final int DISTANCE_DISPLAY_HEIGHT = 2;
    public static final int DISTANCE_MENU_CLIPPING_WIDTH = 3;
    public static final int DISTANCE_SK_NW_LAMP_X = 4;
    public static final int DISTANCE_SK_NW_LAMP_Y = 5;
    public static final int DISTANCE_SK_NE_LAMP_X = 6;
    public static final int DISTANCE_SK_NE_LAMP_Y = 7;
    public static final int DISTANCE_SK_SW_LAMP_X = 8;
    public static final int DISTANCE_SK_SW_LAMP_Y = 9;
    public static final int DISTANCE_SK_SE_LAMP_X = 10;
    public static final int DISTANCE_SK_SE_LAMP_Y = 11;
    public static final int DISTANCE_FISHCAN_SUBTITLE_LINE_X = 12;
    public static final int DISTANCE_FISHCAN_SUBTITLE_LINE_Y = 13;
    public static final int DISTANCE_FISHCAN_SPELLER_SUBTITLE_LINE_X = 14;
    public static final int DISTANCE_FISHCAN_SPELLER_SUBTITLE_LINE_Y = 15;
    public static final int DISTANCE_BITMAP_OFFSET_VEHICLE_TYPE = 16;
    public static final int DISTANCE_SK_TEL_Y_OFFSET = 17;
    public static final int DISTANCE_TOOLTIP_DISTANCE_TO_BORDER_H = 18;
    public static final int DISTANCE_TOOLTIP_DISTANCE_TO_BORDER_V = 19;
    public static final int DISTANCE_FONT_SIZE_ROADICON = 20;
    public static final int DISTANCE_TOOLTIP_BOTTOM_LINE_Y = 21;
    public static final int DISTANCE_SDS_SYMBOL_WIDTH = 22;
    public static final int DISTANCE_SDS_SYMBOL_Y_OFFSET = 23;
    public static final int DISTANCE_TOOLTIP_OFFSET_TOP_LINE_Y = 24;
    public static final int DISTANCE_MOVE_CURSOR_X_OFFSET = 25;
    public static final int DISTANCE_TEXT_EXPORT_MAX_MENU_ITEM_WIDTH = 26;
    public static final int DISTANCE_TEXT_EXPORT_CURSOR_BAR_WIDTH = 27;
    public static final int DISTANCE_TEXT_EXPORT_TEXT_GAP = 28;
    public static final int DISTANCE_TEXT_EXPORT_INNER_COMBOBOX_GAP = 29;
    public static final int DISTANCE_TEXT_EXPORT_FAKE_VALUE = 30;
    public static final int DISTANCE_TEXT_EXPORT_ARROW_WIDTH_COMBOBOX = 31;
    public static final int DISTANCE_TEXT_EXPORT_CHECKBOX_WIDTH = 32;
    public static final int DISTANCE_TEXT_EXPORT_ROTARY_ACTION_WIDTH = 33;
    public static final int DISTANCE_TEXT_EXPORT_ARROW_WIDTH_SUBMENU = 34;
    public static final int DISTANCE_TEXT_EXPORT_INNER_TEXTFIELD_GAP = 35;
    public static final int DISTANCE_TEXT_EXPORT_MAX_DATE_WIDTH = 36;
    public static final int DISTANCE_POPIN_DELTA_TURNOVER = 37;

    public Composite buildStaticCompositeTitleLine(HWGManager var1);

    public Composite buildStaticCompositeStatusLine(HWGManager var1);

    public Composite buildStaticCompositeFishcanNorth(HWGManager var1);

    public Composite buildStaticCompositeFishcanSouth(HWGManager var1);

    public Composite buildStaticCompositeFishcanEast(HWGManager var1);

    public Composite buildStaticCompositeFishcanWest(HWGManager var1);

    public Composite buildStaticCompositeFishcanSubtitle(HWGManager var1);

    public Composite buildStaticCompositeFishcanSpeller(HWGManager var1);

    public Composite buildStaticComposite(HWGManager var1, int var2);

    public Bitmap buildStaticBitmap(HWGManager var1, int var2);

    public Composite buildMenuLine(HWGManager var1);

    public Bitmap getSDSMask(HWGManager var1);

    public int getRowHeight();

    public int getRowOverall();

    public int getRowHeightToolTip();

    public int getRowOverallToolTip();

    public int getMenuLineWidth();

    public LineDescription[] getLineDescription(int var1);

    public int getDistance(int var1);

    public int[] getTextPattern(int var1);

    public int getMappedFontSize(int var1, int var2);
}

