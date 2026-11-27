/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Drawable;

public class ProgressWidgetEvolution
extends AbstractCellWidget
implements AnimationListener,
TimerListener {
    public static final int STATUS_RUNNING = 0;
    public static final int STATUS_NOT_RUNNING = 1;
    public static final int MODE_BUSY = 0;
    public static final int MODE_PROGRESS = 1;
    private Animation fadeAnimation = null;
    private Timer progressTimer = null;
    private boolean timerRunning = true;
    private int mode = 0;
    private int currentValue = 0;
    private boolean backgroundProcessFinished = false;
    private int currentStatus = 1;
    private Bitmap overlayTexture = null;
    private static byte[] circleRightCmds = new byte[]{2, 4, 20, 0};
    private float[] circleRightPoly = null;
    private Path circleRightPath = null;
    private static byte[] circleLeftCmds = new byte[]{2, 4, 20, 0};
    private float[] circleLeftPoly = null;
    private Path circleLeftPath = null;
    private static byte[] fullCircleCmds = new byte[]{2, 20, 20, 0};
    private float[] fullCirclePoly = null;
    private Path fullCirclePath = null;
    private float baseRadius = 20.0f;
    private static float[] pointOnPath = new float[2];
    private int time = 5000;
    private Composite[] localComposites = null;
    private boolean[] localCompositeDirty = null;

    public ProgressWidgetEvolution() {
        super(0);
    }

    public ProgressWidgetEvolution(int n, int n2, int n3, int n4) {
        super(0);
        this.setBounds(n, n2, n3, n4);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.localComposites = new Composite[2];
        this.localCompositeDirty = new boolean[2];
        this.setCompositeDirty(0);
        this.setCompositeDirty(1);
        this.initializePaths();
        if (this.parent != null && this.parent.isInstance(32)) {
            if (this.alignmentV == -1) {
                this.alignmentV = 5;
            }
        } else {
            this.composites = new Composite[1];
            this.compositeDirty = new boolean[1];
        }
        if (this.model != null) {
            this.updateValue();
            this.currentStatus = 1;
            this.setStatus(this.model.getStatus());
            if (this.currentStatus == 1) {
                this.setOnScreen(false);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#connected model is null");
        }
    }

    public void disconnecting() {
        this.timerRunning = false;
        if (!this.parent.isInstance(32)) {
            this.freeComposites();
        }
        if (this.localComposites != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.localComposites.length; ++i) {
                if (this.localComposites[i] != null) {
                    this.localComposites[i].clearDrawables();
                    hWGManager.destroyDrawable(this.localComposites[i]);
                    this.localComposites[i] = null;
                }
            }
        }
        super.disconnecting();
        if (this.progressTimer != null) {
            if (!this.progressTimer.isCanceled()) {
                this.progressTimer.cancel();
            }
            this.progressTimer = null;
        }
        if (this.fadeAnimation != null) {
            this.terminal.getAnimationController().releaseAnimation(this.fadeAnimation);
            this.fadeAnimation = null;
        }
        if (this.overlayTexture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.overlayTexture);
            this.overlayTexture = null;
        }
        if (this.circleRightPath != null) {
            this.circleRightPath.dispose();
            this.circleRightPath = null;
        }
        if (this.circleLeftPath != null) {
            this.circleLeftPath.dispose();
            this.circleLeftPath = null;
        }
        if (this.fullCirclePath != null) {
            this.fullCirclePath.dispose();
            this.fullCirclePath = null;
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.parent != null && this.parent.isInstance(32)) {
            if (this.isCompositeDirty() && this.checkComposites()) {
                this.renderContent(this.composites[this.compositeIndex], this.x, this.y);
            }
        } else {
            if (this.composites[0] == null) {
                HWGManager hWGManager = this.terminal.getHWGManager();
                this.composites[0] = hWGManager.getComposite(this.width, this.height);
                this.composites[0].setPosition(this.x, this.y);
                hWGManager.addDrawable(this.composites[0], 60);
            } else {
                this.composites[0].clearDrawables();
            }
            this.renderContent(this.composites[0], 0, 0);
        }
    }

    private void renderContent(Composite composite, int n, int n2) {
        Bitmap bitmap = this.getBitmap(0);
        int n3 = n2 + this.calculatePosY(bitmap.getHeight());
        if (this.localComposites[0] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.localComposites[0] = hWGManager.getComposite(this.width, this.height);
        }
        if (this.localCompositeDirty[0]) {
            Composite composite2 = this.localComposites[0];
            composite2.setOpacity(this.opacity);
            composite2.clearDrawables();
            composite2.addDrawable(bitmap, 50);
        }
        composite.addDrawable(this.localComposites[0], 60);
        this.localComposites[0].setPosition(n, n3);
        if (this.localCompositeDirty[1]) {
            if (this.currentValue < 100) {
                if (this.overlayTexture == null) {
                    this.overlayTexture = this.terminal.getHWGManager().getBitmap(1, this.width, this.height);
                }
                if (this.localComposites[1] == null) {
                    HWGManager hWGManager = this.terminal.getHWGManager();
                    this.localComposites[1] = hWGManager.getComposite(this.width, this.height);
                    this.localComposites[1].addDrawable(this.overlayTexture, 20);
                }
                this.rebuildPath((float)bitmap.getWidth() / 2.0f, (float)bitmap.getHeight() / 2.0f, this.baseRadius);
                Graphics2D graphics2D = Graphics2D.getInstance();
                graphics2D.bindTarget(this.overlayTexture);
                graphics2D.clear(0);
                graphics2D.setFill(RedrawContext.blackPaint);
                graphics2D.setStroke(RedrawContext.blackPaint);
                graphics2D.setStrokeWidth(1.0f);
                graphics2D.fillAndStrokePath(this.circleLeftPath);
                graphics2D.fillAndStrokePath(this.circleRightPath);
                graphics2D.releaseTarget();
                this.localComposites[0].addDrawable(this.localComposites[1], 30);
            } else if (this.localComposites[1] != null) {
                this.localComposites[0].removeDrawable(this.localComposites[1]);
            }
        }
    }

    private int calculatePosY(int n) {
        int n2 = 0;
        switch (this.alignmentV) {
            case 4: 
            default: {
                break;
            }
            case 5: {
                n2 = (int)((float)this.height / 2.0f - (float)n / 2.0f + 0.5f);
                break;
            }
            case 6: {
                n2 = n - (int)(this.baseRadius + 0.5f);
            }
        }
        return n2;
    }

    private void initializePaths() {
        if (this.fullCirclePath == null || this.fullCirclePoly == null) {
            this.fullCirclePath = new Path(4, 12);
            this.fullCirclePoly = new float[12];
            this.fullCirclePath.append(fullCircleCmds, this.fullCirclePoly);
        }
        if (this.circleRightPath == null || this.circleRightPoly == null) {
            this.circleRightPath = new Path(4, 9);
            this.circleRightPoly = new float[9];
        }
        if (this.circleLeftPath == null || this.circleLeftPoly == null) {
            this.circleLeftPath = new Path(4, 9);
            this.circleLeftPoly = new float[9];
        }
    }

    private void rebuildPath(float f, float f2, float f3) {
        this.fullCirclePoly[0] = f + 1.0f;
        this.fullCirclePoly[1] = f2 - f3;
        this.fullCirclePoly[2] = f3;
        this.fullCirclePoly[3] = f3;
        this.fullCirclePoly[4] = 0.0f;
        this.fullCirclePoly[5] = f;
        this.fullCirclePoly[6] = f2 + f3;
        this.fullCirclePoly[7] = f3;
        this.fullCirclePoly[8] = f3;
        this.fullCirclePoly[9] = 0.0f;
        this.fullCirclePoly[10] = f;
        this.fullCirclePoly[11] = f2 - f3;
        this.fullCirclePath.modify(0, 4, this.fullCirclePoly, 0);
        this.circleRightPoly[0] = f;
        this.circleRightPoly[1] = f2 + 1.0f;
        this.circleRightPoly[4] = this.fullCirclePoly[2];
        this.circleRightPoly[5] = this.fullCirclePoly[3];
        this.circleRightPoly[6] = this.fullCirclePoly[4];
        this.circleRightPoly[7] = this.fullCirclePoly[5];
        this.circleRightPoly[8] = this.fullCirclePoly[6];
        this.circleLeftPoly[0] = f;
        this.circleLeftPoly[1] = f2 + 1.0f;
        this.circleLeftPoly[4] = this.fullCirclePoly[7];
        this.circleLeftPoly[5] = this.fullCirclePoly[8];
        this.circleLeftPoly[6] = this.fullCirclePoly[9];
        this.circleLeftPoly[7] = this.fullCirclePoly[10];
        this.circleLeftPoly[8] = this.fullCirclePoly[11];
        if (this.currentValue < 50) {
            this.circleLeftPoly[2] = f;
            this.circleLeftPoly[3] = f2 + f3;
            this.circleLeftPath.clear();
            this.circleLeftPath.append(circleLeftCmds, this.circleLeftPoly);
            this.fullCirclePath.getPointAndTangentOnPath(this.fullCirclePath.getLength() * ((float)this.currentValue / 100.0f), pointOnPath, null);
            this.circleRightPoly[2] = pointOnPath[0];
            this.circleRightPoly[3] = pointOnPath[1];
            this.circleRightPath.clear();
            this.circleRightPath.append(circleRightCmds, this.circleRightPoly);
        } else {
            if (this.circleRightPath.getLength() != 0.0f) {
                this.circleRightPath.clear();
            }
            this.fullCirclePath.getPointAndTangentOnPath(this.fullCirclePath.getLength() * ((float)this.currentValue / 100.0f), pointOnPath, null);
            this.circleLeftPoly[2] = pointOnPath[0];
            this.circleLeftPoly[3] = pointOnPath[1];
            this.circleLeftPath.clear();
            this.circleLeftPath.append(circleLeftCmds, this.circleLeftPoly);
        }
    }

    public void animate(int n, float f) {
        if (n == 18) {
            this.setOpacity(f);
        } else {
            AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#animate unknown animationType: %1", (long)n);
        }
    }

    public void animationFinished(int n) {
        if (n == 18) {
            this.setOnScreen(false);
            if (this.parent != null && this.parent.isInstance(32)) {
                ((ICellManager)((Object)this.parent)).cellChanged(this);
            } else {
                this.setInvalid(true);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#animationFinished unknown animationType: %1", (long)n);
        }
    }

    public void fireTimer(Timer timer) {
        if (timer == this.progressTimer) {
            if (this.timerRunning && this.terminal != null) {
                this.currentValue += 10;
                if (this.backgroundProcessFinished && this.currentValue >= 100) {
                    if (this.fadeAnimation == null) {
                        this.fadeAnimation = this.terminal.getAnimationController().getAnimation();
                        this.fadeAnimation.addListener(this);
                    }
                    this.fadeAnimation.startDynamicAnimation(1.0f, 0.0f, 18, false, this);
                } else {
                    this.progressTimer.restart();
                    this.currentValue %= 110;
                    if (this.parent != null && this.parent.isInstance(32)) {
                        ((ICellManager)((Object)this.parent)).cellChanged(this);
                    } else {
                        this.setInvalid(true);
                    }
                    this.triggerRepaint();
                }
            } else {
                AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#fireTimer timer not running or terminal null: terminal %1", (Object)this.terminal);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#fireTimer event by unknown timer received. timer: %1", (Object)timer);
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public int getContentWidth() {
        if (this.isOnScreen()) {
            return this.getBitmap(0).getWidth();
        }
        return 0;
    }

    public void setMode(int n) {
        this.mode = n;
    }

    public void setBaseRadius(float f) {
        this.baseRadius = f;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        AbstractWidget.logChannelEvent.log(10000000, "ProgressWidgetEvolution#processModelUpdateEvent modelType: %1 ", (long)modelUpdateEvent.getModelType());
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateValue();
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#processModelUpdateEvent unknown updateType: %1 ", (long)modelUpdateEvent.getModelType());
            }
        }
    }

    private void updateValue() {
        switch (this.mode) {
            default: {
                AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#updateValue unknown mode - using mode busy");
            }
            case 0: {
                this.currentValue = 0;
                break;
            }
            case 1: {
                if (this.model != null) {
                    this.currentValue = ((ChoiceModelGUI)this.model).getValue();
                    if (this.currentValue < 0 || this.currentValue > 100) {
                        AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#updateValue model value out of range (0..100): %1 setting value to 0", (long)this.currentValue);
                        this.currentValue = 0;
                    }
                    if (this.parent != null && this.parent.isInstance(32)) {
                        ((ICellManager)((Object)this.parent)).cellChanged(this);
                        break;
                    }
                    this.setCompositeDirty(1);
                    break;
                }
                AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#updateValue no model connected - cannot read data");
            }
        }
    }

    public void setCompositeDirty(int n) {
        if (this.localCompositeDirty != null && this.localCompositeDirty.length > n) {
            this.localCompositeDirty[n] = true;
            this.setInvalid(true);
        }
    }

    public void setStatus(int n) {
        switch (n) {
            case 0: {
                if (this.mode == 0 && this.currentStatus == 1) {
                    this.currentValue = 0;
                    if (this.progressTimer == null) {
                        this.progressTimer = new Timer(this.time / 10, true, new TimerSyncer(this));
                    }
                    this.progressTimer.restart();
                    this.timerRunning = true;
                    this.setOnScreen(true);
                }
                this.setOpacity(1.0f);
                this.backgroundProcessFinished = false;
                break;
            }
            case 1: {
                this.backgroundProcessFinished = true;
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#setStatus unknown status: %1", (long)n);
            }
        }
        this.currentStatus = n;
    }

    public void setOpacity(float f) {
        this.opacity = f;
        if (this.localComposites != null) {
            for (int i = 0; i < this.localComposites.length; ++i) {
                if (this.localComposites[i] != null) {
                    this.localComposites[i].setOpacity(f);
                }
            }
        }
    }

    public void setTime(int n) {
        if (n > 0) {
            this.time = n;
        } else {
            AbstractWidget.logChannel.log(10000, "ProgressWidgetEvolution#setTime invalid time: %1", (long)n);
        }
    }
}

