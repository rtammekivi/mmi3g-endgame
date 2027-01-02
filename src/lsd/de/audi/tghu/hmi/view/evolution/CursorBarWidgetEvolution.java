/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractCursorBarWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Resource;
import fi.hybrid.a2dg.Transform;
import fi.hybrid.a2dg.Paint;

public class CursorBarWidgetEvolution
extends AbstractCursorBarWidget
implements AnimationListener {
    private static final int COMPOSITE_BACKGROUND = 0;
    private static final int COMPOSITE_CURSOR_WHOLE = 1;
    private static final int COMPOSITE_CURSOR_INNER = 2;
    private static final int COMPOSITE_CURSOR_OUTER = 3;
    private static final int COMPOSITE_CURSOR_LINE = 4;
    private static final int COMPOSITE_ARROW_UP = 5;
    private static final int COMPOSITE_ARROW_DOWN = 6;
    public static final int BITMAP_ARROW_UP = 0;
    public static final int BITMAP_ARROW_DOWN = 1;
    private static final int MAX_LINE_NUMBERS = 6;
    private static final float[] CURSOR_POS_ANGLES = new float[]{230.5f, 208.5f, 189.5f, 171.5f, 152.5f, 129.5f};
    private static final int BACKGROUND_WIDTH = 74;
    private static final int BACKGROUND_HEIGHT = 245;
    private static final int BACKGR_Y_BOTTOM_DISTANCE = 37;
    private static final int CURSOR_WIDTH = 85;
    private static final int ROW_X = 88;
    private static final int FIRST_ROW_Y = 91;
    private static final int ROW_OVERALL = 50;
    private static final int THEME_ARROW_X = 385;
    private static final int THEME_ARROW_OVERHANG = 5;
    private static Path cursorPath;
    private static Path cursorInnerPath;
    private static Path backgroundPath;
    private static Bitmap backgroundTexture5Line;
    private static Bitmap backgroundTexture6Line;
    private static byte[] cursorCmds;
    private static float[] cursorPoly;
    private static float[] cursorScaledPoly;
    private static float[] cursorInnerPoly;
    private float innerScale = 1.0f;
    private int centerX = 234;
    private int centerY = 241;
    private float currentPosX = 0.0f;
    private float currentPosY = 0.0f;
    private float radius = 160.0f;
    protected int arrowWidth;
    private boolean configParamsSetManually = false;
    private float[] positionScale = new float[]{0.7f, 0.85f, 1.0f, 1.0f, 0.85f, 0.7f};
    private float[] positionLine = new float[]{6.0f, 7.0f, 9.0f, 9.0f, 7.0f, 6.0f};
    private Animation moveAnimation;
    private Animation waitAnimation;
    /** Where the cursor is: an angle on the arc, or the y of the row with a theme. */
    private float angle;
    private int oldPosition;
    private Bitmap cursorLineTexture = null;
    private int waitType;

    public CursorBarWidgetEvolution() {
        this.role |= 0x80;
    }

    public CursorBarWidgetEvolution(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 7;
    }

    public void setArrowDown(boolean bl) {
        if (this.arrowDown != bl) {
            this.setCompositeDirty(6);
            super.setArrowDown(bl);
        }
    }

    public void setArrowUp(boolean bl) {
        if (this.arrowUp != bl) {
            this.setCompositeDirty(5);
            super.setArrowUp(bl);
        }
    }

    public void setConfigParams(int n, int n2, float f) {
        this.centerX = n;
        this.centerY = n2;
        this.radius = f;
        this.configParamsSetManually = true;
    }

    public void setLineNumbers(int n) {
        if (0 < n && n < 7) {
            super.setLineNumbers(n);
        } else {
            AbstractWidget.logChannel.log(10000, "CursorBarWidgetEvolution#setLineNumbers number of lines out of range 0-6: %1", (long)n);
        }
    }

    public void setPosition(int n, boolean bl) {
        if (n + this.pos0 < 6) {
            this.oldPosition = this.position;
            super.setPosition(this.pos0 + n, bl);
            if (this.animateNextStep && this.position != this.oldPosition) {
                if (this.moveAnimation == null) {
                    this.moveAnimation = this.terminal.getAnimationController().getAnimation();
                    this.moveAnimation.addListener(this);
                }
                this.startMoveAnimation();
            } else {
                if (this.moveAnimation != null && this.moveAnimation.isAnimating()) {
                    this.moveAnimation.stopAnimation();
                }
                this.calculateEndValues();
                this.setCompositeDirty(1);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "CursorBarWidgetEvolution#setPosition position is invalid. pos0: %1 pos: %2 absolutePosition: %3", (long)this.pos0, (long)n, (long)(this.pos0 + n));
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        hMITerminalImpl.getAnimationController().registerWidget(this, 1);
        this.initialize();
        this.initializePaths();
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    private void initialize() {
        if (this.multicolorBitmaps != null) {
            int n = this.terminal.getRedrawContext().getColorScheme();
            if (this.multicolorBitmaps.length > n) {
                this.bitmapIndices = this.multicolorBitmaps[n];
            }
        }
        this.pos0 = 6 - this.lineNumbers;
        this.resetComposites();
        this.compositeDirty[0] = true;
        this.compositeDirty[1] = true;
        if (this.arrowUp) {
            this.compositeDirty[5] = true;
        }
        if (this.arrowDown) {
            this.compositeDirty[6] = true;
        }
        this.setInvalid(true);
        if (this.moveAnimation == null) {
            this.moveAnimation = this.terminal.getAnimationController().getAnimation();
            this.moveAnimation.addListener(this);
        }
        this.animateNextStep = false;
    }

    private void initializePaths() {
        if (cursorPath == null || cursorPoly == null || cursorScaledPoly == null) {
            cursorPath = new Path(6, 26);
            cursorPoly = new float[]{0.0f, -10.0f, 5.5238f, -10.0f, 10.0f, -5.5238f, 10.0f, 0.0f, 10.0f, 5.5238f, 5.5238f, 10.0f, 0.0f, 10.0f, -5.5238f, 10.0f, -10.0f, 5.5238f, -10.0f, 0.0f, -10.0f, -5.5238f, -5.5238f, -10.0f, 0.0f, -10.0f};
            cursorPath.append(cursorCmds, cursorPoly);
            cursorScaledPoly = new float[26];
        }
        if (cursorInnerPath == null || cursorInnerPoly == null) {
            cursorInnerPath = new Path(6, 26);
            cursorInnerPoly = new float[]{0.0f, -6.0f, 3.3143f, -6.0f, 6.0f, -3.3143f, 6.0f, 0.0f, 6.0f, 3.3143f, 3.3143f, 6.0f, 0.0f, 6.0f, -3.3143f, 6.0f, -6.0f, 3.3143f, -6.0f, 0.0f, -6.0f, -3.3143f, -3.3143f, -6.0f, 0.0f, -6.0f};
            cursorInnerPath.append(cursorCmds, cursorInnerPoly);
        }
        if (backgroundPath == null) {
            backgroundPath = new Path(4, 12);
        }
        backgroundPath.clear();
        backgroundPath.appendEllipse(this.centerX - this.x, 123.0f, 2.0f * this.radius, 2.0f * this.radius);
    }

    private void initializeBackgroundTexture() {
        if (this.lineNumbers == 5) {
            if (backgroundTexture5Line == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                backgroundTexture5Line = hWGManager.getBitmap(3, 74, 245);
                this.drawBackgroundTexture(backgroundTexture5Line);
            }
        } else if (backgroundTexture6Line == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            backgroundTexture6Line = hWGManager.getBitmap(3, 74, 245);
            this.drawBackgroundTexture(backgroundTexture6Line);
        }
    }

    private void drawBackgroundTexture(Bitmap bitmap) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        Graphics2D graphics2D = Graphics2D.getInstance();
        Layout layout = hWGManager.getLayout();
        int n = layout.getRowOverall();
        int n2 = layout.getRowHeight();
        int n3 = (6 - this.lineNumbers) * n2 + (6 > this.lineNumbers ? 6 - this.lineNumbers - 1 : 0) * (n - n2);
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(0);
        graphics2D.setStrokeWidth(0.8f);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.setClip(0, n3, 74, 245 - n3);
        graphics2D.strokePath(backgroundPath);
        graphics2D.releaseTarget();
    }

    public void disconnecting() {
        if (this.moveAnimation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.moveAnimation);
            this.moveAnimation = null;
        }
        if (this.waitAnimation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.waitAnimation);
            this.waitAnimation = null;
        }
        this.cursorBarIsVisible = false;
        this.animateNextStep = false;
        super.disconnecting();
    }

    public void render(RedrawContext redrawContext) {
        if (Theme.isEnabled()) {
            if (this.compositeDirty[1]) {
                this.renderRow(redrawContext);
            }
        } else {
            if (this.compositeDirty[0]) {
                this.renderBackground(redrawContext);
            }
            if (this.compositeDirty[1]) {
                this.renderCursor(redrawContext);
            } else {
                this.renderCursor(redrawContext, this.compositeDirty[2], this.compositeDirty[3], this.compositeDirty[4]);
            }
        }
        if (this.compositeDirty[5]) {
            this.renderArrowUp();
        }
        if (this.compositeDirty[6]) {
            this.renderArrowDown();
        }
    }

    /** The cursor of a theme: a plate behind the whole focused row, which glides from row to row. */
    private void renderRow(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[1] == null) {
            this.composites[1] = hWGManager.getStaticComposite(9);
            hWGManager.addDrawable(this.composites[1], HWGManager.COMPOSITE_DEPTH_ROW);
        }
        Composite composite = this.composites[1];
        composite.clearDrawables();
        if (this.showCursor) {
            composite.addDrawable(hWGManager.getPermanentBitmap(Theme.BITMAP_ROW + redrawContext.getSection(), 1), 0);
            composite.setOpacity(this.opacity);
            composite.setPosition(ROW_X, (int)(this.angle + 0.5f));
        }
    }

    private void renderBackground(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getStaticComposite(8);
            hWGManager.addDrawable(this.composites[0], this.depth + 1);
        }
        this.initializeBackgroundTexture();
        Composite composite = this.composites[0];
        composite.clearDrawables();
        if (this.showCursor || this.cursorBarIsVisible) {
            composite.setOpacity(this.opacity);
            composite.setPosition(this.x, this.y + this.height - 245 - 37);
            if (this.lineNumbers == 5) {
                backgroundTexture5Line.setModulateColor(redrawContext.getColor(1));
                composite.addDrawable(backgroundTexture5Line, 0);
            } else {
                backgroundTexture6Line.setModulateColor(redrawContext.getColor(1));
                composite.addDrawable(backgroundTexture6Line, 0);
            }
        }
    }

    private void renderCursor(RedrawContext redrawContext) {
        this.renderCursor(redrawContext, true, true, true);
    }

    private void renderCursor(RedrawContext redrawContext, boolean z, boolean z2, boolean z3) {
        calculateAnglePos(this.angle);
        if (this.composites[1] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[1] = hWGManager.getStaticComposite(9);
            hWGManager.addDrawable(this.composites[1], this.depth);
        }
        if (this.showCursor) {
            Composite composite = this.composites[1];
            composite.setOpacity(this.opacity);
            composite.setPosition((int) ((this.currentPosX - 11.0f) + 0.5f), (int) ((this.currentPosY - 11.0f) + 0.5f));
        }
        if (z2) {
            renderCursorOuter(redrawContext);
        }
        if (z) {
            renderCursorInner(redrawContext);
        }
        if (z3) {
            renderCursorLine(redrawContext);
        }
    }

    private void renderCursorInner(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[2] == null) {
            this.composites[2] = hWGManager.getStaticComposite(10);
            this.composites[1].addDrawable(this.composites[2], this.depth);
        }
        Bitmap bitmap = hWGManager.getStaticBitmap(0);
        Composite composite = this.composites[2];
        composite.clearDrawables();
        if (this.showCursor) {
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(bitmap);
            graphics2D.clear(0);
            graphics2D.getTransform().translate(11.0f, 11.0f);
            graphics2D.getTransform().scale(this.innerScale, this.innerScale);
            graphics2D.setFill(RedrawContext.whitePaint);
            graphics2D.fillPath(cursorInnerPath);
            graphics2D.getTransform().setIdentity();
            graphics2D.releaseTarget();
            composite.setOpacity(this.opacity);
            composite.addDrawable(bitmap, 0);
        }
    }

    private void renderCursorOuter(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[3] == null) {
            this.composites[3] = hWGManager.getStaticComposite(11);
            this.composites[1].addDrawable(this.composites[3], this.depth);
        }
        Bitmap bitmap = hWGManager.getStaticBitmap(1);
        Composite composite = this.composites[3];
        composite.clearDrawables();
        if (this.showCursor) {
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(bitmap);
            graphics2D.clear(0);
            graphics2D.getTransform().translate(11.0f, 11.0f);
            graphics2D.setStroke(RedrawContext.whitePaint);
            graphics2D.setStrokeWidth(2.0f);
            if (this.transparentBackground) {
                graphics2D.strokePath(cursorPath);
            } else {
                graphics2D.setFill(RedrawContext.blackPaint);
                graphics2D.fillAndStrokePath(cursorPath);
            }
            graphics2D.getTransform().setIdentity();
            graphics2D.releaseTarget();
            bitmap.setModulateColor(redrawContext.getColor(1));
            composite.setOpacity(this.opacity);
            composite.addDrawable(bitmap, 0);
        }
    }

    private void renderCursorLine(final RedrawContext redrawContext) {
        final HWGManager hwgManager = super.terminal.getHWGManager();
        if (super.composites[4] == null) {
            super.composites[4] = hwgManager.getStaticComposite(14);
            super.composites[1].addDrawable(super.composites[4], 0);
        }
        if (this.cursorLineTexture == null) {
            this.cursorLineTexture = hwgManager.getStaticBitmap(2);
            final Graphics2D instance = Graphics2D.getInstance();
            instance.bindTarget(this.cursorLineTexture);
            instance.clear(-1);
            instance.releaseTarget();
        }
        final Composite composite = super.composites[4];
        composite.clearDrawables();
        if (super.showCursor) {
            if (Theme.isLight()) {
                this.cursorLineTexture.setModulateColor(Theme.lightColor(-1));
            }
            composite.setOpacity(super.opacity);
            composite.addDrawable(this.cursorLineTexture, 0);
        }
        this.clipCursorLine();
    }

    private void renderArrowUp() {
        if (this.composites[5] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[5] = hWGManager.getStaticComposite(12);
            hWGManager.addDrawable(this.composites[5], 58);
        }
        Composite composite = this.composites[5];
        composite.clearDrawables();
        if (this.arrowUp) {
            composite.setPosition(Theme.isEnabled() ? THEME_ARROW_X : (this.x + this.width) - this.composites[5].getWidth(), this.y);
            composite.setOpacity(this.opacity);
            composite.addDrawable(getBitmap(0), 0);
        }
    }

    private void renderArrowDown() {
        if (this.composites[6] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[6] = hWGManager.getStaticComposite(13);
            hWGManager.addDrawable(this.composites[6], 58);
        }
        Composite composite = this.composites[6];
        composite.clearDrawables();
        if (this.arrowDown) {
            if (Theme.isEnabled()) {
                composite.setPosition(THEME_ARROW_X, this.y + this.height - THEME_ARROW_OVERHANG);
            } else {
                composite.setPosition((this.x + this.width) - this.composites[6].getWidth(), (this.y + this.height) - this.composites[6].getHeight());
            }
            composite.setOpacity(this.opacity);
            composite.addDrawable(getBitmap(1), 0);
        }
    }

    private void clipCursorLine() {
        int n = (int)(85.0f - (this.currentPosX - (float)this.x) - 85.0f + 0.5f);
        this.composites[4].setPosition(n + 11, 11);
        if (this.waitAnimation != null && this.waitAnimation.isAnimating()) {
            this.cursorLineTexture.setPosition((int)this.positionLine[this.position] - n, 0);
        } else {
            this.cursorLineTexture.setPosition(-n, 0);
        }
    }

    public void showCursor(boolean bl) {
        if (bl != this.showCursor) {
            this.setCompositeDirty(1);
            this.setCompositeDirty(0);
            super.showCursor(bl);
        }
    }

    public void showCursorBar(boolean bl) {
        if (bl != this.cursorBarIsVisible) {
            this.setCompositeDirty(0);
        }
        super.showCursorBar(bl);
    }

    private void calculateAnglePos(double d) {
        double d2 = d * (3.141592653589793 / 180);
        if (!this.configParamsSetManually) {
            this.currentPosX = (float)this.centerX + (float)Math.cos(d2) * this.radius;
            this.currentPosY = (float)this.centerY + (float)Math.sin(d2) * this.radius;
        }
    }

    private void setCursorScale(float f) {
        this.setCursorInnerScale(f);
        this.setCursorOuterScale(f);
    }

    private void setCursorOuterScale(float f) {
        for (int i = 0; i < cursorPoly.length; ++i) {
            CursorBarWidgetEvolution.cursorScaledPoly[i] = cursorPoly[i] * f;
        }
        cursorPath.modify(0, 6, cursorScaledPoly, 0);
    }

    private void setCursorInnerScale(float f) {
        this.innerScale = f;
    }

    public int getCursorWidth() {
        return 85;
    }

    private static float getPlace(int n) {
        return Theme.isEnabled() ? FIRST_ROW_Y + n * ROW_OVERALL : CURSOR_POS_ANGLES[n];
    }

    private void startMoveAnimation() {
        this.setCursorInnerScale(this.positionScale[0]);
        float f = CursorBarWidgetEvolution.getPlace(this.oldPosition);
        float f2 = CursorBarWidgetEvolution.getPlace(this.position);
        if (this.moveAnimation == null) {
            this.moveAnimation = this.terminal.getAnimationController().getAnimation();
            this.moveAnimation.addListener(this);
        }
        if (this.moveAnimation.isAnimating()) {
            this.moveAnimation.setTarget(f2);
        } else {
            this.moveAnimation.startDynamicAnimation(f, f2, 1, false, this);
        }
    }

    public void startWaitAnimation(int n) {
        if (this.waitAnimation == null) {
            this.waitAnimation = this.terminal.getAnimationController().getAnimation();
            this.waitAnimation.addListener(this);
        }
        if (!this.waitAnimation.isAnimating()) {
            this.waitType = n;
            this.waitAnimation.startDynamicAnimation(0.0f, 100.0f, 8, true, this);
            if (Theme.isEnabled()) {
                return;
            }
            if (this.composites[4] != null && this.cursorLineTexture != null) {
                this.clipCursorLine();
            } else {
                AbstractWidget.logChannel.log(10000, "CursorBarWidgetEvolution#clipCursorLine composites[COMPOSITE_CURSOR_LINE]: %1, cursorLineTexture: %2", (Object)this.composites[4], (Object)this.cursorLineTexture);
            }
        }
    }

    public void animate(int n, float f) {
        if (n == 1) {
            this.angle = f;
            if (!Theme.isEnabled()) {
                this.cursorScaleAnimated();
            }
            this.setCompositeDirty(1);
        } else {
            Composite composite = null;
            switch (this.waitType) {
                case 0: {
                    composite = this.composites[Theme.isEnabled() ? 1 : 2];
                    if (composite != null) {
                        composite.setOpacity(f);
                    }
                    break;
                }
                case 1: {
                    composite = this.composites[5];
                    if (composite != null) {
                        composite.setOpacity(f);
                    }
                    break;
                }
                case 2: {
                    composite = this.composites[6];
                    if (composite != null) {
                        composite.setOpacity(f);
                    }
                    break;
                }
                default:
            }
        }
    }

    public void animationFinished(int n) {
        if (n == 1) {
            this.calculateEndValues();
            this.setCompositeDirty(1);
        } else {
            Composite composite = null;
            switch (this.waitType) {
                case 0: {
                    composite = this.composites[1];
                    if (Theme.isEnabled() && composite != null) {
                        composite.setOpacity(1.0f);
                    }
                    break;
                }
                case 1: {
                    composite = this.composites[5];
                    if (composite != null) {
                        composite.setOpacity(1.0f);
                    }
                    break;
                }
                case 2: {
                    composite = this.composites[6];
                    if (composite != null) {
                        composite.setOpacity(1.0f);
                    }
                    break;
                }
                default:
            }
        }
    }

    private void cursorScaleAnimated() {
        float f = 1.0f;
        if (this.angle > CURSOR_POS_ANGLES[2]) {
            f -= (this.angle - CURSOR_POS_ANGLES[2]) / 140.0f;
        } else if (this.angle < CURSOR_POS_ANGLES[3]) {
            f -= (CURSOR_POS_ANGLES[3] - this.angle) / 140.0f;
        }
        this.setCursorOuterScale(f);
    }

    private void calculateEndValues() {
        this.angle = CursorBarWidgetEvolution.getPlace(this.position);
        this.setCursorScale(this.positionScale[this.position]);
    }

    static {
        backgroundTexture5Line = null;
        backgroundTexture6Line = null;
        cursorCmds = new byte[]{2, 12, 12, 12, 12, 0};
    }
}

