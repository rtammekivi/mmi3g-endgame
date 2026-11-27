/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractRotaryWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.evolution.RotaryWidgetArrowRendererEvolution;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;

public class RotaryWidgetEvolution
extends AbstractRotaryWidget {
    private static final float ANGLE_OF_CORNERS_TO_LINE = 5.0f;
    private static final int SHADOW_BITMAP_OFFSET = 4;
    private static final float MED_MARKER_RADIUS_OFFSET = 1.0f;
    private static final float MARKER_ANGLE_OF_CORNERS_TO_LINE = 4.0f;
    private float[] pointOnPath = new float[2];
    private Path medMarkerPath = null;
    private static byte[] scaleCircleCmds = new byte[]{2, 12, 12, 12, 12, 0};
    private Path scaleLeftPath = null;
    private Path scaleMedialPath = null;
    private Path scaleRightPath = null;
    private Path scaleBoldLeftPath = null;
    private Path scaleBoldRightPath = null;
    private Path scaleInnerCircle;
    private Path scaleOuterCircle;
    private Path scaleMedMarkerOuterCircle;
    private float[] scaleInnerCirclePoly;
    private float[] scaleOuterCirclePoly;
    private float[] scaleMedMarkerOuterCirclePoly;
    private float[] medMarkerPoly = null;
    private Bitmap scaleTexture = null;
    private SolidPaint scaleLeftColor = null;
    private SolidPaint scaleRightColor = null;
    private SolidPaint scaleMedialColor = null;
    private final int ARROW_DISABLED_COLOR;
    private RotaryWidgetArrowRendererEvolution arrowRenderer;

    public RotaryWidgetEvolution() {
        this.ARROW_DISABLED_COLOR = -8355712;
    }

    public RotaryWidgetEvolution(int n, int n2, int n3, int n4) {
        this.ARROW_DISABLED_COLOR = -8355712;
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 5;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializePaths();
        this.setCompositeDirty(0);
        this.setCompositeDirty(1);
        if (this.mode == 1) {
            this.setCompositeDirty(2);
        }
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        super.disconnecting();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.scaleTexture != null) {
            hWGManager.destroyDrawable(this.scaleTexture);
            this.scaleTexture = null;
        }
        if (this.arrowRenderer != null) {
            this.arrowRenderer.destroyDrawables();
            this.arrowRenderer = null;
        }
        this.scaleLeftColor = null;
        this.scaleMedialColor = null;
        this.scaleRightColor = null;
        this.clearPaths();
    }

    public void clearPaths() {
        if (this.medMarkerPath != null) {
            this.medMarkerPath.dispose();
            this.medMarkerPath = null;
            this.medMarkerPoly = null;
        }
        if (this.scaleLeftPath != null) {
            this.scaleLeftPath.dispose();
            this.scaleLeftPath = null;
        }
        if (this.scaleMedialPath != null) {
            this.scaleMedialPath.dispose();
            this.scaleMedialPath = null;
        }
        if (this.scaleRightPath != null) {
            this.scaleRightPath.dispose();
            this.scaleRightPath = null;
        }
        if (this.scaleBoldLeftPath != null) {
            this.scaleBoldLeftPath.dispose();
            this.scaleBoldLeftPath = null;
        }
        if (this.scaleBoldRightPath != null) {
            this.scaleBoldRightPath.dispose();
            this.scaleBoldRightPath = null;
        }
        if (this.scaleInnerCircle != null) {
            this.scaleInnerCircle.dispose();
            this.scaleInnerCircle = null;
            this.scaleInnerCirclePoly = null;
        }
        if (this.scaleOuterCircle != null) {
            this.scaleOuterCircle.dispose();
            this.scaleOuterCircle = null;
            this.scaleOuterCirclePoly = null;
        }
        if (this.scaleMedMarkerOuterCircle != null) {
            this.scaleMedMarkerOuterCircle.dispose();
            this.scaleMedMarkerOuterCircle = null;
            this.scaleMedMarkerOuterCirclePoly = null;
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.arrowRenderer == null) {
            this.arrowRenderer = new RotaryWidgetArrowRendererEvolution(this.terminal, this.x, this.y, this.width, this.height, this.baseRadius, this.arrowHeadRadius);
            this.arrowRenderer.setAngleOfCornersToLine(5.0f);
        }
        if (this.compositeDirty[0]) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            if (this.composites[0] == null) {
                this.composites[0] = hWGManager.getComposite(this.width, this.height);
                hWGManager.addDrawable(this.composites[0], 60, redrawContext.getCompositeID());
                this.composites[0].setPosition(this.x, this.y);
                this.composites[0].setOpacity(this.opacity);
            }
            this.composites[0].clearDrawables();
            this.renderScale(redrawContext);
            this.renderCenterImage(redrawContext);
        }
        if (this.compositeDirty[1]) {
            this.arrowRenderer.setArrowPaint(this.isEnabled() ? -1 : -8355712);
            this.calculateAngle();
            this.arrowRenderer.render(this.angle);
            this.composites[1] = this.arrowRenderer.getComposite();
            this.terminal.getHWGManager().addDrawable(this.composites[1], 59, redrawContext.getCompositeID());
            this.composites[1].setOpacity(this.opacity);
        }
        if (this.mode == 1 && this.compositeDirty[2]) {
            this.renderNumerationScale(redrawContext);
        }
    }

    private void renderCenterImage(RedrawContext redrawContext) {
        Bitmap bitmap = this.getBitmap(this.getCurrentVisState());
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[3] == null) {
            this.composites[3] = hWGManager.getComposite(bitmap.getWidth(), bitmap.getHeight());
        }
        this.composites[3].setPosition((int)(this.centerX - (float)bitmap.getWidth() / 2.0f + 0.5f), (int)(this.centerY - (float)bitmap.getHeight() / 2.0f));
        this.composites[0].addDrawable(this.composites[3], 0);
        this.composites[3].clearDrawables();
        this.composites[3].addDrawable(bitmap, 0);
        if (this.bitmapIndices != null && this.bitmapIndices[0] >= 0) {
            Bitmap bitmap2 = hWGManager.getPermanentBitmap(this.bitmapIndices[0], 1);
            if (this.composites[4] == null) {
                this.composites[4] = hWGManager.getComposite(bitmap2.getWidth(), bitmap2.getHeight());
                this.composites[4].setPosition((int)(this.centerX - (float)bitmap2.getWidth() / 2.0f + 0.5f), (int)(this.centerY - (float)bitmap2.getHeight() / 2.0f + 0.5f) + 4);
            }
            this.composites[0].addDrawable(this.composites[4], 100);
            this.composites[4].clearDrawables();
            this.composites[4].addDrawable(bitmap2, 0);
        }
    }

    private void renderScale(RedrawContext redrawContext) {
        this.buildScalePaths();
        if (this.scaleTexture == null) {
            this.scaleTexture = this.terminal.getHWGManager().getBitmap(1, this.width, this.height);
        }
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.scaleTexture);
        graphics2D.clear(0);
        if (this.supportsScaleColoring) {
            if (this.scaleLeftColor == null) {
                this.scaleLeftColor = new SolidPaint(this.scaleColors[0]);
            }
            graphics2D.setStrokeWidth(1.3f);
            graphics2D.setStroke(this.scaleLeftColor);
            graphics2D.strokePath(this.scaleLeftPath);
            graphics2D.setStrokeWidth(4.0f);
            graphics2D.strokePath(this.scaleBoldLeftPath);
            if (this.scaleMedialColor == null) {
                this.scaleMedialColor = this.scaleColors.length == 3 ? new SolidPaint(this.scaleColors[2]) : redrawContext.getPaint(1);
            }
            graphics2D.setStrokeWidth(1.3f);
            graphics2D.setStroke(this.scaleMedialColor);
            graphics2D.strokePath(this.scaleMedialPath);
            if (this.scaleRightColor == null) {
                this.scaleRightColor = new SolidPaint(this.scaleColors[1]);
            }
            graphics2D.setStroke(this.scaleRightColor);
            graphics2D.strokePath(this.scaleRightPath);
            graphics2D.setStrokeWidth(4.0f);
            graphics2D.strokePath(this.scaleBoldRightPath);
            if (this.supportsMedPosition) {
                if (this.medialPosition < this.scaleColorMedialPosition) {
                    graphics2D.setFill(this.scaleLeftColor);
                } else if (this.medialPosition > this.scaleColorMedialPosition) {
                    graphics2D.setFill(this.scaleRightColor);
                } else {
                    graphics2D.setFill(this.scaleMedialColor);
                }
                graphics2D.fillPath(this.medMarkerPath);
            }
        } else {
            graphics2D.setStrokeWidth(1.3f);
            graphics2D.setStroke(redrawContext.getPaint(1));
            graphics2D.strokePath(this.scaleMedialPath);
            graphics2D.setStrokeWidth(4.0f);
            graphics2D.strokePath(this.scaleBoldLeftPath);
            graphics2D.strokePath(this.scaleBoldRightPath);
            if (this.supportsMedPosition) {
                graphics2D.setFill(redrawContext.getPaint(1));
                graphics2D.fillPath(this.medMarkerPath);
            }
        }
        graphics2D.releaseTarget();
        this.composites[0].addDrawable(this.scaleTexture, 0);
    }

    private void renderNumerationScale(RedrawContext redrawContext) {
        if (this.composites[2] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[2] = hWGManager.getComposite(this.width, this.height);
            hWGManager.addDrawable(this.composites[2], 59, redrawContext.getCompositeID());
        }
        if (this.numerationCountChanged) {
            this.composites[2].clearDrawables();
            initializeNumeration(redrawContext);
            this.numerationCountChanged = false;
        }
        Composite composite = this.composites[2];
        composite.setOpacity(this.opacity);
        composite.setPosition(this.x, this.y);
        composite.clearDrawables();
        for (int i = 0; i < this.noOfNumbers; i++) {
            if (this.supportsScaleColoring) {
                if (i + this.minimum < this.scaleColorMedialPosition) {
                    this.numerationTextElements[i].setColor(this.scaleColors[0]);
                } else if (i + this.minimum > this.scaleColorMedialPosition) {
                    this.numerationTextElements[i].setColor(this.scaleColors[1]);
                } else if (this.scaleColors.length == 3) {
                    this.numerationTextElements[i].setColor(this.scaleColors[2]);
                } else {
                    this.numerationTextElements[i].setColor(redrawContext.getColor(1));
                }
            } else if (this.isAnimating) {
                this.numerationTextElements[i].setColor(redrawContext.getColor(1));
            } else {
                this.numerationTextElements[i].setColor(redrawContext.getColor(getCurrentForegroundColor(i)));
            }
            composite.addDrawable(this.numerationTextElements[i], 0);
        }
    }

    private void initializePaths() {
        this.initializeScalePath();
    }

    private void initializeScalePath() {
        if (this.scaleLeftPath == null) {
            this.scaleLeftPath = new Path(8, 16);
        }
        if (this.scaleMedialPath == null) {
            this.scaleMedialPath = new Path(2, 4);
        }
        if (this.scaleRightPath == null) {
            this.scaleRightPath = new Path(8, 16);
        }
        if (this.scaleBoldLeftPath == null) {
            this.scaleBoldLeftPath = new Path(2, 4);
        }
        if (this.scaleBoldRightPath == null) {
            this.scaleBoldRightPath = new Path(2, 4);
        }
        this.scaleLeftPath.clear();
        this.scaleMedialPath.clear();
        this.scaleRightPath.clear();
        this.scaleBoldLeftPath.clear();
        this.scaleBoldRightPath.clear();
        if (this.scaleInnerCircle == null || this.scaleInnerCirclePoly == null) {
            this.scaleInnerCircle = new Path(6, 26);
            this.scaleInnerCirclePoly = new float[26];
        }
        this.scaleInnerCircle.clear();
        this.scaleInnerCirclePoly = new float[26];
        this.scaleInnerCirclePoly[0] = this.centerX + this.scaleInnerRadius + 1.0f;
        this.scaleInnerCirclePoly[1] = this.centerY + 1.0f;
        this.scaleInnerCirclePoly[2] = this.centerX + this.scaleInnerRadius + 1.0f;
        this.scaleInnerCirclePoly[3] = this.centerY + this.scaleInnerRadius * 0.55238f + 1.0f;
        this.scaleInnerCirclePoly[4] = this.centerX + this.scaleInnerRadius * 0.55238f + 1.0f;
        this.scaleInnerCirclePoly[5] = this.centerY + this.scaleInnerRadius + 1.0f;
        this.scaleInnerCirclePoly[6] = this.centerX;
        this.scaleInnerCirclePoly[7] = this.centerY + this.scaleInnerRadius;
        this.scaleInnerCirclePoly[8] = this.centerX - this.scaleInnerRadius * 0.55238f;
        this.scaleInnerCirclePoly[9] = this.centerY + this.scaleInnerRadius;
        this.scaleInnerCirclePoly[10] = this.centerX - this.scaleInnerRadius;
        this.scaleInnerCirclePoly[11] = this.centerY + this.scaleInnerRadius * 0.55238f;
        this.scaleInnerCirclePoly[12] = this.centerX - this.scaleInnerRadius;
        this.scaleInnerCirclePoly[13] = this.centerY;
        this.scaleInnerCirclePoly[14] = this.centerX - this.scaleInnerRadius;
        this.scaleInnerCirclePoly[15] = this.centerY - this.scaleInnerRadius * 0.55238f;
        this.scaleInnerCirclePoly[16] = this.centerX - this.scaleInnerRadius * 0.55238f;
        this.scaleInnerCirclePoly[17] = this.centerY - this.scaleInnerRadius;
        this.scaleInnerCirclePoly[18] = this.centerX;
        this.scaleInnerCirclePoly[19] = this.centerY - this.scaleInnerRadius;
        this.scaleInnerCirclePoly[20] = this.centerX + this.scaleInnerRadius * 0.55238f;
        this.scaleInnerCirclePoly[21] = this.centerY - this.scaleInnerRadius;
        this.scaleInnerCirclePoly[22] = this.centerX + this.scaleInnerRadius;
        this.scaleInnerCirclePoly[23] = this.centerY - this.scaleInnerRadius * 0.55238f;
        this.scaleInnerCirclePoly[24] = this.centerX + this.scaleInnerRadius + 1.0f;
        this.scaleInnerCirclePoly[25] = this.centerY + 1.0f;
        if (this.scaleOuterCircle == null || this.scaleOuterCirclePoly == null) {
            this.scaleOuterCircle = new Path(6, 26);
            this.scaleOuterCirclePoly = new float[26];
        }
        this.scaleOuterCircle.clear();
        this.scaleOuterCirclePoly[0] = this.centerX + this.scaleOuterRadius + 1.0f;
        this.scaleOuterCirclePoly[1] = this.centerY + 1.0f;
        this.scaleOuterCirclePoly[2] = this.centerX + this.scaleOuterRadius + 1.0f;
        this.scaleOuterCirclePoly[3] = this.centerY + this.scaleOuterRadius * 0.55238f + 1.0f;
        this.scaleOuterCirclePoly[4] = this.centerX + this.scaleOuterRadius * 0.55238f + 1.0f;
        this.scaleOuterCirclePoly[5] = this.centerY + this.scaleOuterRadius + 1.0f;
        this.scaleOuterCirclePoly[6] = this.centerX;
        this.scaleOuterCirclePoly[7] = this.centerY + this.scaleOuterRadius;
        this.scaleOuterCirclePoly[8] = this.centerX - this.scaleOuterRadius * 0.55238f;
        this.scaleOuterCirclePoly[9] = this.centerY + this.scaleOuterRadius;
        this.scaleOuterCirclePoly[10] = this.centerX - this.scaleOuterRadius;
        this.scaleOuterCirclePoly[11] = this.centerY + this.scaleOuterRadius * 0.55238f;
        this.scaleOuterCirclePoly[12] = this.centerX - this.scaleOuterRadius;
        this.scaleOuterCirclePoly[13] = this.centerY;
        this.scaleOuterCirclePoly[14] = this.centerX - this.scaleOuterRadius;
        this.scaleOuterCirclePoly[15] = this.centerY - this.scaleOuterRadius * 0.55238f;
        this.scaleOuterCirclePoly[16] = this.centerX - this.scaleOuterRadius * 0.55238f;
        this.scaleOuterCirclePoly[17] = this.centerY - this.scaleOuterRadius;
        this.scaleOuterCirclePoly[18] = this.centerX;
        this.scaleOuterCirclePoly[19] = this.centerY - this.scaleOuterRadius;
        this.scaleOuterCirclePoly[20] = this.centerX + this.scaleOuterRadius * 0.55238f;
        this.scaleOuterCirclePoly[21] = this.centerY - this.scaleOuterRadius;
        this.scaleOuterCirclePoly[22] = this.centerX + this.scaleOuterRadius;
        this.scaleOuterCirclePoly[23] = this.centerY - this.scaleOuterRadius * 0.55238f;
        this.scaleOuterCirclePoly[24] = this.centerX + this.scaleOuterRadius + 1.0f;
        this.scaleOuterCirclePoly[25] = this.centerY + 1.0f;
        this.scaleInnerCircle.append(scaleCircleCmds, this.scaleInnerCirclePoly);
        this.scaleOuterCircle.append(scaleCircleCmds, this.scaleOuterCirclePoly);
        float f = this.scaleOuterRadius + 1.0f;
        if (this.scaleMedMarkerOuterCircle == null || this.scaleMedMarkerOuterCirclePoly == null) {
            this.scaleMedMarkerOuterCircle = new Path(6, 26);
            this.scaleMedMarkerOuterCirclePoly = new float[26];
        }
        this.scaleMedMarkerOuterCircle.clear();
        this.scaleMedMarkerOuterCirclePoly[0] = this.centerX + f + 1.0f;
        this.scaleMedMarkerOuterCirclePoly[1] = this.centerY + 1.0f;
        this.scaleMedMarkerOuterCirclePoly[2] = this.centerX + f + 1.0f;
        this.scaleMedMarkerOuterCirclePoly[3] = this.centerY + f * 0.55238f + 1.0f;
        this.scaleMedMarkerOuterCirclePoly[4] = this.centerX + f * 0.55238f + 1.0f;
        this.scaleMedMarkerOuterCirclePoly[5] = this.centerY + f + 1.0f;
        this.scaleMedMarkerOuterCirclePoly[6] = this.centerX;
        this.scaleMedMarkerOuterCirclePoly[7] = this.centerY + f;
        this.scaleMedMarkerOuterCirclePoly[8] = this.centerX - f * 0.55238f;
        this.scaleMedMarkerOuterCirclePoly[9] = this.centerY + f;
        this.scaleMedMarkerOuterCirclePoly[10] = this.centerX - f;
        this.scaleMedMarkerOuterCirclePoly[11] = this.centerY + f * 0.55238f;
        this.scaleMedMarkerOuterCirclePoly[12] = this.centerX - f;
        this.scaleMedMarkerOuterCirclePoly[13] = this.centerY;
        this.scaleMedMarkerOuterCirclePoly[14] = this.centerX - f;
        this.scaleMedMarkerOuterCirclePoly[15] = this.centerY - f * 0.55238f;
        this.scaleMedMarkerOuterCirclePoly[16] = this.centerX - f * 0.55238f;
        this.scaleMedMarkerOuterCirclePoly[17] = this.centerY - f;
        this.scaleMedMarkerOuterCirclePoly[18] = this.centerX;
        this.scaleMedMarkerOuterCirclePoly[19] = this.centerY - f;
        this.scaleMedMarkerOuterCirclePoly[20] = this.centerX + f * 0.55238f;
        this.scaleMedMarkerOuterCirclePoly[21] = this.centerY - f;
        this.scaleMedMarkerOuterCirclePoly[22] = this.centerX + f;
        this.scaleMedMarkerOuterCirclePoly[23] = this.centerY - f * 0.55238f;
        this.scaleMedMarkerOuterCirclePoly[24] = this.centerX + f + 1.0f;
        this.scaleMedMarkerOuterCirclePoly[25] = this.centerY + 1.0f;
        this.scaleMedMarkerOuterCircle.append(scaleCircleCmds, this.scaleMedMarkerOuterCirclePoly);
    }

    private void computeMedMarkerArrowCoordinates(float f, float[] fArray) {
        float f2 = this.getLengthOfAngle(this.scaleInnerCircle, f);
        float f3 = this.getLengthOfAngle(this.scaleMedMarkerOuterCircle, f - 4.0f);
        float f4 = this.getLengthOfAngle(this.scaleMedMarkerOuterCircle, f + 4.0f);
        this.scaleMedMarkerOuterCircle.getPointAndTangentOnPath(f3, this.pointOnPath, null);
        fArray[0] = this.pointOnPath[0];
        fArray[1] = this.pointOnPath[1];
        this.scaleMedMarkerOuterCircle.getPointAndTangentOnPath(f4, this.pointOnPath, null);
        fArray[2] = this.pointOnPath[0];
        fArray[3] = this.pointOnPath[1];
        this.scaleInnerCircle.getPointAndTangentOnPath(f2, this.pointOnPath, null);
        fArray[4] = this.pointOnPath[0];
        fArray[5] = this.pointOnPath[1];
    }

    private void buildScalePaths() {
        this.scaleLeftPath.clear();
        this.scaleRightPath.clear();
        this.scaleMedialPath.clear();
        this.scaleBoldLeftPath.clear();
        this.scaleBoldRightPath.clear();
        for (int i = this.minimum; i <= this.maximum; i += this.step) {
            float f = 137.5f + (float)(i - this.minimum) * this.stepAngle;
            float f2 = this.getLengthOfAngle(this.scaleInnerCircle, f);
            this.scaleInnerCircle.getPointAndTangentOnPath(f2, this.pointOnPath, null);
            float f3 = this.pointOnPath[0];
            float f4 = this.pointOnPath[1];
            f2 = this.getLengthOfAngle(this.scaleOuterCircle, f);
            this.scaleOuterCircle.getPointAndTangentOnPath(f2, this.pointOnPath, null);
            float f5 = this.pointOnPath[0];
            float f6 = this.pointOnPath[1];
            if (i == this.minimum) {
                f3 = this.centerX + (float)(Math.cos(f * ((float)3.141592653589793 / 180)) * (double)(this.scaleInnerRadius - 2.0f));
                f4 = this.centerY + (float)(Math.sin(f * ((float)3.141592653589793 / 180)) * (double)(this.scaleInnerRadius - 2.0f));
                this.scaleBoldLeftPath.appendLine(f3, f4, f5, f6);
                continue;
            }
            if (i == this.maximum) {
                f3 = this.centerX + (float)(Math.cos(f * ((float)3.141592653589793 / 180)) * (double)(this.scaleInnerRadius - 2.0f));
                f4 = this.centerY + (float)(Math.sin(f * ((float)3.141592653589793 / 180)) * (double)(this.scaleInnerRadius - 2.0f));
                this.scaleBoldRightPath.appendLine(f3, f4, f5, f6);
                continue;
            }
            if (!(this.supportsMedPosition && i == this.medialPosition)) {
                if (this.supportsScaleColoring) {
                    if (i < this.scaleColorMedialPosition) {
                        this.scaleLeftPath.appendLine(f3, f4, f5, f6);
                        continue;
                    }
                    if (i > this.scaleColorMedialPosition) {
                        this.scaleRightPath.appendLine(f3, f4, f5, f6);
                        continue;
                    }
                    this.scaleMedialPath.appendLine(f3, f4, f5, f6);
                    continue;
                }
                this.scaleMedialPath.appendLine(f3, f4, f5, f6);
            }
        }
        if (this.supportsMedPosition) {
            if (this.medMarkerPath == null || this.medMarkerPoly == null) {
                this.medMarkerPath = new Path(4, 6);
                this.medMarkerPoly = new float[6];
            }
            this.medMarkerPath.clear();
            if (this.medialPosition < this.minimum || this.medialPosition > this.maximum) {
                AbstractWidget.logChannel.log(100000, "RotaryWidgetEvolution#buildScalePaths medialPosition out of range. minimum: %1, maximum: %2, medialPosition: %3", (long)this.minimum, (long)this.maximum, (long)this.medialPosition);
            } else {
                float f = 137.5f + (float)(this.medialPosition - this.minimum) * this.stepAngle;
                this.computeMedMarkerArrowCoordinates(f, this.medMarkerPoly);
                this.medMarkerPath.appendPolygon(this.medMarkerPoly, true);
            }
        }
        AbstractWidget.logChannel.log(10000000, "RotaryWidgetEvolution#buildScalePaths scaleMedialPath.length after buildScalesPaths %1", (double)this.scaleMedialPath.getLength());
    }

    private void calculateAngle() {
        if (!this.isAnimating) {
            this.angle = 137.5f + (float)(this.currentValue - this.minimum) * this.stepAngle;
        }
    }

    private float getLengthOfAngle(Path path, float f) {
        if ((f %= 360.0f) < 0.0f) {
            f += 360.0f;
        }
        return path.getLength() / 360.0f * f;
    }

    public void setEnabled(boolean bl) {
        if (this.isEnabled() != bl) {
            super.setEnabled(bl);
            this.setCompositeDirty(0);
            this.setCompositeDirty(1);
            this.setCompositeDirty(2);
        }
    }
}

