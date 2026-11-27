/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution.asia;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.ListWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.asia.ISpellerCharacterSetJapan;
import de.audi.tghu.hmi.view.asia.ISpellerControlSetJapan;
import de.audi.tghu.hmi.view.asia.ISpellerRendererJapan;
import de.audi.tghu.hmi.view.evolution.asia.SpellerCharacterSetJapanEvolution;
import de.audi.tghu.hmi.view.evolution.asia.SpellerControlSetJapanEvolution;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.a2dg.Paint;

public class SpellerRendererJapanEvolution
extends AbstractWidget
implements ISpellerRendererJapan,
AnimationListener {
    public static final int BITMAP_BACKGROUND = 0;
    public static final int BITMAP_TEXTFIELD = 1;
    public static final int BITMAP_MATCH_COUNT = 2;
    public static final int BITMAP_ARROW_LEFT = 3;
    public static final int BITMAP_ARROW_RIGHT = 4;
    public static final int BITMAP_SHIFT = 5;
    public static final int BITMAP_KATAKANA_TOGGLE = 6;
    public static final int BITMAP_LIST_OK = 7;
    public static final int BITMAP_CHARSET_TOGGLE = 8;
    public static final int BITMAP_SPACE = 9;
    public static final int BITMAP_DELETE = 10;
    public static final int BITMAP_KANJI_CONV = 11;
    public static final int BITMAP_ARROW_LEFT_CENTER = 12;
    public static final int BITMAP_ARROW_RIGHT_CENTER = 13;
    public static final int BITMAP_SHIFT_CENTER = 14;
    public static final int BITMAP_SPACE_CENTER = 15;
    public static final int BITMAP_DEL_CENTER = 16;
    public static final int BITMAP_LIST_FRAME = 17;
    public static final int BITMAP_SUBCHARACTER_BACKGROUND = 18;
    public static final int BITMAP_SUBCHARACTER_CURSOR = 19;
    public static final int BITMAP_SUBTITLE_SPELLER = 20;
    public static final int BITMAP_SUBTITLE = 21;
    protected static final int COMPOSITE_BACKGROUND = 0;
    protected static final int COMPOSITE_SPELLER_BACKGROUND = 1;
    protected static final int COMPOSITE_IMAGE = 2;
    protected static final int COMPOSITE_IMAGE_CENTER = 3;
    protected static final int COMPOSITE_ARROW = 4;
    protected static final int COMPOSITE_CHARACTERS = 5;
    protected static final int COMPOSITE_CONTROL = 6;
    private static final int COMPOSITE_TEXTFIELD = 7;
    private static final int COMPOSITE_MATCH_COUNT = 8;
    private static final int COMPOSITE_LIST_FRAME = 9;
    protected static final int COMPOSITE_SUBCHARACTERS = 10;
    protected static final int COMPOSITE_SUBCHAR_CURSOR = 11;
    private static final int COMPOSITE_SUBTITLE_CONTENT = 12;
    private static final int COMPOSITE_CONVERSIONGROUP_LINE = 13;
    private static final int COMPOSITE_SUBTITLE_LINE = 14;
    private static final int COMPOSITE_COUNT = 15;
    private static final int TEXTFIELD_MAX_LENGTH = 128;
    private static final char PASSWORD_CHAR = '*';
    private static final int CENTER_X_OFFSET = 175;
    private static final int CENTER_Y_OFFSET = 167;
    private static final int COMPOSITE_BACKGROUND_X = 70;
    private static final int COMPOSITE_BACKGROUND_Y = 62;
    private static final int COMPOSITE_BACKGROUND_WIDTH = 210;
    private static final int TEXTFIELD_X = 335;
    private static final int TEXTFIELD_Y = 67;
    private static final int TEXTFIELD_SUBCHARS_Y = 107;
    public static final int TEXTFIELD_TEXT_ELEMENT_Y = 33;
    private static final int TEXTFIELD_WIDTH = 360;
    public static final int TEXTFIELD_HEIGHT = 47;
    private static final int TEXTFIELD_CURSOR_WIDTH = 18;
    private static final int TEXT_X_OFFSET = 8;
    private static final int CONVERSION_GROUP_LINE_Y = 36;
    private static final int BITMAP_LIST_FRAME_X = 254;
    private static final int BITMAP_LIST_FRAME_Y = 157;
    private static final int COMPOSITE_CONTROL_SET_X = 92;
    private static final int COMPOSITE_CONTROL_SET_Y = 292;
    private static final int COMPOSITE_CONTROL_SET_WIDTH = 250;
    private static final int COMPOSITE_CONTROL_SET_HEIGHT = 50;
    protected static final int COMPOSITE_CHARACTER_SET_WIDTH = 350;
    protected static final int COMPOSITE_CHARACTER_SET_HEIGHT = 300;
    protected static final int COMPOSITE_SUBCHARS_X = 335;
    protected static final int COMPOSITE_SUBCHARS_Y = 55;
    protected static final int COMPOSITE_SUBCHARS_WIDTH = 350;
    protected static final int COMPOSITE_SUBCHARS_HEIGHT = 47;
    protected static final int COMPOSITE_CENTER_MAGNIFIER_WIDTH = 160;
    protected static final int COMPOSITE_CENTER_MAGNIFIER_HEIGHT = 100;
    private int camouflageMode = -1;
    private static final int MATCH_COUNT_X = 650;
    private static final int MATCH_COUNT_Y = 385;
    private static final int MATCH_COUNT_WIDTH = 160;
    private static final int MATCH_COUNT_HEIGHT = 30;
    protected SpellerCharacterSetJapanEvolution characterSet = null;
    protected SpellerControlSetJapanEvolution controlSet = null;
    protected int textFieldCursorPosition = 0;
    protected char[] textfieldBuffer = new char[128];
    private String enteredChars = "";
    private StringBuffer shownChars = new StringBuffer();
    private String shownString = null;
    private int paintStartIndex = 0;
    private String possibleCompletion = null;
    private int groupLength = 0;
    private char separatorChar = (char)32;
    private int circlePosition = 0;
    private static float[] cursorPoly;
    private static Path cursorPath;
    private static final SolidPaint CURSOR_FILL;
    private static Path spellerWayCircle;
    private static Path spellerHeadWayCircle;
    private static float[] pointOnPath;
    protected float radius = 105.0f;
    protected int centerX = 225;
    protected int centerY = 242;
    private static Path arrowPath;
    private static float[] arrowPoly;
    private Bitmap arrowTexture = null;
    private int[] subtitleLineRenderParams = new int[]{100, 119, 600, 49, 72};
    private Bitmap textfieldCursorTexture = null;
    private TextElement textfieldTextElement = null;
    private TextElement completionTextElement = null;
    private int matchCount = 0;
    private TextElement matchCountTextElement = null;
    private Animation rotaryAnimation;
    private boolean isAnimating = false;
    private float angle = 0.0f;
    private ListWidget previewList = null;
    protected ISpellerController spellerController = null;
    private boolean matchCountVisible = false;
    private int[] submitTextIds = null;
    private boolean showList = false;
    private int subelementPosition = -1;
    private boolean showSubChars = true;
    private int spellerMode = 0;
    private AbstractWidget subtitleWidget = null;
    private boolean spellerModeRendered = false;
    private LabelWidget usageInformationLabel = null;
    private boolean usageInformationShown = false;
    private static final int CONVERSION_TEXT_ELEMENT_X = 120;
    private TextElement conversionTextElement = null;
    private int conversionStartIndex = 0;
    private int conversionEndIndex = 0;
    private String conversionGroupString = "";
    private Bitmap conversionAreaLineTexture = null;

    public SpellerRendererJapanEvolution() {
    }

    public SpellerRendererJapanEvolution(int n, int n2, int n3, int n4) {
        this.setBounds(n, n2, n3, n4);
        this.centerX = n + 175;
        this.centerY = n2 + 167;
    }

    public boolean getShowSubChars() {
        return this.showSubChars;
    }

    public void setShowSubChars(boolean bl) {
        this.showSubChars = bl;
    }

    protected int getCompositeCount() {
        return 15;
    }

    protected Composite getComposite(int n) {
        return this.composites[n];
    }

    public int getCenterX() {
        return this.centerX;
    }

    public int getCenterY() {
        return this.centerY;
    }

    public float getRadius() {
        return this.radius;
    }

    public Font getCurrentFont(int n) {
        if (this.fonts != null) {
            if (n < this.fonts.length) {
                return this.fonts[n];
            }
            ISpellerController.spellerLogCh.log(10000, "SpellerRendererJapanEvolution#getCurrentFont no font available for fontSize: %1", (long)n);
            return this.fonts[0];
        }
        ISpellerController.spellerLogCh.log(10000, "SpellerRendererJapanEvolution#getCurrentFont no fonts set");
        return null;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.centerX = 175;
        this.centerY = 167;
        this.radius = 105.0f;
        this.initializePaths();
        this.usageInformationShown = false;
        if (this.multicolorBitmaps != null) {
            final int colorScheme = hMITerminalImpl.getRedrawContext().getColorScheme();
            if (this.multicolorBitmaps.length > colorScheme) {
                this.bitmapIndices = this.multicolorBitmaps[colorScheme];
            }
        }
        this.conversionStartIndex = this.conversionEndIndex = 0;
        HWGManager hWGManager = hMITerminalImpl.getHWGManager();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getComposite(this.width, this.height);
            hWGManager.addDrawable(this.composites[0], 61);
            this.composites[0].setPosition(this.x, this.y);
        }
        if (this.composites[1] == null) {
            this.composites[1] = hWGManager.getComposite(this.width, this.height);
            this.composites[0].addDrawable(this.composites[1], 61);
        }
        if (this.composites[5] == null) {
            this.composites[5] = hWGManager.getComposite(350, 300);
            this.composites[1].addDrawable(this.composites[5], 60);
        }
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.previewList != null) {
            this.previewList.setVisibleRowsPerPage(3);
            this.previewList.connected(hMITerminalImpl, abstractScreenFactory, bl);
            this.previewList.setInvalid(true);
        }
        this.spellerModeRendered = false;
        this.setCompositesDirty(true);
    }

    public void disconnecting() {
        if (this.rotaryAnimation != null && this.rotaryAnimation.isAnimating()) {
            this.rotaryAnimation.stopAnimation();
            this.terminal.getAnimationController().releaseAnimation(this.rotaryAnimation);
            this.rotaryAnimation = null;
            this.isAnimating = false;
        }
        if (this.previewList != null) {
            this.previewList.disconnecting();
        }
        this.freeComposites();
        this.characterSet.uninitialize();
        this.controlSet.uninitialize();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.arrowTexture != null) {
            hWGManager.destroyDrawable(this.arrowTexture);
            this.arrowTexture = null;
        }
        if (this.textfieldTextElement != null) {
            hWGManager.destroyDrawable(this.textfieldTextElement);
            this.textfieldTextElement = null;
        }
        if (this.completionTextElement != null) {
            hWGManager.destroyDrawable(this.completionTextElement);
            this.completionTextElement = null;
        }
        if (this.textfieldCursorTexture != null) {
            hWGManager.destroyDrawable(this.textfieldCursorTexture);
            this.textfieldCursorTexture = null;
        }
        if (this.matchCountTextElement != null) {
            hWGManager.destroyDrawable(this.matchCountTextElement);
            this.matchCountTextElement = null;
        }
        if (this.conversionTextElement != null) {
            hWGManager.destroyDrawable(this.conversionTextElement);
            this.conversionTextElement = null;
        }
        if (this.conversionAreaLineTexture != null) {
            hWGManager.destroyDrawable(this.conversionAreaLineTexture);
            this.conversionAreaLineTexture = null;
        }
    }

    private void initializePaths() {
        byte[] byArray;
        if (arrowPath == null || arrowPoly == null) {
            arrowPath = new Path(5, 8);
            byArray = new byte[]{2, 4, 4, 4, 0};
            arrowPoly = new float[8];
            arrowPath.append(byArray, arrowPoly);
        }
        if (cursorPath == null || cursorPoly == null) {
            cursorPath = new Path(5, 5);
            byArray = new byte[]{2, 6, 8, 6, 0};
            cursorPoly = new float[]{4.0f, 6.0f, 18.0f, 42.0f, 4.0f};
            cursorPath.append(byArray, cursorPoly);
        }
        if (spellerWayCircle == null) {
            spellerWayCircle = new Path(6, 26);
            spellerHeadWayCircle = new Path(6, 26);
            byArray = new byte[]{2, 12, 12, 12, 12, 0};
            float[] fArray = new float[]{210.0f, 105.0f, 210.0f, 163.225f, 163.225f, 210.0f, 105.0f, 210.0f, 47.325f, 209.0f, 1.0f, 162.448f, 1.0f, 105.0f, 1.0f, 48.052f, 48.052f, 1.0f, 105.0f, 1.0f, 162.448f, 1.0f, 209.0f, 47.552f, 210.0f, 105.0f};
            float[] fArray2 = new float[]{246.0f, 123.0f, 246.0f, 190.943f, 190.943f, 246.0f, 123.0f, 246.0f, 55.057f, 246.0f, 1.0f, 190.943f, 1.0f, 123.0f, 1.0f, 55.057f, 55.057f, 1.0f, 123.0f, 1.0f, 190.943f, 1.0f, 246.0f, 55.057f, 246.0f, 123.0f};
            spellerWayCircle.append(byArray, fArray);
            spellerHeadWayCircle.append(byArray, fArray2);
            pointOnPath = new float[2];
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.textfieldTextElement == null) {
            this.textfieldTextElement = this.terminal.getHWGManager().getTextElement(this.fonts[3], "", -1);
            this.textfieldTextElement.setPosition(8, 33);
        }
        switch (this.spellerMode) {
            case 0: {
                this.renderModeSpeller(redrawContext);
                break;
            }
            case 1: {
                this.renderModeKanjiConv(redrawContext);
                break;
            }
            default:
        }
    }

    private void renderModeSpeller(RedrawContext redrawContext) {
        if (!this.spellerModeRendered) {
            this.setCompositesDirty(true);
        }
        this.composites[0].setOpacity(this.opacity);
        if (this.compositeDirty[14]) {
            this.initializeSubtitleLine(redrawContext);
            this.composites[14].addDrawable(this.getBitmap(20), 20);
            this.composites[14].setPosition(this.subtitleLineRenderParams[0], this.subtitleLineRenderParams[4]);
        }
        if (this.compositeDirty[2]) {
            if (this.composites[2] == null) {
                Bitmap bitmap = this.getBitmap(0);
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[2] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
                this.composites[1].addDrawable(this.composites[2], 61);
                this.composites[2].addDrawable(bitmap, 0);
            }
            this.composites[2].setPosition(70, 62);
        }
        if (this.compositeDirty[4]) {
            this.renderArrow();
        }
        if (this.controlSet != null && this.characterSet != null) {
            if (this.compositeDirty[3]) {
                if (this.composites[3] == null) {
                    HWGManager hWGManager = this.terminal.getHWGManager();
                    this.composites[3] = hWGManager.getComposite(160, 100);
                    this.composites[1].addDrawable(this.composites[3], 59);
                    this.composites[3].setPosition(95, 117);
                }
                this.composites[3].clearDrawables();
                this.renderCenterSymbol(redrawContext);
            }
            if (this.compositeDirty[5]) {
                if (this.composites[5] == null) {
                    HWGManager hWGManager2 = this.terminal.getHWGManager();
                    this.composites[5] = hWGManager2.getComposite(350, 300);
                    this.composites[1].addDrawable(this.composites[5], 60);
                }
                this.characterSet.render(redrawContext);
            }
            if (this.showSubChars && this.compositeDirty[10]) {
                this.renderSubCharacters(redrawContext);
            }
            if (this.compositeDirty[6]) {
                if (this.composites[6] == null) {
                    HWGManager hWGManager3 = this.terminal.getHWGManager();
                    this.composites[6] = hWGManager3.getComposite(250, 50);
                    this.composites[1].addDrawable(this.composites[6], 60);
                }
                Drawable drawable = this.composites[6];
                drawable.setPosition(92, 292);
                this.controlSet.render(redrawContext);
            }
        }
        if (this.compositeDirty[7]) {
            this.renderTextInputField(redrawContext);
        }
        if (this.compositeDirty[13]) {
            this.renderConversionAreaLine(redrawContext, this.calculateConversionAreaLineWidth());
        }
        if (this.compositeDirty[8]) {
            this.renderMatchCount(redrawContext);
        }
        this.spellerModeRendered = true;
    }

    private void renderCenterSymbol(RedrawContext redrawContext) {
        if (0 <= this.circlePosition && this.circlePosition < this.controlSet.getLength()) {
            this.controlSet.renderPosition(redrawContext, this.circlePosition);
        } else if (this.circlePosition < this.controlSet.getLength() + this.characterSet.getLength() && this.camouflageMode != 1) {
            this.characterSet.renderPosition(redrawContext, this.circlePosition - this.controlSet.getLength());
        }
    }

    private void renderArrow() {
        Graphics2D graphics2D = Graphics2D.getInstance();
        float f = 6.0f;
        if (!this.isAnimating) {
            this.angle = this.getAngle(this.circlePosition);
        }
        float f2 = this.getLengthOfAngle(spellerHeadWayCircle, this.angle);
        float f3 = this.getLengthOfAngle(spellerWayCircle, this.angle - f);
        float f4 = this.getLengthOfAngle(spellerWayCircle, this.angle + f);
        spellerWayCircle.getPointAndTangentOnPath(f3, pointOnPath, null);
        SpellerRendererJapanEvolution.arrowPoly[0] = pointOnPath[0] + 70.0f;
        SpellerRendererJapanEvolution.arrowPoly[1] = pointOnPath[1] + 62.0f;
        spellerWayCircle.getPointAndTangentOnPath(f4, pointOnPath, null);
        SpellerRendererJapanEvolution.arrowPoly[2] = pointOnPath[0] + 70.0f;
        SpellerRendererJapanEvolution.arrowPoly[3] = pointOnPath[1] + 62.0f;
        spellerHeadWayCircle.getPointAndTangentOnPath(f2 + 0.7f, pointOnPath, null);
        SpellerRendererJapanEvolution.arrowPoly[4] = pointOnPath[0] + 52.0f;
        SpellerRendererJapanEvolution.arrowPoly[5] = pointOnPath[1] + 44.0f;
        spellerHeadWayCircle.getPointAndTangentOnPath(f2 - 0.7f, pointOnPath, null);
        SpellerRendererJapanEvolution.arrowPoly[6] = pointOnPath[0] + 52.0f;
        SpellerRendererJapanEvolution.arrowPoly[7] = pointOnPath[1] + 44.0f;
        arrowPath.modify(0, 4, arrowPoly, 0);
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[4] == null) {
            this.composites[4] = hWGManager.getComposite(55, 55);
            this.composites[1].addDrawable(this.composites[4], 59);
        }
        if (this.arrowTexture == null) {
            this.arrowTexture = hWGManager.getBitmap(3, 55, 55);
            this.composites[4].addDrawable(this.arrowTexture, 0);
        }
        this.composites[4].setPosition((int)(arrowPoly[0] - 27.0f + 0.5f), (int)(arrowPoly[1] - 27.0f + 0.5f));
        graphics2D.bindTarget(this.arrowTexture);
        graphics2D.clear(0);
        graphics2D.getTransform().translate(-arrowPoly[0] + 27.0f, -arrowPoly[1] + 27.0f);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.setStrokeWidth(1.0f);
        graphics2D.fillAndStrokePath(arrowPath);
        graphics2D.getTransform().setIdentity();
        graphics2D.releaseTarget();
    }

    private void renderSubCharacters(RedrawContext redrawContext) {
        HWGManager hWGManager;
        Bitmap bitmap;
        if (this.composites[10] == null) {
            hWGManager = this.terminal.getHWGManager();
            this.composites[10] = hWGManager.getComposite(350, 47);
            this.composites[1].addDrawable(this.composites[10], 60);
            this.composites[10].setPosition(335, 55);
            bitmap = this.getBitmap(18);
            bitmap.setPosition(0, 0);
            this.composites[10].addDrawable(bitmap, 30);
        }
        if (this.composites[11] == null) {
            hWGManager = this.terminal.getHWGManager();
            bitmap = this.getBitmap(19);
            this.composites[11] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
            this.composites[11].addDrawable(bitmap, 10);
            this.composites[11].setPosition(0, 50);
            this.composites[10].addDrawable(this.composites[11], 20);
        }
        if (this.subelementPosition != -1) {
            this.characterSet.renderSubelement(redrawContext);
        }
    }

    public void setPosition(int n, int n2, int n3, boolean bl) {
        float f = this.computeTargetAngle(n, n2, n3);
        if (this.isAnimating) {
            this.rotaryAnimation.setTarget(f);
            this.circlePosition = n2;
        } else if (bl) {
            this.setCompositeDirty(3);
            if (this.rotaryAnimation == null) {
                this.rotaryAnimation = this.terminal.getAnimationController().getAnimation();
                this.rotaryAnimation.addListener(this);
            }
            this.angle = this.getAngle(n);
            this.setHighlighting(false);
            this.isAnimating = true;
            this.rotaryAnimation.startDynamicAnimation(this.angle, f, 5, false, this);
            this.circlePosition = n2;
        } else {
            this.circlePosition = n2;
            this.animationFinished(5);
        }
    }

    public void setSubelementPosition(int n) {
        this.subelementPosition = n;
        if (!this.isAnimating) {
            this.characterSet.setHighlightedSubchar(this.subelementPosition);
        }
    }

    private float computeTargetAngle(int n, int n2, int n3) {
        float f = this.getAngle(n2);
        if (this.isAnimating) {
            float f2 = this.getAngle(n);
            float f3 = f - f2;
            if (n3 == 0) {
                if (f3 < 0.0f) {
                    f3 += 360.0f;
                }
            } else if (f3 > 0.0f) {
                f3 -= 360.0f;
            }
            f = this.rotaryAnimation.getTarget() + f3;
        } else {
            float f4 = this.getAngle(n);
            if (n3 == 0) {
                if (f < f4) {
                    f = 360.0f + f;
                }
            } else if (f > f4) {
                f -= 360.0f;
            }
        }
        return f;
    }

    protected float getAngle(int n) {
        float f = 0.0f;
        if (0 <= n && n < this.controlSet.getLength()) {
            f = this.controlSet.getAngle(n);
        } else if (n < this.controlSet.getLength() + this.characterSet.getLength()) {
            f = this.characterSet.getAngle(n - this.controlSet.getLength());
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerRendererJapanEvolution#getAngle invalid circle position %1", (long)n);
        }
        return f;
    }

    public void animate(int n, float f) {
        this.angle = f;
        this.setCompositeDirty(4);
    }

    public void animationFinished(int n) {
        this.setHighlighting(true);
        this.isAnimating = false;
        this.setCompositeDirty(4);
        this.setCompositeDirty(3);
    }

    private int calculateTextfieldStartIndex(int n, int n2) {
        int n3 = 0;
        int n4 = this.textFieldCursorPosition;
        int n5 = 0;
        int n6 = 0;
        int n7 = 0;
        for (int i = 0; i < 100; ++i) {
            this.textfieldTextElement.setString(this.textfieldBuffer, n3, n - n3);
            if (this.textfieldTextElement.getWidth() + n2 + 16 < 360) {
                n4 = n3;
            } else {
                n6 = n3;
            }
            n3 = (n4 + n6) / 2;
            if (n6 == n7 && n4 == n5) {
                n3 = n4;
                break;
            }
            n5 = n4;
            n7 = n6;
        }
        return n3;
    }

    private int calculateTextfieldEndIndex(int n) {
        int n2;
        int n3 = n2 = this.enteredChars.length();
        int n4 = 0;
        int n5 = 0;
        int n6 = 0;
        for (int i = 0; i < 100; ++i) {
            this.textfieldTextElement.setString(this.textfieldBuffer, 0, n2);
            if (this.textfieldTextElement.getWidth() + n + 16 < 360) {
                n5 = n2;
            } else {
                n3 = n2;
            }
            n2 = (n3 + n5) / 2;
            if (n5 == n6 && n3 == n4) {
                n2 = n5;
                break;
            }
            n4 = n3;
            n6 = n5;
        }
        return n2;
    }

    private void renderTextInputField(RedrawContext redrawContext) {
        Font font = this.fonts[3];
        int n3 = this.enteredChars.length();
        if (this.groupLength > 0) {
            this.formatEnteredChars();
            n3 = this.enteredChars.length();
        }
        if (this.camouflageMode == -1) {
            this.enteredChars.getChars(0, n3, this.textfieldBuffer, 0);
        } else {
            this.shownChars.delete(0, this.shownChars.length());
            for (int i = 0; i < n3; ++i) {
                this.shownChars.append('*');
            }
            this.shownChars.getChars(0, n3, this.textfieldBuffer, 0);
        }
        this.paintStartIndex = 0;
        int n2 = 0;
        this.textfieldTextElement.setString(this.textfieldBuffer, 0, n3);
        int n4 = this.textfieldTextElement.getWidth() + 16;
        if (n4 < 360) {
            if (this.textFieldCursorPosition < n3) {
                n2 = this.calculateTextfieldEndIndex(0);
            } else if (n4 + 18 < 360) {
                n2 = this.calculateTextfieldEndIndex(18);
            } else {
                this.paintStartIndex = this.calculateTextfieldStartIndex(this.textFieldCursorPosition, 18);
            }
        } else {
            this.textfieldTextElement.setString(this.textfieldBuffer, 0, this.textFieldCursorPosition + 1);
            if (this.textfieldTextElement.getWidth() + 16 < 360) {
                n2 = this.calculateTextfieldEndIndex(0);
            } else {
                this.paintStartIndex = this.calculateTextfieldStartIndex(this.textFieldCursorPosition + 1, 0);
            }
        }
        if (this.composites[7] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[7] = hWGManager.getComposite(360, 47);
            this.composites[1].addDrawable(this.composites[7], 60);
        }
        Composite composite = this.composites[7];
        composite.setPosition(335, this.showSubChars ? 107 : 67);
        composite.clearDrawables();
        Bitmap bitmap = this.getBitmap(1);
        bitmap.setPosition(0, 0);
        composite.addDrawable(bitmap, 20);
        if (this.textfieldCursorTexture == null) {
            HWGManager hWGManager2 = this.terminal.getHWGManager();
            this.textfieldTextElement.setString("MI");
            this.textfieldCursorTexture = hWGManager2.getBitmap(1, this.textfieldTextElement.getWidth(), 47);
        }
        composite.addDrawable(this.textfieldCursorTexture, 60);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.textfieldCursorTexture);
        graphics2D.clear(0);
        graphics2D.setStroke(redrawContext.getPaint(1));
        graphics2D.setStrokeWidth(1.0f);
        graphics2D.setFill(CURSOR_FILL);
        if (this.textFieldCursorPosition < n3) {
            int n = 18;
            if (this.paintStartIndex != 0) {
                this.shownString = this.enteredChars.substring(this.paintStartIndex, this.textFieldCursorPosition + 1);
                n = font.charWidth(this.enteredChars.charAt(this.textFieldCursorPosition));
            } else {
                this.shownString = this.enteredChars.substring(this.paintStartIndex, n2);
                if (this.textFieldCursorPosition < n2) {
                    n = font.charWidth(this.enteredChars.charAt(this.textFieldCursorPosition));
                }
            }
            this.textfieldTextElement.setString(this.enteredChars.toCharArray(), this.paintStartIndex, this.textFieldCursorPosition - this.paintStartIndex);
            this.textfieldCursorTexture.setPosition(8 + this.textfieldTextElement.getWidth(), 0);
            this.calculateCursor(n);
            this.textfieldTextElement.setString(this.shownString);
        } else {
            if (this.camouflageMode == -1) {
                this.shownString = this.enteredChars.substring(this.paintStartIndex, this.textFieldCursorPosition);
            } else {
                this.shownString = this.shownChars.substring(this.paintStartIndex, this.textFieldCursorPosition);
            }
            this.textfieldTextElement.setString(this.shownString);
            this.textfieldCursorTexture.setPosition(8 + this.textfieldTextElement.getWidth(), 0);
            this.calculateCursor(18);
        }
        composite.addDrawable(this.textfieldTextElement, 0);
        if (this.possibleCompletion != null) {
            int n = this.possibleCompletion.length();
            if (this.completionTextElement == null) {
                this.completionTextElement = this.terminal.getHWGManager().getTextElement(font, "", redrawContext.getColor(2));
            }
            if (this.shownString.length() > 0 && n3 < n) {
                this.completionTextElement.setPosition(8 + this.textfieldTextElement.getWidth(), 33);
                char[] cArray = this.possibleCompletion.toCharArray();
                this.calculateCursor(font.charWidth(cArray[n3]));
                this.completionTextElement.setString(cArray, n3, n - n3);
                composite.addDrawable(this.completionTextElement, 0);
            }
        }
        graphics2D.fillAndStrokePath(cursorPath);
        graphics2D.releaseTarget();
    }

    private void formatEnteredChars() {
        int n = this.enteredChars.length();
        int n2 = 0;
        int n3 = 0;
        int n4 = 1;
        for (int i = 0; i < 100; ++i) {
            int n5 = n2 + this.groupLength;
            if (n5 < n) {
                this.enteredChars.getChars(n2, n5, this.textfieldBuffer, n3);
                n3 += n5 - n2;
                n2 = n5;
                this.textfieldBuffer[n3++] = this.separatorChar;
                ++n4;
                continue;
            }
            this.enteredChars.getChars(n2, n, this.textfieldBuffer, n3);
            n3 += n - n2;
            break;
        }
        this.textFieldCursorPosition += (this.textFieldCursorPosition - 1) / this.groupLength;
        this.enteredChars = new String(this.textfieldBuffer, 0, n3);
    }

    private void renderMatchCount(RedrawContext redrawContext) {
        if (this.matchCountVisible) {
            Font font = this.fonts[1];
            int n = 0;
            if (this.composites[8] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[8] = hWGManager.getComposite(160, 30);
                hWGManager.addDrawable(this.composites[8], 59);
            }
            this.composites[8].clearDrawables();
            this.composites[8].setOpacity(this.opacity);
            if (this.previewList != null && this.matchCount > this.previewList.getVisibleRowsPerPage()) {
                Bitmap bitmap = this.getBitmap(2);
                this.composites[8].addDrawable(bitmap, 10);
                n += bitmap.getWidth();
            }
            String string;
            if (this.matchCount > 99999) {
                string = ">99999";
            }
            else if (this.matchCount <= 0) {
                string = "";
            }
            else {
                string = Integer.toString(this.matchCount);
            }
            if (this.matchCountTextElement == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.matchCountTextElement = hWGManager.getTextElement(font, string, redrawContext.getColor(1));
            } else {
                this.matchCountTextElement.setString(string);
            }
            this.matchCountTextElement.setPosition(n, 18);
            this.composites[8].addDrawable(this.matchCountTextElement, 10);
            n += this.matchCountTextElement.getWidth();
            this.composites[8].setPosition(650 - n, 385);
        } else if (this.composites[8] != null) {
            this.composites[8].clearDrawables();
        }
    }

    private void calculateCursor(int n) {
        SpellerRendererJapanEvolution.cursorPoly[0] = 1.0f;
        SpellerRendererJapanEvolution.cursorPoly[2] = n;
        SpellerRendererJapanEvolution.cursorPoly[4] = 1.0f;
        cursorPath.modify(0, 5, cursorPoly, 0);
    }

    private float getLengthOfAngle(final Path path, float n) {
        if (n < 0.0f) {
            n = 360.0f - Math.abs(n) % 360.0f;
        }
        else {
            n %= 360.0f;
        }
        return path.getLength() / 360.0f * n;
    }

    public void setOpacity(float f) {
        this.opacity = f;
        if (this.previewList != null) {
            this.previewList.setOpacity(f);
        }
        if (this.composites[8] != null) {
            this.composites[8].setOpacity(f);
        }
        if (this.composites[0] != null) {
            this.composites[0].setOpacity(f);
        }
        if (this.composites[14] != null) {
            this.composites[14].setOpacity(f);
        }
    }

    public void setMatchCount(int n) {
        this.matchCount = n;
    }

    public void setMatchCountVisible(boolean bl) {
        this.matchCountVisible = bl;
        this.setCompositeDirty(8);
    }

    public void setHighlighting(boolean bl) {
        if (bl) {
            this.manageListFrame();
            if (0 <= this.circlePosition && this.circlePosition < this.controlSet.getLength()) {
                this.controlSet.setHighlighted(this.circlePosition);
                this.characterSet.setHighlighted(-1);
            } else if (this.circlePosition >= this.controlSet.getLength()) {
                this.controlSet.setHighlighted(-1);
                this.characterSet.setHighlighted(this.circlePosition - this.controlSet.getLength());
                this.characterSet.setHighlightedSubchar(this.subelementPosition);
            }
        } else {
            this.controlSet.setHighlighted(-1);
            this.characterSet.setHighlighted(-1);
        }
    }

    private void manageListFrame() {
        if (this.composites[1] != null) {
            int n = this.controlSet.getExitType();
            if ((n == 1 || n == 2) && this.circlePosition == this.controlSet.getPositionOfControl(3) && this.previewList != null && this.previewList.isOnScreen()) {
                this.showListFrame(true);
            } else {
                this.showListFrame(false);
            }
        }
    }

    private void showListFrame(boolean bl) {
        if (bl) {
            Bitmap bitmap = this.getBitmap(17);
            if (this.composites[9] == null) {
                this.composites[9] = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
                this.composites[9].addDrawable(bitmap, 0);
            }
            this.composites[1].addDrawable(this.composites[9], 58);
            int n = 198 + this.controlSet.getExitTypeWidth() + 6;
            if (n < 254) {
                n = 254;
            }
            int n2 = 254 - n;
            bitmap.setPosition(n2, 0);
            this.composites[9].setPosition(n, 159);
        } else if (this.composites[9] != null) {
            this.composites[1].removeDrawable(this.composites[9]);
        }
    }

    public void updatePreviewList(boolean bl) {
        this.showList = bl;
        if (this.previewList != null) {
            if (bl) {
                this.refreshListRows();
            } else {
                this.previewList.setVisibleRows(0);
            }
            this.manageListFrame();
        }
    }

    public void listSizeChanged(ListWidget listWidget) {
        if (this.showList && this.previewList != null) {
            this.refreshListRows();
        }
    }

    private void refreshListRows() {
        int n = this.previewList.getNumberOfRows() < this.previewList.getVisibleRowsPerPage() ? this.previewList.getNumberOfRows() : this.previewList.getVisibleRowsPerPage();
        this.previewList.setVisibleRows(n);
        if (!this.previewList.isInvalid()) {
            this.previewList.setInvalid(true);
        }
    }

    public void setController(ISpellerController iSpellerController) {
        this.spellerController = iSpellerController;
    }

    public ISpellerCharacterSetJapan getCharacterSet() {
        if (this.characterSet == null) {
            this.characterSet = new SpellerCharacterSetJapanEvolution(this);
        }
        return this.characterSet;
    }

    public ISpellerControlSetJapan getControlSet() {
        if (this.controlSet == null) {
            this.controlSet = new SpellerControlSetJapanEvolution(this);
        }
        return this.controlSet;
    }

    protected Bitmap getBitmap(int n) {
        return super.getBitmap(n);
    }

    public void refreshView(String string, int n) {
        if (this.textFieldCursorPosition != n || !this.enteredChars.equalsIgnoreCase(string)) {
            this.enteredChars = string;
            this.textFieldCursorPosition = n;
            this.setCompositeDirty(7);
        }
        if (this.usageInformationLabel != null) {
            this.usageInformationLabel.setVisible(!this.usageInformationShown && !this.showList);
            this.usageInformationShown = true;
        }
    }

    public void setPossibleCompletion(String string) {
        this.possibleCompletion = string;
        this.setCompositeDirty(7);
    }

    public void setCamouflage(int n) {
        this.camouflageMode = n;
    }

    public void setPreviewList(ListWidget listWidget) {
        if (this.previewList != null) {
            this.remove(this.previewList);
        }
        this.previewList = listWidget;
        this.add(this.previewList);
    }

    public void setSubmitTextIDs(int[] nArray) {
        this.submitTextIds = nArray;
    }

    public int getSubmitTextId(int n) {
        if (this.submitTextIds == null || this.submitTextIds.length <= n) {
            return -1;
        }
        return this.submitTextIds[n];
    }

    public void setAutoGrouping(int n, char c) {
        this.groupLength = n;
        this.separatorChar = c;
    }

    public void setSpellerMode(int n) {
        switch (n) {
            case 0: {
                if (this.spellerMode != n) {
                    this.composites[0].clearDrawables();
                    this.composites[0].addDrawable(this.composites[1], 61);
                    this.setCompositeDirty(13);
                    this.setCompositeDirty(14);
                    if (this.subtitleWidget != null) {
                        this.subtitleWidget.setVisible(true);
                    }
                }
                break;
            }
            case 1: {
                if (this.spellerMode != n) {
                    this.composites[0].clearDrawables();
                    if (this.composites[12] != null) {
                        this.composites[0].addDrawable(this.composites[12], 20);
                    }
                    this.setCompositeDirty(14);
                    if (this.subtitleWidget != null) {
                        this.subtitleWidget.setVisible(false);
                    }
                }
                break;
            }
            default:
        }
        this.spellerMode = n;
        this.setCompositeDirty(0);
    }

    private void renderModeKanjiConv(RedrawContext redrawContext) {
        if (this.compositeDirty[14]) {
            this.initializeSubtitleLine(redrawContext);
            this.composites[14].addDrawable(this.getBitmap(21), 20);
            this.composites[14].setPosition(this.subtitleLineRenderParams[0], this.subtitleLineRenderParams[1]);
        }
        this.initializeKanjiConvElements(redrawContext);
        this.renderConversionAreaLine(redrawContext, this.calculateConversionAreaLineWidth());
    }

    private void initializeSubtitleLine(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[14] == null) {
            this.composites[14] = hWGManager.getComposite(this.subtitleLineRenderParams[2], this.subtitleLineRenderParams[3]);
            this.composites[14].setOpacity(this.opacity);
            hWGManager.addDrawable(this.composites[14], 20, redrawContext.getCompositeID());
        } else {
            this.composites[14].clearDrawables();
        }
    }

    public void setSubtitleWidget(AbstractWidget abstractWidget) {
        if (this.subtitleWidget != null) {
            this.remove(this.subtitleWidget);
        }
        this.subtitleWidget = abstractWidget;
        this.add(abstractWidget);
    }

    public void setRenderPositionsParameters(int[] nArray) {
        this.subtitleLineRenderParams = nArray;
    }

    public void setConversionGroup(String string, int n, int n2) {
        this.conversionGroupString = string;
        this.conversionStartIndex = n;
        this.conversionEndIndex = n2;
        this.setCompositeDirty(13);
    }

    private void initializeKanjiConvElements(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[12] == null) {
            this.composites[12] = hWGManager.getComposite(this.width, 47);
            this.composites[0].addDrawable(this.composites[12], 20);
        }
        if (this.conversionTextElement == null) {
            this.conversionTextElement = hWGManager.getTextElement(this.getCurrentFont(2), this.conversionGroupString, -1);
            this.conversionTextElement.setPosition(120, 33);
        } else {
            this.conversionTextElement.setString(this.conversionGroupString);
        }
        this.composites[12].addDrawable(this.conversionTextElement, 40);
    }

    private void renderConversionAreaLine(RedrawContext redrawContext, int n) {
        if (n > 0) {
            if (this.conversionAreaLineTexture == null) {
                this.conversionAreaLineTexture = this.terminal.getHWGManager().getBitmap(3, 360, 2);
            }
            if (this.spellerMode == 1) {
                this.composites[12].addDrawable(this.conversionAreaLineTexture, 30);
                this.conversionAreaLineTexture.setPosition(120 + this.calculateConversionAreaLineX(), 36);
            } else {
                this.composites[7].addDrawable(this.conversionAreaLineTexture, 30);
                this.conversionAreaLineTexture.setPosition(8 + this.calculateConversionAreaLineX(), 36);
            }
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(this.conversionAreaLineTexture);
            graphics2D.clear(0);
            graphics2D.setStroke(RedrawContext.whitePaint);
            graphics2D.setStrokeWidth(1.0f);
            graphics2D.strokeRect(1, 1, n, 1);
            graphics2D.releaseTarget();
        }
    }

    private int calculateConversionAreaLineX() {
        if (this.spellerMode == 1) {
            return this.terminal.getStringUtility().getStringWidth(this.conversionGroupString.substring(0, this.conversionStartIndex), this.textfieldTextElement.getFont());
        }
        int n = this.conversionStartIndex - this.paintStartIndex;
        if (n < 0) {
            n = 0;
        }
        return this.terminal.getStringUtility().getStringWidth(this.shownString.substring(0, n), this.textfieldTextElement.getFont());
    }

    private int calculateConversionAreaLineWidth() {
        if (this.spellerMode == 1) {
            return this.terminal.getStringUtility().getStringWidth(this.conversionGroupString.substring(this.conversionStartIndex, this.conversionEndIndex), this.textfieldTextElement.getFont());
        }
        int n2 = this.conversionStartIndex - this.paintStartIndex;
        if (n2 < 0) {
            n2 = 0;
        }
        int n;
        if ((n = this.conversionEndIndex - this.paintStartIndex) < 0) {
            n = 0;
        }
        return this.terminal.getStringUtility().getStringWidth(this.shownString.substring(n2, n), this.textfieldTextElement.getFont());
    }

    public void setUsageInformation(LabelWidget labelWidget) {
        if (labelWidget != null) {
            this.remove(labelWidget);
        }
        this.usageInformationLabel = labelWidget;
        this.add(this.usageInformationLabel);
    }

    static {
        CURSOR_FILL = new SolidPaint(-1715486785);
    }
}

