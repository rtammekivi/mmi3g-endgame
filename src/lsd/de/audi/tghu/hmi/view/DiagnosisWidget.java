/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;

public class DiagnosisWidget
extends AbstractWidget {
    public static final int TYPE_FULLSCREEN_RED = 0;
    public static final int TYPE_FULLSCREEN_GREEN = 1;
    public static final int TYPE_FULLSCREEN_BLUE = 2;
    public static final int TYPE_FULLSCREEN_WHITE = 3;
    public static final int TYPE_FULLSCREEN_BLACK = 4;
    public static final int TYPE_CHESSBOARD = 5;
    public static final int TYPE_INVERSE = 6;
    public static final int TYPE_GREY_SCALE = 7;
    public static final int TYPE_COLOR = 8;
    private Bitmap texture = null;
    private int imageType = 0;
    private int displayWidth = 1;
    private int displayHeight = 1;
    private int squareEdge = 1;
    private static final int BLUE = -16776961;
    private static final int GREEN = -16711936;
    private static final int CYAN = -16711681;
    private static final int YELLOW = -256;
    private static final int MAGENTA = -65281;
    private static SolidPaint somePaint;

    public DiagnosisWidget() {
    }

    public DiagnosisWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializeScreenLayout();
        if (somePaint == null) {
            somePaint = new SolidPaint(0xFF00000);
        }
        this.updateValue();
        this.setCompositesDirty(true);
    }

    private void initializeScreenLayout() {
        Layout layout = this.terminal.getLayout();
        this.displayWidth = layout.getDistance(1);
        this.displayHeight = layout.getDistance(2);
        this.squareEdge = this.displayWidth / 20;
    }

    public void disconnecting() {
        super.disconnecting();
        if (this.texture != null) {
            this.terminal.getHWGManager().destroyDrawable(this.texture);
            this.texture = null;
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.texture == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.texture = hWGManager.getBitmap(1, this.displayWidth, this.displayHeight);
            hWGManager.addDrawable(this.texture, 10);
        }
        switch (this.imageType) {
            default: {
                AbstractWidget.logChannel.log(10000, "DiagnosisWidgetEvolution#render unknown imageType: %1", (long)this.imageType);
            }
            case 0: {
                this.renderFullScreen(-65536);
                break;
            }
            case 1: {
                this.renderFullScreen(-16711936);
                break;
            }
            case 2: {
                this.renderFullScreen(-16776961);
                break;
            }
            case 3: {
                this.renderFullScreen(-1);
                break;
            }
            case 4: {
                this.renderFullScreen(-16777216);
                break;
            }
            case 5: {
                this.renderChessBoard(false);
                break;
            }
            case 6: {
                this.renderChessBoard(true);
                break;
            }
            case 7: {
                this.renderGreyScaleTestPicture();
                break;
            }
            case 8: {
                this.renderColorTestPicture();
            }
        }
    }

    private void renderFullScreen(int n) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.texture);
        graphics2D.clear(n);
        graphics2D.releaseTarget();
    }

    private void renderChessBoard(boolean bl) {
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.texture);
        if (bl) {
            graphics2D.clear(-16777216);
            graphics2D.setFill(RedrawContext.whitePaint);
            graphics2D.setStroke(RedrawContext.whitePaint);
        } else {
            graphics2D.clear(-1);
            graphics2D.setFill(RedrawContext.blackPaint);
            graphics2D.setStroke(RedrawContext.blackPaint);
        }
        for (int i = 0; i < 12; ++i) {
            for (int j = 0; j < 10; ++j) {
                int n = j * (this.squareEdge << 1) + this.squareEdge * (i % 2);
                graphics2D.fillAndStrokeRect(n, i * this.squareEdge, this.squareEdge, this.squareEdge);
            }
        }
        graphics2D.releaseTarget();
    }

    private void renderGreyScaleTestPicture() {
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.texture);
        graphics2D.clear(-16777216);
        int n = 64;
        int n2 = this.displayWidth / n;
        int n3 = 16;
        int n4 = -16777216;
        int n5 = 0;
        somePaint.setColor(n4);
        graphics2D.setStroke(somePaint);
        graphics2D.setFill(somePaint);
        graphics2D.fillAndStrokeRect(n3, 0, n2, this.displayHeight);
        for (int i = 0; i < n; ++i) {
            n5 += 263172;
            n5 |= n4;
            this.renderStripe(graphics2D, n3, n2, n5);
            n3 += n2;
        }
        graphics2D.releaseTarget();
    }

    private void renderColorTestPicture() {
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.texture);
        graphics2D.clear(-16777216);
        int n = this.displayWidth / 8;
        int[] nArray = new int[]{-16777216, -16776961, -16711936, -16711681, -65536, -65281, -256, -1};
        for (int i = 0; i < 8; ++i) {
            this.renderStripe(graphics2D, i * n, n, nArray[i]);
        }
        graphics2D.releaseTarget();
    }

    private void renderStripe(Graphics2D graphics2D, int n, int n2, int n3) {
        somePaint.setColor(n3);
        graphics2D.setStroke(somePaint);
        graphics2D.setFill(somePaint);
        graphics2D.fillAndStrokeRect(n, 0, n2, this.displayHeight);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateValue();
                break;
            }
            case 2: {
                break;
            }
            default: {
                AbstractWidget.logChannel.log(1000000, "DiagnosisWidgetEvolution#processModelUpdateEvent unsupported update type received: %1", (long)modelUpdateEvent.getUpdateType());
            }
        }
    }

    private void updateValue() {
        if (this.model != null) {
            int n = this.model.getModelType();
            if (n == 2) {
                this.imageType = ((ChoiceModelGUI)this.model).getValue();
            }
        } else {
            AbstractWidget.logChannel.log(10000, "DiagnosisWidgetEvolution#updateValue no model connected, model is: %1 - cannot read data", (Object)this.model);
        }
    }
}

