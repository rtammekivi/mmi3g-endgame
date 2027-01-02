/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ISpellerCharacterSetEurope;
import de.audi.tghu.hmi.view.ISpellerControlSetEurope;
import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.ISpellerRendererEurope;
import de.audi.tghu.hmi.view.ListWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import de.audi.tghu.hmi.view.SpellerControllerEurope;
import de.audi.tghu.hmi.view.evolution.SpellerCharacterSetEuropeEvolution;
import de.audi.tghu.hmi.view.evolution.SpellerControlSetEuropeEvolution;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import java.io.IOException;
import fi.hybrid.a2dg.Paint;

public class SpellerRendererEuropeEvolution
extends AbstractWidget
implements ISpellerRendererEurope,
AnimationListener {
    private static final String EDIT_MODE_BITMAP_PATH = "/lsd/SpellerCharacterSets/spellerbackground.png";
    public static final int BITMAP_BACKGROUND = 0;
    public static final int BITMAP_TEXTFIELD = 1;
    public static final int BITMAP_MATCH_COUNT = 2;
    public static final int BITMAP_ARROW_LEFT = 3;
    public static final int BITMAP_ARROW_RIGHT = 4;
    public static final int BITMAP_SHIFT = 5;
    public static final int BITMAP_SPECIAL = 6;
    public static final int BITMAP_LIST_OK = 7;
    public static final int BITMAP_CHARSET_TOGGLE = 8;
    public static final int BITMAP_SPACE = 9;
    public static final int BITMAP_DELETE = 10;
    public static final int BITMAP_ARROW_LEFT_CENTER = 11;
    public static final int BITMAP_ARROW_RIGHT_CENTER = 12;
    public static final int BITMAP_SHIFT_CENTER = 13;
    public static final int BITMAP_SPACE_CENTER = 14;
    public static final int BITMAP_DEL_CENTER = 15;
    public static final int BITMAP_LIST_FRAME = 16;
    protected static final int COMPOSITE_BACKGROUND = 0;
    protected static final int COMPOSITE_IMAGE = 1;
    protected static final int COMPOSITE_IMAGE_CENTER = 2;
    protected static final int COMPOSITE_ARROW = 3;
    protected static final int COMPOSITE_CHARACTERS = 4;
    protected static final int COMPOSITE_CONTROL = 5;
    protected static final int COMPOSITE_TEXTFIELD = 6;
    private static final int COMPOSITE_TEXTFIELD_CONTENT = 7;
    private static final int COMPOSITE_MATCH_COUNT = 8;
    private static final int COMPOSITE_LIST_FRAME = 9;
    private static final int COMPOSITE_COUNT = 10;
    private static final int TEXTFIELD_MAX_LENGTH = 128;
    private static final char PASSWORD_CHAR = '*';
    private static final int CENTER_X_OFFSET = 175;
    private static final int CENTER_Y_OFFSET = 167;
    private static final int COMPOSITE_BACKGROUND_X = 70;
    private static final int COMPOSITE_BACKGROUND_Y = 62;
    private static final int COMPOSITE_BACKGROUND_WIDTH = 210;
    private static final int TEXTFIELD_X = 335;
    private static final int TEXTFIELD_Y = 67;
    private static final int TEXTFIELD_TEXT_ELEMENT_Y = 33;
    private static final int TEXTFIELD_WIDTH = 360;
    private static final int TEXTFIELD_CONTENT_WIDTH = 315;
    private static final int TEXTFIELD_HEIGHT = 47;
    private static final int TEXTFIELD_CURSOR_WIDTH = 18;
    private static final int TEXT_X_OFFSET = 8;
    private static final int BITMAP_LIST_FRAME_X = 254;
    private static final int BITMAP_LIST_FRAME_Y = 117;
    private static final int COMPOSITE_CONTROL_SET_X = 95;
    private static final int COMPOSITE_CONTROL_SET_Y = 292;
    private static final int COMPOSITE_CONTROL_SET_WIDTH = 220;
    private static final int COMPOSITE_CONTROL_SET_HEIGHT = 50;
    protected static final int COMPOSITE_CHARACTER_SET_WIDTH = 350;
    protected static final int COMPOSITE_CHARACTER_SET_HEIGHT = 300;
    protected static final int COMPOSITE_CENTER_MAGNIFIER_WIDTH = 160;
    protected static final int COMPOSITE_CENTER_MAGNIFIER_HEIGHT = 120;
    private int camouflageMode = -1;
    private static final int MATCH_COUNT_X = 650;
    private static final int MATCH_COUNT_Y = 385;
    private static final int MATCH_COUNT_WIDTH = 160;
    private static final int MATCH_COUNT_HEIGHT = 30;
    protected SpellerCharacterSetEuropeEvolution characterSet = null;
    protected SpellerControlSetEuropeEvolution controlSet = null;
    protected int textFieldCursorPosition = 0;
    protected char[] textfieldBuffer = new char[128];
    private String enteredChars = "";
    private StringBuffer shownChars = new StringBuffer();
    private String shownString = null;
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
    private boolean listFrameShown = false;
    private Bitmap editModeBackgroundBitmap = null;
    private TextElement editModeTextElement = null;

    public SpellerRendererEuropeEvolution() {
    }

    public SpellerRendererEuropeEvolution(int n, int n2, int n3, int n4) {
        this.setBounds(n, n2, n3, n4);
        this.centerX = n + 175;
        this.centerY = n2 + 167;
    }

    protected int getCompositeCount() {
        return 10;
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
            AbstractWidget.logChannel.log(10000, "AbstractSpellerWidget#getCurrentFont no font available for fontIndex: %1", (long)n);
            return this.fonts[0];
        }
        AbstractWidget.logChannel.log(10000, "AbstractSpellerWidget#getCurrentFont no fonts set");
        return null;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.centerX = 175;
        this.centerY = 167;
        this.radius = 105.0f;
        this.initializePaths();
        if (this.multicolorBitmaps != null) {
            final int colorScheme = hMITerminalImpl.getRedrawContext().getColorScheme();
            if (this.multicolorBitmaps.length > colorScheme) {
                this.bitmapIndices = this.multicolorBitmaps[colorScheme];
            }
        }
        HWGManager hWGManager = hMITerminalImpl.getHWGManager();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getComposite(this.width, this.height);
            hWGManager.addDrawable(this.composites[0], 61);
            this.composites[0].setPosition(this.x, this.y);
        }
        if (this.composites[4] == null) {
            this.composites[4] = hWGManager.getComposite(350, 300);
            this.composites[0].addDrawable(this.composites[4], 60);
        }
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.previewList != null) {
            this.previewList.setVisibleRowsPerPage(4);
            this.previewList.connected(hMITerminalImpl, abstractScreenFactory, bl);
            this.previewList.setInvalid(true);
        }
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
        this.listFrameShown = false;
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
        this.cleanUpEditMode();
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
        if (this.composites[0] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[0] = hWGManager.getComposite(this.width, this.height);
            hWGManager.addDrawable(this.composites[0], 61);
        }
        this.composites[0].setPosition(this.x, this.y);
        this.composites[0].setOpacity(this.opacity);
        if (this.compositeDirty[1]) {
            if (this.composites[1] == null) {
                Bitmap bitmap = this.getBitmap(0);
                bitmap.setPosition(0, 0);
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[1] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
                this.composites[0].addDrawable(this.composites[1], 61);
                this.composites[1].addDrawable(bitmap, 0);
            }
            this.composites[1].setPosition(70, 62);
        }
        if (this.compositeDirty[3]) {
            this.renderArrow();
        }
        if (this.controlSet != null && this.characterSet != null) {
            if (this.compositeDirty[2]) {
                if (this.composites[2] == null) {
                    HWGManager hWGManager2 = this.terminal.getHWGManager();
                    this.composites[2] = hWGManager2.getComposite(160, 120);
                    this.composites[0].addDrawable(this.composites[2], 59);
                }
                Composite composite = this.composites[2];
                composite.setPosition(95, 107);
                composite.clearDrawables();
                this.renderCenterSymbol(redrawContext);
            }
            if (this.compositeDirty[4]) {
                if (this.composites[4] == null) {
                    HWGManager hWGManager3 = this.terminal.getHWGManager();
                    this.composites[4] = hWGManager3.getComposite(350, 300);
                    this.composites[0].addDrawable(this.composites[4], 60);
                }
                this.characterSet.render(redrawContext);
            }
            if (this.compositeDirty[5]) {
                if (this.composites[5] == null) {
                    HWGManager hWGManager4 = this.terminal.getHWGManager();
                    this.composites[5] = hWGManager4.getComposite(220, 50);
                    this.composites[0].addDrawable(this.composites[5], 60);
                }
                Drawable drawable = this.composites[5];
                drawable.setPosition(95, 292);
                this.controlSet.render(redrawContext);
            }
            if (this.compositeDirty[9]) {
                this.showListFrame(this.listFrameShown);
            }
        }
        if (this.compositeDirty[6]) {
            this.renderTextInputField(redrawContext);
        }
        if (this.compositeDirty[8]) {
            this.renderMatchCount(redrawContext);
        }
        if (this.parent != null && ((SpellerControllerEurope)this.parent).editMode != -1) {
            this.renderEditModeBackground(redrawContext);
        }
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
        SpellerRendererEuropeEvolution.arrowPoly[0] = pointOnPath[0] + 70.0f;
        SpellerRendererEuropeEvolution.arrowPoly[1] = pointOnPath[1] + 62.0f;
        spellerWayCircle.getPointAndTangentOnPath(f4, pointOnPath, null);
        SpellerRendererEuropeEvolution.arrowPoly[2] = pointOnPath[0] + 70.0f;
        SpellerRendererEuropeEvolution.arrowPoly[3] = pointOnPath[1] + 62.0f;
        spellerHeadWayCircle.getPointAndTangentOnPath(f2 + 0.7f, pointOnPath, null);
        SpellerRendererEuropeEvolution.arrowPoly[4] = pointOnPath[0] + 52.0f;
        SpellerRendererEuropeEvolution.arrowPoly[5] = pointOnPath[1] + 44.0f;
        spellerHeadWayCircle.getPointAndTangentOnPath(f2 - 0.7f, pointOnPath, null);
        SpellerRendererEuropeEvolution.arrowPoly[6] = pointOnPath[0] + 52.0f;
        SpellerRendererEuropeEvolution.arrowPoly[7] = pointOnPath[1] + 44.0f;
        arrowPath.modify(0, 4, arrowPoly, 0);
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[3] == null) {
            this.composites[3] = hWGManager.getComposite(55, 55);
            this.composites[0].addDrawable(this.composites[3], 59);
        }
        if (this.arrowTexture == null) {
            this.arrowTexture = hWGManager.getBitmap(1, 55, 55);
            this.composites[3].addDrawable(this.arrowTexture, 0);
        }
        this.composites[3].setPosition((int)(arrowPoly[0] - 27.0f + 0.5f), (int)(arrowPoly[1] - 27.0f + 0.5f));
        graphics2D.bindTarget(this.arrowTexture);
        graphics2D.clear(0);
        graphics2D.getTransform().translate(-arrowPoly[0] + 27.0f, -arrowPoly[1] + 27.0f);
        graphics2D.setFill(Theme.graphics(RedrawContext.whitePaint));
        graphics2D.setStroke(Theme.graphics(RedrawContext.whitePaint));
        graphics2D.setStrokeWidth(1.0f);
        graphics2D.fillAndStrokePath(arrowPath);
        graphics2D.getTransform().setIdentity();
        graphics2D.releaseTarget();
    }

    public void setPosition(int n, int n2, int n3, boolean bl) {
        float f = this.computeTargetAngle(n, n2, n3);
        if (this.isAnimating) {
            this.rotaryAnimation.setTarget(f);
            this.circlePosition = n2;
        } else if (bl) {
            this.setCompositeDirty(2);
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
            AbstractWidget.logChannel.log(10000, "SpellerRendererEuropeEvolution#getAngle invalid circle position %1", (long)n);
        }
        return f;
    }

    public void animate(int n, float f) {
        this.angle = f;
        this.setCompositeDirty(3);
    }

    public void animationFinished(int n) {
        this.setHighlighting(true);
        this.isAnimating = false;
        this.setCompositeDirty(3);
        this.setCompositeDirty(2);
    }

    private int calculateTextfieldStartIndex(int n, int n2) {
        int n3 = 0;
        int n4 = this.textFieldCursorPosition;
        int n5 = 0;
        int n6 = 0;
        int n7 = 0;
        for (int i = 0; i < 100; ++i) {
            this.textfieldTextElement.setString(this.textfieldBuffer, n3, n - n3);
            if (this.textfieldTextElement.getWidth() + n2 + 8 < 315) {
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
            if (this.textfieldTextElement.getWidth() + n + 8 < 315) {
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
        String string = "";
        if (this.camouflageMode == -1) {
            this.enteredChars.getChars(0, n3, this.textfieldBuffer, 0);
            string = this.enteredChars;
        } else {
            this.shownChars.delete(0, this.shownChars.length());
            for (int i = 0; i < n3; ++i) {
                this.shownChars.append('*');
            }
            this.shownChars.getChars(0, n3, this.textfieldBuffer, 0);
            string = this.shownChars.toString();
        }
        int n2 = 0;
        int n4 = 0;
        if (this.textfieldTextElement == null) {
            this.textfieldTextElement = this.terminal.getHWGManager().getTextElement(font, "", -1);
            this.textfieldTextElement.setPosition(8, 33);
        }
        this.textfieldTextElement.setString(this.textfieldBuffer, 0, n3);
        int n5 = this.textfieldTextElement.getWidth() + 8;
        if (n5 < 315) {
            if (this.textFieldCursorPosition < n3) {
                n4 = this.calculateTextfieldEndIndex(0);
            } else if (n5 + 18 < 315) {
                n4 = this.calculateTextfieldEndIndex(18);
            } else {
                n2 = this.calculateTextfieldStartIndex(this.textFieldCursorPosition, 18);
            }
        } else {
            this.textfieldTextElement.setString(this.textfieldBuffer, 0, this.textFieldCursorPosition + 1);
            if (this.textfieldTextElement.getWidth() + 8 < 315) {
                n4 = this.calculateTextfieldEndIndex(0);
            } else {
                n2 = this.calculateTextfieldStartIndex(this.textFieldCursorPosition + 1, 0);
            }
        }
        if (this.composites[6] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[6] = hWGManager.getComposite(360, 47);
            this.composites[0].addDrawable(this.composites[6], 60);
            this.composites[7] = hWGManager.getComposite(315, 47);
        }
        Composite composite = this.composites[6];
        composite.setPosition(335, 67);
        composite.clearDrawables();
        this.composites[7].clearDrawables();
        composite.addDrawable(this.composites[7], 10);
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
        graphics2D.setFill(CURSOR_FILL);
        if (this.textFieldCursorPosition < n3) {
            int n = 18;
            if (n2 != 0) {
                this.shownString = string.substring(n2, this.textFieldCursorPosition + 1);
                n = font.charWidth(string.charAt(this.textFieldCursorPosition));
            } else {
                this.shownString = string.substring(n2, n4);
                if (this.textFieldCursorPosition < n4) {
                    n = font.charWidth(string.charAt(this.textFieldCursorPosition));
                }
            }
            this.textfieldTextElement.setString(string.toCharArray(), n2, this.textFieldCursorPosition - n2);
            this.textfieldCursorTexture.setPosition(8 + this.textfieldTextElement.getWidth(), -1);
            this.calculateCursor(n);
            this.textfieldTextElement.setString(this.shownString);
        } else {
            this.shownString = string.substring(n2, this.textFieldCursorPosition);
            this.textfieldTextElement.setString(this.shownString);
            this.textfieldCursorTexture.setPosition(8 + this.textfieldTextElement.getWidth(), -1);
            this.calculateCursor(18);
        }
        this.composites[7].addDrawable(this.textfieldTextElement, 0);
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
                this.composites[7].addDrawable(this.completionTextElement, 0);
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
            if (this.previewList != null && this.matchCount >= this.previewList.getVisibleRowsPerPage()) {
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
        SpellerRendererEuropeEvolution.cursorPoly[0] = 1.0f;
        SpellerRendererEuropeEvolution.cursorPoly[2] = n;
        SpellerRendererEuropeEvolution.cursorPoly[4] = 1.0f;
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
            }
        } else {
            this.controlSet.setHighlighted(-1);
            this.characterSet.setHighlighted(-1);
            if (this.listFrameShown) {
                this.listFrameShown = false;
                this.setCompositeDirty(9);
            }
        }
    }

    private void manageListFrame() {
        if (this.previewList != null && this.composites[0] != null) {
            int n = this.controlSet.getExitType();
            if ((n == 1 || n == 2) && this.circlePosition == this.controlSet.getPositionOfControl(6) && this.previewList.isOnScreen()) {
                if (!this.listFrameShown) {
                    this.listFrameShown = true;
                    this.setCompositeDirty(9);
                }
            } else if (this.listFrameShown) {
                this.listFrameShown = false;
                this.setCompositeDirty(9);
            }
        }
    }

    private void showListFrame(boolean bl) {
        if (bl) {
            Bitmap bitmap = this.getBitmap(16);
            if (this.composites[9] == null) {
                this.composites[9] = this.terminal.getHWGManager().getComposite(bitmap.getWidth(), bitmap.getHeight());
                this.composites[9].addDrawable(bitmap, 0);
            }
            this.composites[0].addDrawable(this.composites[9], 58);
            int n = 201 + this.controlSet.getExitTypeWidth() + 2;
            if (n < 254) {
                n = 254;
            }
            int n2 = 254 - n;
            bitmap.setPosition(n2, 0);
            this.composites[9].setPosition(n, 117);
        } else if (this.composites[9] != null) {
            this.composites[0].removeDrawable(this.composites[9]);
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

    public ISpellerCharacterSetEurope getCharacterSet() {
        if (this.characterSet == null) {
            this.characterSet = new SpellerCharacterSetEuropeEvolution(this);
        }
        return this.characterSet;
    }

    public ISpellerControlSetEurope getControlSet() {
        if (this.controlSet == null) {
            this.controlSet = new SpellerControlSetEuropeEvolution(this);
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
            this.setCompositeDirty(6);
        }
    }

    public void setPossibleCompletion(String string) {
        this.possibleCompletion = string;
        this.setCompositeDirty(6);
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

    private void renderEditModeBackground(RedrawContext redrawContext) {
        if (this.editModeBackgroundBitmap == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.editModeBackgroundBitmap = getCustomBitmap(EDIT_MODE_BITMAP_PATH);
            hWGManager.addDrawable(this.editModeBackgroundBitmap, 150);
        }
        String str = null;
        switch (((SpellerControllerEurope) this.parent).editMode) {
            case 0:
            default:
                str = "Edit: Nothing";
                break;
            case 1:
                str = "Edit: Character positions";
                break;
            case 2:
                str = "Edit: Angles";
                break;
        }
        if (this.editModeTextElement == null) {
            HWGManager hWGManager2 = this.terminal.getHWGManager();
            this.editModeTextElement = hWGManager2.getTextElement(redrawContext.getFont(1), str, -1);
            this.editModeTextElement.setPosition(380, 140);
            hWGManager2.addDrawable(this.editModeTextElement, 150);
        }
        else {
            this.editModeTextElement.setString(str);
        }
    }

    private Bitmap getCustomBitmap(String string) {
        try {
            Bitmap bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(1, string, false);
            return bitmap;
        }
        catch (IOException iOException) {
            AbstractWidget.logChannel.log(10000, "SpellerRendererEvolution#getCustomBitmap unable to find bitmap at path: %1 \nor bitmap has wrong type. ", (Object)string);
            return null;
        }
    }

    private void cleanUpEditMode() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.editModeBackgroundBitmap != null) {
            hWGManager.destroyDrawable(this.editModeBackgroundBitmap);
            this.editModeBackgroundBitmap = null;
        }
        if (this.editModeTextElement != null) {
            hWGManager.destroyDrawable(this.editModeTextElement);
            this.editModeTextElement = null;
        }
    }

    static {
        CURSOR_FILL = new SolidPaint(-1715486785);
    }
}

