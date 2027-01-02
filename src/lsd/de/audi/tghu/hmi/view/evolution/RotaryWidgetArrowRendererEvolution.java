/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;
import de.audi.tghu.hmi.view.WidgetConstants;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;

public class RotaryWidgetArrowRendererEvolution
implements WidgetConstants {
    private static final float ARROW_HEAD_WIDTH_OFFSET = 0.4f;
    private static byte[] arrowCmds = new byte[]{2, 4, 4, 4, 0};
    private static byte[] arrowWayCircleCmds = new byte[]{2, 12, 12, 12, 12, 0};
    private Composite composite = null;
    private Path arrowBaseWayCircle = null;
    private Path arrowHeadWayCircle = null;
    private Path arrowPath = null;
    private float[] arrowPoly = null;
    private Bitmap arrowTexture = null;
    private float[] pointOnPath = new float[2];
    private float[] arrowWayCirclePoly;
    private float[] arrowHeadWayCirclePoly;
    protected HMITerminalImpl terminal;
    private int arrowColor = -1;
    private int x;
    private int y;
    private int width;
    private int height;
    private float centerX;
    private float centerY;
    private float angleOfCornersToLine = 5.0f;
    private float baseRadius;
    private float arrowHeadRadius;

    public RotaryWidgetArrowRendererEvolution(HMITerminalImpl hMITerminalImpl, int n, int n2, int n3, int n4, float f, float f2) {
        this.terminal = hMITerminalImpl;
        this.baseRadius = f;
        this.arrowHeadRadius = f2;
        this.x = n;
        this.y = n2;
        this.width = n3;
        this.height = n4;
        this.centerX = (float)n3 / 2.0f;
        this.centerY = (float)n4 / 2.0f;
        this.initializePaths();
    }

    public Composite getComposite() {
        return this.composite;
    }

    public void destroyDrawables() {
        if (this.arrowTexture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.arrowTexture);
            this.arrowTexture = null;
        }
        if (this.arrowPath != null) {
            this.arrowPath.dispose();
            this.arrowPath = null;
            this.arrowPoly = null;
        }
        if (this.arrowBaseWayCircle != null) {
            this.arrowBaseWayCircle.dispose();
            this.arrowBaseWayCircle = null;
            this.arrowWayCirclePoly = null;
        }
        if (this.arrowHeadWayCircle != null) {
            this.arrowHeadWayCircle.dispose();
            this.arrowHeadWayCircle = null;
            this.arrowHeadWayCirclePoly = null;
        }
    }

    public void render(float f) {
        this.computeArrowCoordinates(f);
        this.renderArrow();
    }

    private void initializePaths() {
        this.initializeArrowPath();
        this.initializeArrowWayBase();
        this.initializeArrowWayHead();
    }

    private void initializeArrowPath() {
        if (this.arrowPath == null || this.arrowPoly == null) {
            this.arrowPath = new Path(5, 8);
            this.arrowPoly = new float[8];
            this.arrowPath.append(arrowCmds, this.arrowPoly);
        }
    }

    private void initializeArrowWayBase() {
        if (this.arrowBaseWayCircle == null) {
            this.arrowBaseWayCircle = new Path(6, 26);
        }
        this.arrowBaseWayCircle.clear();
        this.arrowWayCirclePoly = new float[26];
        this.arrowWayCirclePoly[0] = this.centerX + this.baseRadius + 1.0f;
        this.arrowWayCirclePoly[1] = this.centerY + 1.0f;
        this.arrowWayCirclePoly[2] = this.centerX + this.baseRadius + 1.0f;
        this.arrowWayCirclePoly[3] = this.centerY + this.baseRadius * 0.55238f + 1.0f;
        this.arrowWayCirclePoly[4] = this.centerX + this.baseRadius * 0.55238f + 1.0f;
        this.arrowWayCirclePoly[5] = this.centerY + this.baseRadius + 1.0f;
        this.arrowWayCirclePoly[6] = this.centerX;
        this.arrowWayCirclePoly[7] = this.centerY + this.baseRadius;
        this.arrowWayCirclePoly[8] = this.centerX - this.baseRadius * 0.55238f;
        this.arrowWayCirclePoly[9] = this.centerY + this.baseRadius;
        this.arrowWayCirclePoly[10] = this.centerX - this.baseRadius;
        this.arrowWayCirclePoly[11] = this.centerY + this.baseRadius * 0.55238f;
        this.arrowWayCirclePoly[12] = this.centerX - this.baseRadius;
        this.arrowWayCirclePoly[13] = this.centerY;
        this.arrowWayCirclePoly[14] = this.centerX - this.baseRadius;
        this.arrowWayCirclePoly[15] = this.centerY - this.baseRadius * 0.55238f;
        this.arrowWayCirclePoly[16] = this.centerX - this.baseRadius * 0.55238f;
        this.arrowWayCirclePoly[17] = this.centerY - this.baseRadius;
        this.arrowWayCirclePoly[18] = this.centerX;
        this.arrowWayCirclePoly[19] = this.centerY - this.baseRadius;
        this.arrowWayCirclePoly[20] = this.centerX + this.baseRadius * 0.55238f;
        this.arrowWayCirclePoly[21] = this.centerY - this.baseRadius;
        this.arrowWayCirclePoly[22] = this.centerX + this.baseRadius;
        this.arrowWayCirclePoly[23] = this.centerY - this.baseRadius * 0.55238f;
        this.arrowWayCirclePoly[24] = this.centerX + this.baseRadius + 1.0f;
        this.arrowWayCirclePoly[25] = this.centerY + 1.0f;
        this.arrowBaseWayCircle.append(arrowWayCircleCmds, this.arrowWayCirclePoly);
    }

    private void initializeArrowWayHead() {
        if (this.arrowHeadWayCircle == null || this.arrowHeadWayCirclePoly == null) {
            this.arrowHeadWayCircle = new Path(6, 26);
        }
        this.arrowHeadWayCircle.clear();
        this.arrowHeadWayCirclePoly = new float[26];
        this.arrowHeadWayCirclePoly[0] = this.centerX + this.arrowHeadRadius + 1.0f;
        this.arrowHeadWayCirclePoly[1] = this.centerY + 1.0f;
        this.arrowHeadWayCirclePoly[2] = this.centerX + this.arrowHeadRadius + 1.0f;
        this.arrowHeadWayCirclePoly[3] = this.centerY + this.arrowHeadRadius * 0.55238f + 1.0f;
        this.arrowHeadWayCirclePoly[4] = this.centerX + this.arrowHeadRadius * 0.55238f + 1.0f;
        this.arrowHeadWayCirclePoly[5] = this.centerY + this.arrowHeadRadius + 1.0f;
        this.arrowHeadWayCirclePoly[6] = this.centerX;
        this.arrowHeadWayCirclePoly[7] = this.centerY + this.arrowHeadRadius;
        this.arrowHeadWayCirclePoly[8] = this.centerX - this.arrowHeadRadius * 0.55238f;
        this.arrowHeadWayCirclePoly[9] = this.centerY + this.arrowHeadRadius;
        this.arrowHeadWayCirclePoly[10] = this.centerX - this.arrowHeadRadius;
        this.arrowHeadWayCirclePoly[11] = this.centerY + this.arrowHeadRadius * 0.55238f;
        this.arrowHeadWayCirclePoly[12] = this.centerX - this.arrowHeadRadius;
        this.arrowHeadWayCirclePoly[13] = this.centerY;
        this.arrowHeadWayCirclePoly[14] = this.centerX - this.arrowHeadRadius;
        this.arrowHeadWayCirclePoly[15] = this.centerY - this.arrowHeadRadius * 0.55238f;
        this.arrowHeadWayCirclePoly[16] = this.centerX - this.arrowHeadRadius * 0.55238f;
        this.arrowHeadWayCirclePoly[17] = this.centerY - this.arrowHeadRadius;
        this.arrowHeadWayCirclePoly[18] = this.centerX;
        this.arrowHeadWayCirclePoly[19] = this.centerY - this.arrowHeadRadius;
        this.arrowHeadWayCirclePoly[20] = this.centerX + this.arrowHeadRadius * 0.55238f;
        this.arrowHeadWayCirclePoly[21] = this.centerY - this.arrowHeadRadius;
        this.arrowHeadWayCirclePoly[22] = this.centerX + this.arrowHeadRadius;
        this.arrowHeadWayCirclePoly[23] = this.centerY - this.arrowHeadRadius * 0.55238f;
        this.arrowHeadWayCirclePoly[24] = this.centerX + this.arrowHeadRadius + 1.0f;
        this.arrowHeadWayCirclePoly[25] = this.centerY + 1.0f;
        this.arrowHeadWayCircle.append(arrowWayCircleCmds, this.arrowHeadWayCirclePoly);
    }

    private void renderArrow() {
        Graphics2D graphics2D = Graphics2D.getInstance();
        if (this.arrowTexture == null) {
            this.arrowTexture = this.terminal.getHWGManager().getBitmap(3, 60, 60);
        }
        if (this.composite == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composite = hWGManager.getComposite(60, 60);
            this.composite.addDrawable(this.arrowTexture, 0);
        }
        this.composite.setPosition((int)(this.arrowPoly[0] - 25.0f + 0.5f), (int)(this.arrowPoly[1] - 25.0f + 0.5f));
        this.arrowTexture.setModulateColor(Theme.lightColor(this.arrowColor));
        graphics2D.bindTarget(this.arrowTexture);
        graphics2D.clear(0);
        graphics2D.getTransform().translate(-this.arrowPoly[0] + 25.0f, -this.arrowPoly[1] + 25.0f);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.setStrokeWidth(1.0f);
        graphics2D.fillAndStrokePath(this.arrowPath);
        graphics2D.getTransform().setIdentity();
        graphics2D.releaseTarget();
    }

    private void computeArrowCoordinates(float f) {
        float f2 = this.x;
        float f3 = this.y;
        float f4 = this.getLengthOfAngle(this.arrowHeadWayCircle, f);
        float f5 = this.getLengthOfAngle(this.arrowBaseWayCircle, f - this.angleOfCornersToLine);
        float f6 = this.getLengthOfAngle(this.arrowBaseWayCircle, f + this.angleOfCornersToLine);
        this.arrowBaseWayCircle.getPointAndTangentOnPath(f5, this.pointOnPath, null);
        this.arrowPoly[0] = this.pointOnPath[0] + f2;
        this.arrowPoly[1] = this.pointOnPath[1] + f3;
        this.arrowBaseWayCircle.getPointAndTangentOnPath(f6, this.pointOnPath, null);
        this.arrowPoly[2] = this.pointOnPath[0] + f2;
        this.arrowPoly[3] = this.pointOnPath[1] + f3;
        this.arrowHeadWayCircle.getPointAndTangentOnPath(f4 + 0.4f, this.pointOnPath, null);
        this.arrowPoly[4] = this.pointOnPath[0] + f2;
        this.arrowPoly[5] = this.pointOnPath[1] + f3;
        this.arrowHeadWayCircle.getPointAndTangentOnPath(f4 - 0.4f, this.pointOnPath, null);
        this.arrowPoly[6] = this.pointOnPath[0] + f2;
        this.arrowPoly[7] = this.pointOnPath[1] + f3;
        this.arrowPath.modify(0, 4, this.arrowPoly, 0);
    }

    private float getLengthOfAngle(Path path, float f) {
        if ((f %= 360.0f) < 0.0f) {
            f += 360.0f;
        }
        return path.getLength() / 360.0f * f;
    }

    public void setAngleOfCornersToLine(float f) {
        this.angleOfCornersToLine = f;
    }

    public void setCenterPostions(float f, float f2) {
        this.centerX = f;
        this.centerY = f2;
        this.initializePaths();
    }

    public void setArrowPaint(int n) {
        this.arrowColor = n;
    }
}

