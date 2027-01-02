/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.tghu.hmi.view.AbstractComboBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractLineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import de.audi.tghu.hmi.view.SharedRessourcenStorage;
import de.audi.tghu.hmi.view.evolution.SharedStorageComboboxTimer;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.a2dg.Paint;
import fi.hybrid.hwg.Drawable;

public class ComboBoxCellWidgetEvolution
extends AbstractComboBoxCellWidget
implements AnimationListener,
SharedStorageComboboxTimer {
    private static final int MAX_HEIGHT_OPEN_COMBOBOX = 300;
    private static final int MAX_WIDTH_OPEN_COMBOBOX = 450;
    private static final int MAX_ROWS_PER_PAGE = 6;
    private static final int GAP_H = 11;
    private static final int ARROW_DOWN_WIDTH = 26;
    private static float[] hookPoly;
    private static final int COMPOSITE_STANDARD = 0;
    private static byte[] arrowDownCmds;
    private static final float ARROW_MOVE_H = 11.0f;
    private static final float ARROW_MOVE_V = 13.0f;
    private static final float HOOK_MOVE_H = 11.0f;
    private static final float HOOK_MOVE_V = 10.0f;
    private static float[] arrowDownArray;
    private static byte[] roundRectCmds;
    private static byte[] openBoxCmds;
    private static float[] openBoxPoly;
    private static float[] roundRectPoly;
    private static Path cursorPath;
    private static Path cursorCenterPath;
    private static Path arrowDownPath;
    private static Path roundRectPath;
    private static Path openBoxPath;
    private static Path hookPath;
    private static final float[][] cursorDistances;
    private Animation animation;
    private Bitmap openMaskTexture = null;
    private Bitmap openPathTexture = null;
    private Composite openComposite = null;
    private Composite openMaskingComposite = null;
    private SharedRessourcenStorage sharedStorage;
    private TextElement closedText = null;
    private TextElement[] openText = null;
    private boolean isCursorAnimating = false;
    private boolean isMorphing = false;
    private boolean openBoxRendered = false;
    private float distance = -1.0f;
    private float ellipticRadiusH;
    private float morphingBoxHeight;
    private int contentWidth = 0;
    private int oldFocusedIndex = -1;
    private int paintStart = 0;
    private int rowOverall;

    public boolean isAnimating() {
        return this.isCursorAnimating || this.isMorphing;
    }

    public void setContent(int[] nArray) {
        super.setContent(nArray);
        this.visibleRowsPerPage = ((AbstractLineWidget)this.parent).getVisibleRowsPerPage();
        this.linesToClear = nArray.length < this.visibleRowsPerPage ? nArray.length : this.visibleRowsPerPage;
        this.openBoxHeight = this.linesToClear * this.rowOverall;
        this.setScrollMarkers();
    }

    public int getContentWidth() {
        int n = 0;
        int n2 = 0;
        if (this.content != null && this.contentChanged && this.screenFactory != null) {
            Font font = this.getFont(this.fontIndex);
            if (this.closedText == null) {
                this.closedText = this.terminal.getHWGManager().getTextElement(font, "", -16777216);
            } else {
                this.closedText.setFont(font);
            }
            for (int i = 0; i < this.content.length; ++i) {
                this.closedText.setString(this.screenFactory.getText(this.content[i]));
                n = this.closedText.getWidth();
                if (!(n2 >= n)) {
                    n2 = n;
                }
            }
            this.contentWidth = 37 + n2 + 22;
            this.contentChanged = false;
        }
        AbstractWidget.logChannel.log(100000000, "ComboBoxCellWidgetEvolution#getContentWidth width: %1", (long)n2);
        return this.contentWidth;
    }

    public void setFocused(int n) {
        this.oldFocusedIndex = this.focusedIndex;
        super.setFocused(n);
        if (this.needsCursorAnimation()) {
            this.startCursorAnimation();
        }
    }

    public void setOpacity(float f) {
        this.opacity = f;
        if (this.openComposite != null) {
            this.openComposite.setOpacity(f);
        }
    }

    public void setOpen(boolean bl) {
        if (this.open != bl) {
            if (this.isCursorAnimating) {
                this.stopCursorAnimation();
            }
            super.setOpen(bl);
            this.startMorphing();
        }
    }

    public boolean isOpening() {
        return this.open && this.isMorphing;
    }

    public void animate(int n, float f) {
        if (this.isMorphing) {
            this.morphingBoxHeight = f;
            this.calculateAnimatedEllipseRadiusH();
        } else {
            this.distance = f;
        }
    }

    public void animationFinished(int n) {
        if (n == 2 && this.isMorphing) {
            AbstractWidget.widgetsActivator.logTimestamp("ComboboxCellWidgetEvolution#morphing finished");
            this.stopMorphing();
        } else if (n == 3 && this.isCursorAnimating) {
            this.stopCursorAnimation();
        }
    }

    public void cleanUp(boolean bl) {
        this.destroyHWGElements(bl);
        super.cleanUp(bl);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        if (this.sharedStorage == null) {
            this.sharedStorage = hMITerminalImpl.getSharedRessourcenStorageManager().getStorage("SharedStorageComboboxTimer", 6, 9, 0);
        }
        this.destroyClosedCompositeElements();
        this.setSharedBitmapsDiry();
        this.rowOverall = hMITerminalImpl.getLayout().getRowOverall();
        this.openBoxHeight = this.linesToClear * this.rowOverall;
        if (this.linesToClear == 6) {
            this.openBoxHeight -= this.rowOverall - hMITerminalImpl.getLayout().getRowHeight();
        }
        this.initialize();
        this.initializePaths();
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        if (this.isMorphing) {
            this.stopMorphing();
        } else if (this.isCursorAnimating) {
            this.stopCursorAnimation();
        }
        if (this.animation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.animation);
            this.animation = null;
        }
        this.clearClosedComposites();
        this.destroyHWGElements(false);
        this.propagateDisconnecting();
        super.setOpen(false);
        super.disconnecting();
    }

    public void render(RedrawContext redrawContext) {
        if (this.isVisible()) {
            if (this.isMorphing) {
                this.renderOpenBox(redrawContext);
            } else if (this.open) {
                if (this.isCursorAnimating && this.openBoxRendered) {
                    this.renderCursor(redrawContext);
                } else {
                    if (!this.openBoxRendered) {
                        this.renderOpenBox(redrawContext);
                    }
                    this.openBoxRendered = true;
                }
            } else {
                this.renderClosedBox(redrawContext);
                this.openBoxCoordinatesSet = false;
                this.openBoxRendered = false;
            }
        }
    }

    protected void destroyHWGElements() {
        this.cleanUp(true);
    }

    protected void initOpenBoxCoordinates() {
        int n = -1;
        if (this.parent.getRole() == 1) {
            n = ((AbstractLineWidget)this.parent).getPageLine();
        } else {
            AbstractWidget.logChannel.log(10000, "ComboBoxCellWidgetEvolution#initOpenBoxCoordinates parent is no menuitem");
        }
        AbstractWidget.logChannel.log(100000000, "ComboBoxCellWidgetEvolution#initOpenBoxCoordinates pageLine: %1 selectedIndex: %2 ", (long)n, (long)this.selectedIndex);
        AbstractWidget.logChannel.log(100000000, "ComboBoxCellWidgetEvolution#initOpenBoxCoordinates content.length: %1 visibleRowsPerPage: %2", (long)this.content.length, (long)this.visibleRowsPerPage);
        this.openBoxY = this.parent.getY();
        if (this.content.length <= this.visibleRowsPerPage) {
            if (n < this.selectedIndex) {
                this.openBoxY -= n * this.rowOverall;
            } else if (this.visibleRowsPerPage - n < this.content.length - this.selectedIndex) {
                int n2 = this.content.length - this.selectedIndex - (this.visibleRowsPerPage - n);
                this.openBoxY -= (n2 + this.selectedIndex) * this.rowOverall;
            } else {
                this.openBoxY -= this.selectedIndex * this.rowOverall;
            }
        } else {
            this.openBoxY -= n * this.rowOverall;
        }
        AbstractWidget.logChannel.log(100000000, "ComboBoxWidget#initOpenBoxCoordinates yOffset %1", (long)this.openBoxY);
        this.openBoxCoordinatesSet = true;
    }

    private float[] getCursorCoordinates() {
        float[] fArray = new float[2];
        openBoxPath.getPointAndTangentOnPath(this.distance, fArray, null);
        return fArray;
    }

    private void buildClosedComposites(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.isEnabled()) {
            if (this.isHighlighted()) {
                Composite composite = this.sharedStorage.getComposite(2);
                if (composite == null) {
                    composite = hWGManager.getComposite(this.width + 1, this.rowOverall);
                    this.calculateClosedBoxPoly();
                    roundRectPath.modify(0, 10, roundRectPoly, 0);
                    composite.setPosition(this.x, 0);
                    this.sharedStorage.storeComposite(2, composite);
                }
                composite.clearDrawables();
                this.buildClosedMaskingTexture();
                this.renderArrow(redrawContext, false);
                this.renderClosedBackground();
                composite.setOpacity(this.opacity);
                this.composites[this.compositeIndex].addDrawable(composite, 0);
            } else {
                Composite composite = this.sharedStorage.getComposite(0);
                if (composite == null) {
                    composite = hWGManager.getComposite(this.width + 1, this.rowOverall);
                    this.calculateClosedBoxPoly();
                    roundRectPath.modify(0, 10, roundRectPoly, 0);
                    composite.setPosition(this.x, 0);
                    this.sharedStorage.storeComposite(0, composite);
                }
                composite.clearDrawables();
                this.buildClosedMaskingTexture();
                this.renderArrow(redrawContext, false);
                this.renderClosedBackground();
                composite.setOpacity(this.opacity);
                this.composites[this.compositeIndex].addDrawable(composite, 0);
            }
        } else {
            Composite composite = this.sharedStorage.getComposite(1);
            if (composite == null) {
                composite = hWGManager.getComposite(this.width + 1, this.rowOverall);
                this.calculateClosedBoxPoly();
                roundRectPath.modify(0, 10, roundRectPoly, 0);
                composite.setPosition(this.x, 0);
                this.sharedStorage.storeComposite(1, composite);
            }
            composite.clearDrawables();
            this.buildClosedMaskingTexture();
            this.renderArrow(redrawContext, false);
            this.renderClosedBackground();
            composite.setOpacity(this.opacity);
            this.composites[this.compositeIndex].addDrawable(composite, 0);
        }
    }

    private float calculateAnimatedEllipseRadiusH() {
        this.ellipticRadiusH = Theme.isEnabled() ? 0.01f : 0.5f + (6.0f * (float)this.rowOverall - this.morphingBoxHeight) / (5.0f * (float)this.rowOverall);
        return this.ellipticRadiusH;
    }

    private void calculateAnimatedOpenBoxPoly() {
        ComboBoxCellWidgetEvolution.openBoxPoly[0] = 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[1] = 0.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[2] = (float)this.width - 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[3] = 0.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[4] = 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[5] = 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[6] = 0.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[7] = this.width;
        ComboBoxCellWidgetEvolution.openBoxPoly[8] = 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[9] = this.width;
        ComboBoxCellWidgetEvolution.openBoxPoly[10] = this.morphingBoxHeight - 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[11] = 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[12] = 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[13] = 0.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[14] = (float)this.width - 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[15] = this.morphingBoxHeight;
        ComboBoxCellWidgetEvolution.openBoxPoly[16] = 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[17] = this.morphingBoxHeight;
        ComboBoxCellWidgetEvolution.openBoxPoly[18] = this.ellipticRadiusH;
        ComboBoxCellWidgetEvolution.openBoxPoly[19] = 3.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[20] = 0.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[21] = 5.0f;
        ComboBoxCellWidgetEvolution.openBoxPoly[22] = 0.0f;
    }

    private void calculateClosedBoxPoly() {
        int n = this.terminal.getLayout().getRowHeight() - 1;
        ComboBoxCellWidgetEvolution.roundRectPoly[0] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[1] = 0.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[2] = (float)this.width - 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[3] = 0.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[4] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[5] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[6] = 0.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[7] = this.width;
        ComboBoxCellWidgetEvolution.roundRectPoly[8] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[9] = this.width;
        ComboBoxCellWidgetEvolution.roundRectPoly[10] = (float)n - 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[11] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[12] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[13] = 0.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[14] = (float)this.width - 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[15] = n;
        ComboBoxCellWidgetEvolution.roundRectPoly[16] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[17] = n;
        ComboBoxCellWidgetEvolution.roundRectPoly[18] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[19] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[20] = 0.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[21] = 0.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[22] = (float)n - 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[23] = 0.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[24] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[25] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[26] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[27] = 0.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[28] = 5.0f;
        ComboBoxCellWidgetEvolution.roundRectPoly[29] = 0.0f;
    }

    private float calculateDistance(int n) {
        float f = openBoxPath.getLength();
        if (this.isMorphing) {
            float f2 = f - (float)((double)(2.0f * ((float)this.width - 10.0f) + (this.morphingBoxHeight - 5.0f)) + 3.141592653589793 * 5);
            float f3 = f2 / (float)this.linesToClear;
            return f - (float)n * f3 - 0.5f * f3;
        }
        return f - cursorDistances[this.linesToClear - 2][n];
    }

    private float calculateMorphingHookTransform() {
        final float n = (float)(super.parent.getY() - (super.openBoxY + super.selectedIndex % super.visibleRowsPerPage * this.rowOverall));
        return n - n * (this.morphingBoxHeight - this.rowOverall) / (super.openBoxHeight - this.rowOverall);
    }

    private float calculateMorphingImageTransform() {
        final float n = (float)(-(super.selectedIndex % super.visibleRowsPerPage * this.rowOverall));
        return n - n * (this.morphingBoxHeight - this.rowOverall) / (super.openBoxHeight - this.rowOverall);
    }

    private float calculateMorphingOffset() {
        float f = this.parent.getY() - this.openBoxY;
        if (Math.abs(f) < 1.0E-7f) {
            return 0.0f;
        }
        if (Math.abs(this.morphingBoxHeight - (float)this.rowOverall) < 1.0E-7f) {
            return f;
        }
        return f - f / (float)(this.openBoxHeight - this.rowOverall) * (this.morphingBoxHeight - (float)this.rowOverall);
    }

    private void clearClosedComposites() {
        this.sharedStorage.clearComposite(0);
        this.sharedStorage.clearComposite(2);
        this.sharedStorage.clearComposite(1);
    }

    private void destroyClosedCompositeElements() {
        this.sharedStorage.destroyComposite(0);
        this.sharedStorage.destroyComposite(2);
        this.sharedStorage.destroyComposite(1);
    }

    private void setSharedBitmapsDiry() {
        this.sharedStorage.setBitmapDirty(4, true);
        this.sharedStorage.setBitmapDirty(1, true);
        this.sharedStorage.setBitmapDirty(3, true);
        this.sharedStorage.setBitmapDirty(2, true);
        this.sharedStorage.setBitmapDirty(5, true);
    }

    private void destroyHWGElements(boolean bl) {
        this.destroyOpenElements();
        if (this.checkComposites()) {
            this.composites[0].clearDrawables();
        }
        if (bl) {
            this.destroySharedRessources();
            this.destroyTextElements();
        }
    }

    private void destroyOpenElements() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.openComposite != null) {
            this.openComposite.clearDrawables();
            hWGManager.destroyDrawable(this.openComposite);
            this.openComposite = null;
        }
        if (this.openMaskingComposite != null) {
            this.openMaskingComposite.clearDrawables();
            this.openMaskingComposite.setMask(null);
            hWGManager.destroyDrawable(this.openMaskingComposite);
            this.openMaskingComposite = null;
        }
        if (this.openMaskTexture != null) {
            hWGManager.destroyDrawable(this.openMaskTexture);
            this.openMaskTexture = null;
        }
        if (this.openPathTexture != null) {
            hWGManager.destroyDrawable(this.openPathTexture);
            this.openPathTexture = null;
        }
    }

    private void destroyTextElements() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.closedText != null) {
            hWGManager.destroyDrawable(this.closedText);
            this.closedText = null;
        }
        if (this.openText != null) {
            for (int i = 0; i < this.openText.length; ++i) {
                if (this.openText[i] != null) {
                    hWGManager.destroyDrawable(this.openText[i]);
                }
            }
            this.openText = null;
        }
    }

    private void destroySharedRessources() {
        this.destroyClosedCompositeElements();
        this.sharedStorage.destroyBitmap(4);
        this.sharedStorage.destroyBitmap(1);
        this.sharedStorage.destroyBitmap(3);
        this.sharedStorage.destroyBitmap(2);
        this.sharedStorage.destroyBitmap(5);
        this.sharedStorage.destroyComposite(3);
        this.sharedStorage.destroyComposite(4);
        this.sharedStorage.destroyBitmap(8);
        this.sharedStorage.destroyComposite(5);
        this.sharedStorage.destroyComposite(5);
        this.sharedStorage.destroyBitmap(0);
        this.sharedStorage.destroyBitmap(6);
        this.sharedStorage.destroyBitmap(7);
    }

    private void initialize() {
        this.visibleRowsPerPage = ((AbstractLineWidget)this.parent).getVisibleRowsPerPage();
        if (this.animation == null) {
            this.animation = this.terminal.getAnimationController().getAnimation();
            this.animation.addListener(this);
        }
        this.openBoxRendered = false;
        this.isCursorAnimating = false;
        this.isMorphing = false;
    }

    private void initializePaths() {
        if (hookPath == null || hookPoly == null) {
            hookPath = new Path(16, 30);
            hookPoly = new float[]{12.0f, 15.0f, 13.0f, 14.5f, 15.0f, 15.0f, 16.5f, 19.5f, 17.0f, 20.0f, 18.5f, 20.0f, 30.0f, 10.0f, 30.5f, 11.5f, 30.0f, 13.0f, 24.0f, 19.5f, 16.7f, 26.0f, 15.0f, 26.5f, 12.5f, 22.0f, 12.2f, 20.0f, 11.0f, 17.0f};
            hookPath.appendPolygon(hookPoly, true);
        }
        if (arrowDownPath == null || arrowDownCmds == null || arrowDownArray == null) {
            arrowDownPath = new Path(4, 8);
            arrowDownCmds = new byte[]{2, 4, 20, 4, 20, 4, 20};
            arrowDownArray = new float[]{13.0f, 13.0f, 35.0f, 13.0f, 5.0f, 5.0f, 0.0f, 37.0f, 15.0f, 25.0f, 35.0f, 5.0f, 5.0f, 0.0f, 23.0f, 35.0f, 11.0f, 15.0f, 5.0f, 5.0f, 0.0f, 13.0f, 13.0f};
            if (Theme.isEnabled()) {
                arrowDownPath.appendPolygon(new float[]{15.0f, 19.0f, 23.0f, 27.0f, 31.0f, 19.0f}, false);
            } else {
                arrowDownPath.append(arrowDownCmds, arrowDownArray);
            }
        }
        if (roundRectPath == null || roundRectCmds == null || roundRectPoly == null) {
            roundRectPath = new Path(10, 30);
            roundRectCmds = new byte[]{2, 4, 20, 4, 20, 4, 20, 4, 20, 0};
            roundRectPoly = new float[30];
            roundRectPath.append(roundRectCmds, roundRectPoly);
        }
        if (openBoxPath == null || openBoxCmds == null || openBoxPoly == null) {
            openBoxPath = new Path(7, 30);
            openBoxCmds = new byte[]{2, 4, 20, 4, 20, 4, 20};
            openBoxPoly = new float[30];
            openBoxPath.append(openBoxCmds, openBoxPoly);
        }
        if (cursorPath == null) {
            cursorPath = new Path(4, 12);
            cursorPath.appendEllipse(20.0f, 20.0f, 20.0f, 20.0f);
        }
        if (cursorCenterPath == null) {
            cursorCenterPath = new Path(4, 12);
            cursorCenterPath.appendEllipse(20.0f, 20.0f, 14.0f, 14.0f);
        }
    }

    private boolean needsCursorAnimation() {
        // stock shows the focus with the ball on the frame; a theme has none and moves the highlight
        if (Theme.isEnabled() || this.oldFocusedIndex / this.visibleRowsPerPage != this.focusedIndex / this.visibleRowsPerPage) {
            this.openBoxRendered = false;
        }
        return this.openBoxRendered;
    }

    private void positionArrow() {
        Composite composite = this.sharedStorage.getComposite(3);
        if (this.isMorphing) {
            composite.setPosition(50, (this.selectedIndex - this.paintStart) % this.visibleRowsPerPage * this.rowOverall + (int)(this.calculateMorphingHookTransform() + 0.5f));
            if (this.open) {
                composite.setOpacity(1.0f - this.animation.getProgress());
            } else {
                composite.setOpacity(this.animation.getProgress());
            }
        } else if (this.open) {
            composite.setPosition(50, (this.selectedIndex - this.paintStart) % this.visibleRowsPerPage * this.rowOverall);
            composite.setOpacity(0.0f);
        }
    }

    private void prepareOpenBox(RedrawContext redrawContext) {
        if (!this.openBoxCoordinatesSet) {
            this.initOpenBoxCoordinates();
        }
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.openComposite == null) {
            this.openComposite = hWGManager.getComposite(this.rightPosition - this.leftPosition + 60, this.openBoxHeight + 10);
            hWGManager.addDrawable(this.openComposite, 50);
        }
        this.openComposite.setPosition(this.parent.getX() + this.x - 50, this.openBoxY);
        this.openComposite.setOpacity(this.opacity);
        this.openComposite.clearDrawables();
        if (this.openMaskingComposite == null) {
            this.openMaskingComposite = hWGManager.getComposite(this.rightPosition - this.leftPosition + 60, this.openBoxHeight + 10);
        }
        this.openComposite.addDrawable(this.openMaskingComposite, 0);
        this.openMaskingComposite.setPosition(0, 0);
        this.openMaskingComposite.clearDrawables();
        Composite composite = this.sharedStorage.getComposite(3);
        if (composite == null) {
            this.renderArrow(redrawContext, true);
            composite = this.sharedStorage.getComposite(3);
        }
        this.openComposite.addDrawable(composite, 0);
        this.calculateAnimatedOpenBoxPoly();
        openBoxPath.modify(0, 7, openBoxPoly, 0);
    }

    private void releaseOpenElements() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.openComposite != null) {
            this.openComposite.clearDrawables();
            hWGManager.releaseDrawable(this.openComposite);
            hWGManager.destroyDrawable(this.openComposite);
            this.openComposite = null;
        }
    }

    private void renderArrow(RedrawContext redrawContext, boolean bl) {
        if (this.isEnabled()) {
            if (this.isHighlighted() || bl) {
                Bitmap bitmap = this.sharedStorage.getBitmap(6);
                if (bitmap == null) {
                    bitmap = this.terminal.getHWGManager().getBitmap(3, 40, 40);
                    this.renderArrowDownTexture(redrawContext, bitmap, true);
                    this.sharedStorage.storeBitmap(6, bitmap);
                }
                if (Theme.isLight()) {
                    bitmap.setModulateColor(Theme.lightColor(-1));
                }
                Composite composite;
                if ((composite = this.sharedStorage.getComposite(3)) == null) {
                    composite = this.terminal.getHWGManager().getComposite(40, 40);
                    this.sharedStorage.storeComposite(3, composite);
                    composite.addDrawable(bitmap, -1);
                }
                if (this.isHighlighted()) {
                    this.sharedStorage.getComposite(2).addDrawable(bitmap, 0);
                }
            } else {
                Bitmap bitmap = this.sharedStorage.getBitmap(5);
                if (bitmap == null) {
                    bitmap = this.terminal.getHWGManager().getBitmap(3, 40, 40);
                    this.renderArrowDownTexture(redrawContext, bitmap, false);
                    this.sharedStorage.storeBitmap(5, bitmap);
                } else if (this.sharedStorage.isBitmapDirty(5)) {
                    this.renderArrowDownTexture(redrawContext, bitmap, false);
                    this.sharedStorage.setBitmapDirty(5, false);
                }
                if (Theme.isLight()) {
                    bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState()));
                }
                this.composites[0].addDrawable(bitmap, -1);
                bitmap.setPosition(this.x, 0);
            }
        } else {
            Bitmap bitmap = this.sharedStorage.getBitmap(7);
            if (bitmap == null) {
                bitmap = this.terminal.getHWGManager().getBitmap(3, 40, 40);
                this.renderArrowDownTexture(redrawContext, bitmap, false);
                this.sharedStorage.storeBitmap(7, bitmap);
            }
            if (Theme.isLight()) {
                bitmap.setModulateColor(redrawContext.getColor(this.getCurrentVisState()));
            }
            this.sharedStorage.getComposite(1).addDrawable(bitmap, -1);
        }
    }

    private void renderArrowDownTexture(final RedrawContext redrawContext, final Bitmap bitmap, final boolean b) {
        final Graphics2D instance = Graphics2D.getInstance();
        instance.bindTarget(bitmap);
        instance.clear(0);
        if (Theme.isEnabled()) {
            instance.setStroke(RedrawContext.whitePaint);
            instance.setStrokeWidth(2.5f);
            instance.strokePath(ComboBoxCellWidgetEvolution.arrowDownPath);
        } else {
            instance.setFill(RedrawContext.whitePaint);
            instance.fillPath(ComboBoxCellWidgetEvolution.arrowDownPath);
        }
        instance.releaseTarget();
        SolidPaint solidPaint;
        if (b) {
            solidPaint = RedrawContext.whitePaint;
        }
        else {
            solidPaint = redrawContext.getPaint(this.getCurrentVisState());
        }
        bitmap.setModulateColor(solidPaint.getColor());
    }

    private void renderClosedBackground() {
        Bitmap bitmap = this.getBitmap(this.getCurrentVisState());
        bitmap.setPosition(0, 0);
        if (this.isEnabled()) {
            if (this.isHighlighted()) {
                this.sharedStorage.getComposite(2).addDrawable(bitmap, 1);
            } else {
                this.sharedStorage.getComposite(0).addDrawable(bitmap, 1);
            }
        } else {
            this.sharedStorage.getComposite(1).addDrawable(bitmap, 1);
        }
    }

    private void renderClosedBox(RedrawContext redrawContext) {
        AbstractWidget.logChannel.log(100000000, "ComboBoxCellWidgetEvolution#paintClosedBox: width: %1", (long)this.width);
        if (!this.checkComposites()) {
            AbstractWidget.logChannel.log(10000, "ComboBoxCellWidgetEvolution#paintClosedBox: there's no composite from parent to paint on.");
            return;
        }
        if (this.isCompositeDirty()) {
            this.buildClosedComposites(redrawContext);
            this.renderClosedBoxPath(redrawContext);
            this.renderSelectedContent(redrawContext);
        }
    }

    private void renderClosedBoxPath(RedrawContext redrawContext) {
        if (this.isEnabled()) {
            if (this.isHighlighted()) {
                Bitmap bitmap = this.sharedStorage.getBitmap(3);
                if (bitmap == null) {
                    bitmap = this.terminal.getHWGManager().getBitmap(3, 450, 45);
                    this.renderClosedPathTexture(bitmap);
                    this.sharedStorage.storeBitmap(3, bitmap);
                    this.sharedStorage.setBitmapDirty(3, false);
                } else if (this.sharedStorage.isBitmapDirty(3)) {
                    this.renderClosedPathTexture(bitmap);
                    this.sharedStorage.setBitmapDirty(3, false);
                }
                if (Theme.isLight()) {
                    bitmap.setModulateColor(Theme.lightColor(-1));
                }
                bitmap.setPosition(this.x, 0);
                this.composites[0].addDrawable(bitmap, -1);
            } else {
                Bitmap bitmap = this.sharedStorage.getBitmap(1);
                if (bitmap == null) {
                    bitmap = this.terminal.getHWGManager().getBitmap(3, 450, 45);
                    this.renderClosedPathTexture(bitmap);
                    SolidPaint solidPaint = redrawContext.getPaint(this.getCurrentVisState());
                    int n = solidPaint.getColor() - -1375731712;
                    bitmap.setModulateColor(n);
                    this.sharedStorage.storeBitmap(1, bitmap);
                    this.sharedStorage.setBitmapDirty(1, false);
                } else if (this.sharedStorage.isBitmapDirty(1)) {
                    this.renderClosedPathTexture(bitmap);
                    SolidPaint solidPaint = redrawContext.getPaint(this.getCurrentVisState());
                    int n = solidPaint.getColor() - -1375731712;
                    bitmap.setModulateColor(n);
                    this.sharedStorage.setBitmapDirty(1, false);
                }
                bitmap.setPosition(this.x, 0);
                this.composites[0].addDrawable(bitmap, -1);
            }
        } else {
            Bitmap bitmap = this.sharedStorage.getBitmap(2);
            if (bitmap == null) {
                bitmap = this.terminal.getHWGManager().getBitmap(3, 450, 45);
                this.renderClosedPathTexture(bitmap);
                SolidPaint solidPaint = redrawContext.getPaint(this.getCurrentVisState());
                int n = solidPaint.getColor() - -1375731712;
                bitmap.setModulateColor(n);
                this.sharedStorage.storeBitmap(2, bitmap);
                this.sharedStorage.setBitmapDirty(2, false);
            } else if (this.sharedStorage.isBitmapDirty(2)) {
                this.renderClosedPathTexture(bitmap);
                this.sharedStorage.setBitmapDirty(2, false);
            }
            bitmap.setPosition(this.x, 0);
            this.composites[0].addDrawable(bitmap, -1);
        }
    }

    private void renderClosedPathTexture(Bitmap bitmap) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.getTransform().translate(0.5f, 0.5f);
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(0);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.strokePath(roundRectPath);
        graphics2D.releaseTarget();
        graphics2D.getTransform().setIdentity();
    }

    private void buildClosedMaskingTexture() {
        Bitmap mask = this.sharedStorage.getBitmap(4);
        if (mask == null) {
            mask = super.terminal.getHWGManager().getBitmap(3, 450, 45);
            this.renderClosedMaskingTexture(mask);
            this.sharedStorage.storeBitmap(4, mask);
            this.sharedStorage.setBitmapDirty(4, false);
        }
        else if (this.sharedStorage.isBitmapDirty(4)) {
            this.calculateClosedBoxPoly();
            this.renderClosedMaskingTexture(mask);
            this.sharedStorage.setBitmapDirty(4, false);
        }
        mask.setPosition(0, 0);
        final Composite composite = this.sharedStorage.getComposite(0);
        if (composite != null) {
            composite.setMask(mask);
        }
        final Composite composite2 = this.sharedStorage.getComposite(2);
        if (composite2 != null) {
            composite2.setMask(mask);
        }
        final Composite composite3 = this.sharedStorage.getComposite(1);
        if (composite3 != null) {
            composite3.setMask(mask);
        }
    }

    private void renderClosedMaskingTexture(Bitmap bitmap) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.getTransform().translate(0.5f, 0.5f);
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(0);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.fillAndStrokePath(roundRectPath);
        graphics2D.releaseTarget();
        graphics2D.getTransform().setIdentity();
    }

    private void renderCursor(RedrawContext redrawContext) {
        Bitmap bitmap = this.sharedStorage.getBitmap(8);
        if (bitmap == null) {
            bitmap = this.renderCursorTexture();
            this.sharedStorage.storeBitmap(8, bitmap);
        }
        Composite composite;
        if ((composite = this.sharedStorage.getComposite(4)) == null) {
            composite = this.terminal.getHWGManager().getComposite(40, 40);
            composite.addDrawable(bitmap, 0);
            this.sharedStorage.storeComposite(4, composite);
        }
        if (!this.openBoxRendered) {
            this.distance = this.calculateDistance(this.focusedIndex % this.visibleRowsPerPage);
            this.openComposite.addDrawable(composite, -3);
        }
        float[] fArray = this.getCursorCoordinates();
        if (this.isMorphing) {
            composite.setPosition((int)(50.0f + fArray[0] - 20.0f + 0.5f), (int)(fArray[1] - 20.0f + this.calculateMorphingOffset() + 0.5f));
            if (this.open) {
                composite.setOpacity(this.animation.getProgress());
            } else {
                composite.setOpacity(1.0f - this.animation.getProgress());
            }
        } else {
            composite.setOpacity(1.0f);
            composite.setPosition((int)(50.0f + fArray[0] + 0.5f - 20.0f), (int)(fArray[1] + 0.5f - 20.0f));
        }
    }

    private Bitmap renderCursorTexture() {
        Bitmap bitmap = this.terminal.getHWGManager().getBitmap(1, 40, 40);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(0);
        if (!Theme.isEnabled()) {
            graphics2D.setFill(RedrawContext.blackPaint);
            graphics2D.setStroke(RedrawContext.whitePaint);
            graphics2D.setStrokeWidth(2.0f);
            graphics2D.fillAndStrokePath(cursorPath);
            graphics2D.setFill(RedrawContext.whitePaint);
            graphics2D.fillPath(cursorCenterPath);
        }
        graphics2D.releaseTarget();
        return bitmap;
    }

    private void renderHook() {
        int n = 50;
        int n2;
        if (this.isMorphing) {
            n2 = 5 + (this.selectedIndex - this.paintStart) % this.visibleRowsPerPage * this.rowOverall + (int)this.calculateMorphingHookTransform();
        } else {
            n2 = 5 + (this.selectedIndex - this.paintStart) % this.visibleRowsPerPage * this.rowOverall;
        }
        Bitmap bitmap = this.sharedStorage.getBitmap(0);
        if (bitmap == null) {
            bitmap = this.renderHookTexture();
            this.sharedStorage.storeBitmap(0, bitmap);
        }
        if (Theme.isLight()) {
            bitmap.setModulateColor(Theme.lightColor(-1));
        }
        Composite composite = this.sharedStorage.getComposite(5);
        if (composite == null) {
            composite = this.terminal.getHWGManager().getComposite(40, 40);
            this.sharedStorage.storeComposite(5, composite);
            composite.addDrawable(bitmap, 0);
        }
        this.openComposite.addDrawable(composite, 0);
        composite.setPosition(n, n2);
        if (this.isMorphing) {
            if (this.open) {
                composite.setOpacity(this.animation.getProgress());
            } else {
                composite.setOpacity(1.0f - this.animation.getProgress());
            }
        } else {
            composite.setOpacity(1.0f);
        }
    }

    private Bitmap renderHookTexture() {
        Bitmap bitmap = this.terminal.getHWGManager().getBitmap(3, 40, 40);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(0);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.fillPath(hookPath);
        graphics2D.releaseTarget();
        return bitmap;
    }

    private void renderOpenBackgroundBitmap() {
        Bitmap bitmap = this.getBitmap(0);
        bitmap.setPosition(0, (int)(this.calculateMorphingImageTransform() + this.calculateMorphingOffset() + 0.5f + 1.0f));
        this.openMaskingComposite.addDrawable(bitmap, 2);
    }

    private void renderOpenBox(RedrawContext redrawContext) {
        this.prepareOpenBox(redrawContext);
        this.renderOpenMaskingTexture();
        this.renderOpenPath(redrawContext);
        this.renderOpenBackgroundBitmap();
        this.renderOpenHighlightedBitmap(redrawContext);
        this.renderOpenContent(redrawContext);
        this.positionArrow();
        this.renderHook();
        this.renderCursor(redrawContext);
    }

    private void renderOpenContent(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        Font font = redrawContext.getFont(this.fontIndex);
        int n2 = redrawContext.getColor(this.getCurrentVisState());
        int n3 = this.terminal.getStringUtility().calculateBaselineY(this.height, font, 5);
        TextElement textElement = null;
        this.paintStart = this.focusedIndex / this.visibleRowsPerPage * this.visibleRowsPerPage;
        int n4 = this.paintStart + this.visibleRowsPerPage;
        if (this.openText == null) {
            this.openText = new TextElement[6];
            for (int n = 0; n < 6; ++n) {
                this.openText[n] = hWGManager.getTextElement(font, "", -16777216);
            }
        } else {
            for (int n = 0; n < 6; ++n) {
                this.openText[n].setFont(font);
            }
        }
        for (int n = this.paintStart; n < this.content.length && n < n4; ++n) {
            textElement = this.openText[n - this.paintStart];
            if (!this.openBoxRendered) {
                textElement.setString(this.screenFactory.getText(this.content[n]));
            }
            textElement.setPosition(98, (int)(this.calculateMorphingImageTransform() + this.calculateMorphingOffset() + (float)n3 + (float)(n % this.visibleRowsPerPage * this.rowOverall) + 0.5f));
            if (n == this.focusedIndex) {
                textElement.setColor(Theme.lightColor(-1));
            } else {
                textElement.setColor(n2);
            }
            this.openMaskingComposite.addDrawable(textElement, -3);
        }
    }

    private void renderOpenHighlightedBitmap(RedrawContext redrawContext) {
        Bitmap bitmap = this.getBitmap(3);
        bitmap.setPosition(0, (int)((float)(this.focusedIndex % this.visibleRowsPerPage * this.rowOverall) + this.calculateMorphingImageTransform() + this.calculateMorphingOffset() + 0.5f + 1.0f));
        this.openMaskingComposite.addDrawable(bitmap, 1);
    }

    private void renderOpenMaskingTexture() {
        if (this.openMaskTexture == null) {
            this.openMaskTexture = this.terminal.getHWGManager().getBitmap(3, 450, 300);
        }
        this.openMaskTexture.setPosition(0, 0);
        this.openMaskingComposite.setMask(this.openMaskTexture);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.getTransform().translate(50.5f, this.calculateMorphingOffset() + 0.5f);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.setStrokeWidth(1.0f);
        graphics2D.bindTarget(this.openMaskTexture);
        graphics2D.clear(0);
        graphics2D.fillAndStrokePath(openBoxPath);
        graphics2D.releaseTarget();
        graphics2D.getTransform().setIdentity();
    }

    private void renderOpenPath(RedrawContext redrawContext) {
        if (this.openPathTexture == null) {
            this.openPathTexture = this.terminal.getHWGManager().getBitmap(3, 450, 300);
        }
        if (Theme.isLight()) {
            this.openPathTexture.setModulateColor(Theme.lightColor(-1));
        }
        this.openPathTexture.setPosition(0, 0);
        this.openComposite.addDrawable(this.openPathTexture, -1);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.getTransform().translate(50.5f, this.calculateMorphingOffset() + 0.5f);
        graphics2D.bindTarget(this.openPathTexture);
        graphics2D.clear(0);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.setStrokeWidth(1.0f);
        graphics2D.strokePath(openBoxPath);
        graphics2D.releaseTarget();
        graphics2D.getTransform().setIdentity();
    }

    private void renderSelectedContent(RedrawContext redrawContext) {
        if (this.content != null && this.content.length > 0) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            Font font = redrawContext.getFont(this.fontIndex);
            int n = this.terminal.getStringUtility().calculateBaselineY(this.height, font, 5);
            String string = this.screenFactory.getText(this.content[this.selectedIndex]);
            if (this.closedText == null) {
                this.closedText = hWGManager.getTextElement(font, string, redrawContext.getColor(this.getCurrentVisState()));
            } else {
                this.closedText.setFont(font);
                this.closedText.setString(string);
                this.closedText.setColor(redrawContext.getColor(this.getCurrentVisState()));
            }
            this.closedText.setPosition(this.x + 26 + 22, n);
            this.composites[0].addDrawable(this.closedText, -1);
        } else {
            AbstractWidget.logChannel.log(1000000, "ComboBoxCellWidgetEvolution#renderClosedBox: combo box is empty");
        }
    }

    private void startCursorAnimation() {
        if (this.isMorphing) {
            this.stopMorphing();
        }
        if (this.animation == null) {
            this.animation = this.terminal.getAnimationController().getAnimation();
            this.animation.addListener(this);
        }
        float f = this.calculateDistance(this.focusedIndex % this.visibleRowsPerPage);
        if (this.animation.isAnimating()) {
            this.animation.setTarget(f);
        } else {
            float f2 = this.calculateDistance(this.oldFocusedIndex % this.visibleRowsPerPage);
            this.animation.startDynamicAnimation(f2, f, 3, false, this);
        }
        this.isCursorAnimating = true;
    }

    private void startMorphing() {
        if (this.isCursorAnimating) {
            this.stopCursorAnimation();
        }
        if (this.openBoxRendered) {
            this.openBoxRendered = false;
        }
        if (this.animation == null) {
            this.animation = this.terminal.getAnimationController().getAnimation();
            this.animation.addListener(this);
        }
        if (this.isMorphing) {
            if (this.open) {
                this.animation.setFading(false);
                this.animation.setTarget(this.openBoxHeight);
            } else {
                this.animation.setFading(true);
                this.animation.setTarget(this.rowOverall);
            }
        } else {
            this.isMorphing = true;
            if (this.open) {
                this.animation.startDynamicAnimation(this.rowOverall, this.openBoxHeight, 2, false, this);
                this.morphingBoxHeight = this.rowOverall;
            } else {
                AbstractWidget.widgetsActivator.logTimestamp("ComboboxCellWidgetEvolution#morphing start towards closed");
                this.animation.startDynamicAnimation(this.openBoxHeight, this.rowOverall, 2, true, this);
                this.morphingBoxHeight = this.openBoxHeight;
            }
        }
    }

    private void stopCursorAnimation() {
        if (this.animation != null && this.animation.isAnimating()) {
            this.animation.stopAnimation();
        }
        this.isCursorAnimating = false;
    }

    private void stopMorphing() {
        if (this.animation != null && this.animation.isAnimating()) {
            this.animation.stopAnimation();
        }
        if (!this.open) {
            this.releaseOpenElements();
            this.destroyOpenElements();
            Bitmap bitmap = this.getBitmap(3);
            bitmap.setPosition(0, 0);
        }
        this.isMorphing = false;
    }

    public void setBounds(int n, int n2, int n3, int n4) {
        int n5 = this.width;
        super.setBounds(n, n2, n3, n4);
        this.handleWidthChange(n5);
    }

    private void handleWidthChange(int n) {
        if (n != this.width) {
            this.releaseOpenElements();
            this.destroyOpenElements();
            this.openBoxCoordinatesSet = false;
            this.openBoxRendered = false;
        }
        Composite composite = this.sharedStorage.getComposite(2);
        Composite composite2 = this.sharedStorage.getComposite(0);
        Composite composite3 = this.sharedStorage.getComposite(1);
        if (composite != null && composite.getWidth() != this.width + 1 || composite2 != null && composite2.getWidth() != this.width + 1 || composite3 != null && composite3.getWidth() != this.width + 1) {
            this.destroyClosedCompositeElements();
            this.sharedStorage.setBitmapDirty(4, true);
            this.sharedStorage.setBitmapDirty(3, true);
            this.sharedStorage.setBitmapDirty(1, true);
            this.sharedStorage.setBitmapDirty(2, true);
        }
    }

    public void setVisible(boolean bl) {
        if (this.isVisible() && !bl) {
            this.releaseOpenElements();
            this.clearClosedComposites();
        }
        super.setVisible(bl);
    }

    static {
        cursorDistances = new float[5][6];
        ComboBoxCellWidgetEvolution.cursorDistances[0][0] = 32.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[0][1] = 85.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[1][0] = 32.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[1][1] = 84.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[1][2] = 137.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[2][0] = 31.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[2][1] = 84.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[2][2] = 135.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[2][3] = 187.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[3][0] = 31.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[3][1] = 82.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[3][2] = 134.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[3][3] = 184.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[3][4] = 236.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[4][0] = 29.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[4][1] = 80.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[4][2] = 131.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[4][3] = 180.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[4][4] = 231.0f;
        ComboBoxCellWidgetEvolution.cursorDistances[4][5] = 282.0f;
    }
}

