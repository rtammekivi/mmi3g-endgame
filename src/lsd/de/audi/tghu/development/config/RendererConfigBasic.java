/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.config;

import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.development.manager.ResMan;
import de.audi.tghu.hmi.view.FontLoader;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Font;

public final class RendererConfigBasic
implements RendererConfigIFC {
    private static RendererConfigBasic rendererConfig = null;
    private Path pShape;
    private Path pFrame;
    private Path pCheck;
    private float[] cursorPoly;
    public final int LAYERDEF_MENU_LEFT;
    public final int LAYERDEF_MENU_TOP;
    public final int LAYERDEF_MENU_WIDTH;
    public final int LAYERDEF_MENU_HEIGHT;
    public final int LAYERDEF_TITLE_LEFT;
    public final int LAYERDEF_TITLE_TOP;
    public final int LAYERDEF_TITLE_WIDTH;
    public final int LAYERDEF_TITLE_HEIGHT;
    public final int LAYERDEF_BORDER_LEFT;
    public final int LAYERDEF_BORDER_TOP;
    public final int LAYERDEF_BORDER_WIDTH;
    public final int LAYERDEF_BORDER_HEIGHT;
    public final int LAYERDEF_CONTENT_LEFT;
    public final int LAYERDEF_CONTENT_TOP;
    public final int LAYERDEF_CONTENT_WIDTH;
    public final int LAYERDEF_CONTENT_HEIGHT;
    public final int LAYERDEF_POPUP_LEFT;
    public final int LAYERDEF_POPUP_TOP;
    public final int LAYERDEF_POPUP_WIDTH;
    public final int LAYERDEF_POPUP_HEIGHT;
    public final int LAYERDEF_SPELLER_LEFT;
    public final int LAYERDEF_SPELLER_TOP;
    public final int LAYERDEF_SPELLER_WIDTH;
    public final int LAYERDEF_SPELLER_HEIGHT;
    public final int MENU_FRAME_LEFT;
    public final int MENU_FRAME_TOP;
    public final int MENU_FRAME_WIDTH;
    public final int MENU_FRAME_HEIGHT;
    public final int MENU_FRAME_TITLE;
    public final int POPUP_FRAME_LEFT;
    public final int POPUP_FRAME_TOP;
    public final int POPUP_FRAME_WIDTH;
    public final int POPUP_FRAME_HEIGHT;
    public final int POPUP_FRAME_TITLE;
    public final int CURSOR_X;
    public final int CURSOR_TOP;
    public final int CURSOR_WIDTH;
    public final int CURSOR_HEIGHT;
    public final int SCROLL_ARROW_X;
    public final int SCROLL_ARROW_UP_Y;
    public final int SCROLL_ARROW_DOWN_Y;
    public final int SCROLL_ARROW_WIDTH;
    public final int SCROLL_ARROW_HEIGHT;
    public final int LINE_HEIGHT;
    public final int ROWS_PER_SCREEN;
    public final int FONT_SIZE;
    public final int COLOR_TRANSPARENT;
    public final int COLOR_BLACK;
    public final int COLOR_WHITE;
    public final int COLOR_LIGHT_GREEN;
    public final int COLOR_DARK_GREEN;
    public final int COLOR_LIGHT_GRAY;
    public final int COLOR_MID_GRAY;
    public final int COLOR_DARK_GRAY;
    public final int SLIDER_LEFT;
    public final int SLIDER_BAR_WIDTH;
    public final int SLIDER_BAR_HEIGHT;
    public final int SLIDER_HANDLE_HEIGHT;
    public final int SLIDER_HANDLE_WIDTH;
    public final int SLIDER_VALUE_LEFT;
    public final int LINK_LEFT;
    public final int CHOICE_LEFT;
    public final int KEYVALUE_LEFT;
    public final int TABLE_LEFT;
    public final int TABLE_VERT_LEFT;
    public final int TABLE_COL_SPACE;
    public final int SPELLER_INPUT_LEFT;
    public final int SPELLER_INPUT_WIDTH;
    public final int SPELLER_INPUT_TOP;
    public final int SPELLER_INPUT_HEIGHT;
    public final int BUTTON_BOX_WADDER;
    public final int BUTTON_BOX_HSUB;
    public final int BUTTON_BOX_WSTROKE;
    public final int BUTTON_BOX_ROUNDING;
    public final SolidPaint pntBlack;
    public final SolidPaint pntWhite;
    public final SolidPaint pntLightGreen;
    public final SolidPaint pntDarkGreen;
    public final SolidPaint pntLightGray;
    public final SolidPaint pntMidGray;
    public final SolidPaint pntDarkGray;

    public static RendererConfigBasic getInstance() {
        if (rendererConfig == null) {
            rendererConfig = new RendererConfigBasic();
        }
        return rendererConfig;
    }

    private RendererConfigBasic() {
        this.LAYERDEF_MENU_LEFT = 0;
        this.LAYERDEF_MENU_TOP = 0;
        this.LAYERDEF_MENU_WIDTH = 400;
        this.LAYERDEF_MENU_HEIGHT = 240;
        this.LAYERDEF_TITLE_LEFT = 10;
        this.LAYERDEF_TITLE_TOP = -5;
        this.LAYERDEF_TITLE_WIDTH = 380;
        this.LAYERDEF_TITLE_HEIGHT = 30;
        this.LAYERDEF_BORDER_LEFT = 10;
        this.LAYERDEF_BORDER_TOP = 30;
        this.LAYERDEF_BORDER_WIDTH = 12;
        this.LAYERDEF_BORDER_HEIGHT = 200;
        this.LAYERDEF_CONTENT_LEFT = 30;
        this.LAYERDEF_CONTENT_TOP = 40;
        this.LAYERDEF_CONTENT_WIDTH = 360;
        this.LAYERDEF_CONTENT_HEIGHT = 180;
        this.LAYERDEF_POPUP_LEFT = 75;
        this.LAYERDEF_POPUP_TOP = 70;
        this.LAYERDEF_POPUP_WIDTH = 250;
        this.LAYERDEF_POPUP_HEIGHT = 100;
        this.LAYERDEF_SPELLER_LEFT = 75;
        this.LAYERDEF_SPELLER_TOP = 70;
        this.LAYERDEF_SPELLER_WIDTH = 250;
        this.LAYERDEF_SPELLER_HEIGHT = 100;
        this.MENU_FRAME_LEFT = 5;
        this.MENU_FRAME_TOP = 5;
        this.MENU_FRAME_WIDTH = 390;
        this.MENU_FRAME_HEIGHT = 230;
        this.MENU_FRAME_TITLE = 25;
        this.POPUP_FRAME_LEFT = 5;
        this.POPUP_FRAME_TOP = 5;
        this.POPUP_FRAME_WIDTH = 240;
        this.POPUP_FRAME_HEIGHT = 90;
        this.POPUP_FRAME_TITLE = 25;
        this.CURSOR_X = 1;
        this.CURSOR_TOP = 12;
        this.CURSOR_WIDTH = 10;
        this.CURSOR_HEIGHT = 10;
        this.SCROLL_ARROW_X = 0;
        this.SCROLL_ARROW_UP_Y = 0;
        this.SCROLL_ARROW_DOWN_Y = 195;
        this.SCROLL_ARROW_WIDTH = 10;
        this.SCROLL_ARROW_HEIGHT = 5;
        this.LINE_HEIGHT = 15;
        this.ROWS_PER_SCREEN = 12;
        this.FONT_SIZE = 10;
        this.COLOR_TRANSPARENT = 0;
        this.COLOR_BLACK = -16777216;
        this.COLOR_WHITE = -1;
        this.COLOR_LIGHT_GREEN = -16711936;
        this.COLOR_DARK_GREEN = -16748800;
        this.COLOR_LIGHT_GRAY = -4144960;
        this.COLOR_MID_GRAY = -8355712;
        this.COLOR_DARK_GRAY = -14671840;
        this.SLIDER_LEFT = 175;
        this.SLIDER_BAR_WIDTH = 100;
        this.SLIDER_BAR_HEIGHT = 2;
        this.SLIDER_HANDLE_HEIGHT = 10;
        this.SLIDER_HANDLE_WIDTH = 5;
        this.SLIDER_VALUE_LEFT = 285;
        this.LINK_LEFT = 175;
        this.CHOICE_LEFT = 175;
        this.KEYVALUE_LEFT = 175;
        this.TABLE_LEFT = 25;
        this.TABLE_VERT_LEFT = 175;
        this.TABLE_COL_SPACE = 2;
        this.SPELLER_INPUT_LEFT = 7;
        this.SPELLER_INPUT_WIDTH = 235;
        this.SPELLER_INPUT_TOP = 60;
        this.SPELLER_INPUT_HEIGHT = 12;
        this.BUTTON_BOX_WADDER = 2;
        this.BUTTON_BOX_HSUB = 1;
        this.BUTTON_BOX_WSTROKE = 1;
        this.BUTTON_BOX_ROUNDING = 4;
        this.pShape = new Path(5, 5);
        this.pShape.appendLine(1.0f, 1.0f, 10.0f, 5.0f);
        this.pShape.appendLine(10.0f, 5.0f, 1.0f, 10.0f);
        this.pShape.appendLine(1.0f, 10.0f, 1.0f, 1.0f);
        this.cursorPoly = new float[]{0.0f, 0.0f, 9.0f, 4.0f, 0.0f, 8.0f, 2.0f, 4.0f};
        this.pFrame = new Path(5, 5);
        this.pFrame.appendRectangle(0.0f, 0.0f, 10.0f, 10.0f);
        this.pCheck = new Path(5, 5);
        this.pCheck.appendRectangle(2.0f, 2.0f, 6.0f, 6.0f);
        this.pntBlack = new SolidPaint(-16777216);
        this.pntWhite = new SolidPaint(-1);
        this.pntLightGreen = new SolidPaint(-16711936);
        this.pntDarkGreen = new SolidPaint(-16748800);
        this.pntLightGray = new SolidPaint(-4144960);
        this.pntMidGray = new SolidPaint(-8355712);
        this.pntDarkGray = new SolidPaint(-14671840);
    }

    public Font getFont() {
        Font font = ResMan.getInstance().getTerminal().getFontLoader().getATIPFont(FontLoader.STANDARD_FONT_PLAIN, 0, rendererConfig.getFONT_SIZE()).getFont();
        return font;
    }

    public Path getLinkSymbol() {
        return this.pShape;
    }

    public float[] getCursorPoly() {
        return this.cursorPoly;
    }

    public Path getPFrame() {
        return this.pFrame;
    }

    public Path getPCheck() {
        return this.pCheck;
    }

    public int getBUTTON_BOX_HSUB() {
        return 1;
    }

    public int getBUTTON_BOX_ROUNDING() {
        return 4;
    }

    public int getBUTTON_BOX_WADDER() {
        return 2;
    }

    public int getBUTTON_BOX_WSTROKE() {
        return 1;
    }

    public int getCHOICE_LEFT() {
        return 175;
    }

    public int getCOLOR_BLACK() {
        return -16777216;
    }

    public int getCOLOR_DARK_GRAY() {
        return -14671840;
    }

    public int getCOLOR_DARK_GREEN() {
        return -16748800;
    }

    public int getCOLOR_LIGHT_GRAY() {
        return -4144960;
    }

    public int getCOLOR_LIGHT_GREEN() {
        return -16711936;
    }

    public int getCOLOR_MID_GRAY() {
        return -8355712;
    }

    public int getCOLOR_TRANSPARENT() {
        return 0;
    }

    public int getCOLOR_WHITE() {
        return -1;
    }

    public int getCURSOR_HEIGHT() {
        return 10;
    }

    public int getCURSOR_TOP() {
        return 12;
    }

    public int getCURSOR_WIDTH() {
        return 10;
    }

    public int getCURSOR_X() {
        return 1;
    }

    public int getFONT_SIZE() {
        return 10;
    }

    public int getKEYVALUE_LEFT() {
        return 175;
    }

    public int getLAYERDEF_BORDER_HEIGHT() {
        return 200;
    }

    public int getLAYERDEF_BORDER_LEFT() {
        return 10;
    }

    public int getLAYERDEF_BORDER_TOP() {
        return 30;
    }

    public int getLAYERDEF_BORDER_WIDTH() {
        return 12;
    }

    public int getLAYERDEF_CONTENT_HEIGHT() {
        return 180;
    }

    public int getLAYERDEF_CONTENT_LEFT() {
        return 30;
    }

    public int getLAYERDEF_CONTENT_TOP() {
        return 40;
    }

    public int getLAYERDEF_CONTENT_WIDTH() {
        return 360;
    }

    public int getLAYERDEF_MENU_HEIGHT() {
        return 240;
    }

    public int getLAYERDEF_MENU_LEFT() {
        return 0;
    }

    public int getLAYERDEF_MENU_TOP() {
        return 0;
    }

    public int getLAYERDEF_MENU_WIDTH() {
        return 400;
    }

    public int getLAYERDEF_POPUP_HEIGHT() {
        return 100;
    }

    public int getLAYERDEF_POPUP_LEFT() {
        return 75;
    }

    public int getLAYERDEF_POPUP_TOP() {
        return 70;
    }

    public int getLAYERDEF_POPUP_WIDTH() {
        return 250;
    }

    public int getLAYERDEF_SPELLER_HEIGHT() {
        return 100;
    }

    public int getLAYERDEF_SPELLER_LEFT() {
        return 75;
    }

    public int getLAYERDEF_SPELLER_TOP() {
        return 70;
    }

    public int getLAYERDEF_SPELLER_WIDTH() {
        return 250;
    }

    public int getLAYERDEF_TITLE_HEIGHT() {
        return 30;
    }

    public int getLAYERDEF_TITLE_LEFT() {
        return 10;
    }

    public int getLAYERDEF_TITLE_TOP() {
        return -5;
    }

    public int getLAYERDEF_TITLE_WIDTH() {
        return 380;
    }

    public int getLINE_HEIGHT() {
        return 15;
    }

    public int getLINK_LEFT() {
        return 175;
    }

    public int getMENU_FRAME_HEIGHT() {
        return 230;
    }

    public int getMENU_FRAME_LEFT() {
        return 5;
    }

    public int getMENU_FRAME_TITLE() {
        return 25;
    }

    public int getMENU_FRAME_TOP() {
        return 5;
    }

    public int getMENU_FRAME_WIDTH() {
        return 390;
    }

    public SolidPaint getPntBlack() {
        return this.pntBlack;
    }

    public SolidPaint getPntDarkGray() {
        return this.pntDarkGray;
    }

    public SolidPaint getPntDarkGreen() {
        return this.pntDarkGreen;
    }

    public SolidPaint getPntLightGray() {
        return this.pntLightGray;
    }

    public SolidPaint getPntLightGreen() {
        return this.pntLightGreen;
    }

    public SolidPaint getPntMidGray() {
        return this.pntMidGray;
    }

    public SolidPaint getPntWhite() {
        return this.pntWhite;
    }

    public int getPOPUP_FRAME_HEIGHT() {
        return 90;
    }

    public int getPOPUP_FRAME_LEFT() {
        return 5;
    }

    public int getPOPUP_FRAME_TITLE() {
        return 25;
    }

    public int getPOPUP_FRAME_TOP() {
        return 5;
    }

    public int getPOPUP_FRAME_WIDTH() {
        return 240;
    }

    public int getROWS_PER_SCREEN() {
        return 12;
    }

    public int getSCROLL_ARROW_DOWN_Y() {
        return 195;
    }

    public int getSCROLL_ARROW_HEIGHT() {
        return 5;
    }

    public int getSCROLL_ARROW_UP_Y() {
        return 0;
    }

    public int getSCROLL_ARROW_WIDTH() {
        return 10;
    }

    public int getSCROLL_ARROW_X() {
        return 0;
    }

    public int getSLIDER_BAR_HEIGHT() {
        return 2;
    }

    public int getSLIDER_BAR_WIDTH() {
        return 100;
    }

    public int getSLIDER_HANDLE_HEIGHT() {
        return 10;
    }

    public int getSLIDER_HANDLE_WIDTH() {
        return 5;
    }

    public int getSLIDER_LEFT() {
        return 175;
    }

    public int getSLIDER_VALUE_LEFT() {
        return 285;
    }

    public int getSPELLER_INPUT_HEIGHT() {
        return 12;
    }

    public int getSPELLER_INPUT_LEFT() {
        return 7;
    }

    public int getSPELLER_INPUT_TOP() {
        return 60;
    }

    public int getSPELLER_INPUT_WIDTH() {
        return 235;
    }

    public int getTABLE_COL_SPACE() {
        return 2;
    }

    public int getTABLE_LEFT() {
        return 25;
    }

    public int getTABLE_VERT_LEFT() {
        return 175;
    }

    public Path getPShape() {
        return this.pShape;
    }
}

