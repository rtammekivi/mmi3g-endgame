package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.RangeModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractRangeWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.TextElement;

public class TrackProgressWidgetEvolution
extends AbstractRangeWidget {
    private static final int TIME_GAP = 14;
    private static final int BAR_HEIGHT = 6;
    private static final int KNOB_SIZE = 16;
    private static final int TRACK_COLOR = -11513776;
    private static final int FILL_COLOR = -3407872;
    private static final int KNOB_COLOR = -1;
    private Bitmap bar;
    private Path path;
    private SolidPaint trackPaint;
    private SolidPaint fillPaint;
    private SolidPaint knobPaint;
    private TextElement elapsedText;
    private TextElement remainingText;

    public TrackProgressWidgetEvolution(int n, int n2, int n3, int n4) {
        this.setBounds(n, n2, n3, n4);
        this.depth = 50;
        this.maximum = 0;
    }

    protected int getCompositeCount() {
        return 1;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.setCompositeDirty(0);
    }

    public void disconnecting() {
        HWGManager hWGManager = this.terminal.getHWGManager();
        this.freeComposites();
        if (this.bar != null) {
            hWGManager.destroyDrawable(this.bar);
            this.bar = null;
        }
        if (this.elapsedText != null) {
            hWGManager.destroyDrawable(this.elapsedText);
            this.elapsedText = null;
        }
        if (this.remainingText != null) {
            hWGManager.destroyDrawable(this.remainingText);
            this.remainingText = null;
        }
        this.propagateDisconnecting();
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (this.model == null || modelUpdateEvent.getModelId() != this.model.getID() || modelUpdateEvent.getModelType() != 5) {
            return;
        }
        switch (modelUpdateEvent.getUpdateType()) {
            case 1:
            case 4: {
                this.updateValue();
                this.setCompositeDirty(0);
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                break;
            }
            default:
        }
    }

    protected void updateValue() {
        if (this.model instanceof RangeModelGUI) {
            RangeModelGUI rangeModelGUI = (RangeModelGUI)this.model;
            this.minimum = rangeModelGUI.getMinimum();
            this.maximum = rangeModelGUI.getMaximum();
            this.currentValue = rangeModelGUI.getValue();
        }
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (bl) {
            this.setCompositeDirty(0);
        } else if (this.composites[0] != null) {
            this.composites[0].clearDrawables();
        }
    }

    public void render(RedrawContext redrawContext) {
        if (!this.compositeDirty[0]) {
            return;
        }
        Composite composite = this.initializeDefaultComposite(redrawContext, this.depth);
        composite.clearDrawables();
        int n = this.maximum - this.minimum;
        if (n <= 0 || !this.isVisible()) {
            return;
        }
        int n2 = Math.max(0, Math.min(this.currentValue - this.minimum, n));
        Font font = redrawContext.getCurrentFont();
        int n4 = redrawContext.getColor(this.getCurrentVisState());
        int n5 = this.terminal.getStringUtility().calculateBaselineY(this.height, font, 5);
        this.remainingText = this.text(this.remainingText, font, n4, "-" + TrackProgressWidgetEvolution.toTime(n));
        int n6 = Math.min(this.remainingText.getWidth() + TIME_GAP, (this.width - 4 * KNOB_SIZE) / 2);
        this.remainingText.setString("-" + TrackProgressWidgetEvolution.toTime(n - n2));
        this.elapsedText = this.text(this.elapsedText, font, n4, TrackProgressWidgetEvolution.toTime(n2));
        int n3 = this.width - 2 * n6;
        this.renderBar(n3, (int)((long)(n3 - KNOB_SIZE) * n2 / n));
        composite.addDrawable(this.bar, 0);
        this.bar.setPosition(n6, 0);
        this.elapsedText.setPosition(Math.max(0, n6 - TIME_GAP - this.elapsedText.getWidth()), n5);
        this.remainingText.setPosition(Math.max(0, this.width - this.remainingText.getWidth()), n5);
        composite.addDrawable(this.elapsedText, 0);
        composite.addDrawable(this.remainingText, 0);
    }

    private TextElement text(TextElement textElement, Font font, int n, String string) {
        if (textElement == null) {
            return this.terminal.getHWGManager().getTextElement(font, string, n);
        }
        if (textElement.getFont() != font) {
            textElement.setFont(font);
        }
        textElement.setString(string);
        textElement.setColor(n);
        return textElement;
    }

    private void renderBar(int n, int n2) {
        if (this.bar == null) {
            this.bar = this.terminal.getHWGManager().getBitmap(1, this.width, this.height);
            this.path = new Path(16, 64);
            this.trackPaint = new SolidPaint(TRACK_COLOR);
            this.fillPaint = new SolidPaint(FILL_COLOR);
            this.knobPaint = new SolidPaint(KNOB_COLOR);
        }
        int n3 = KNOB_SIZE / 2;
        int n4 = (this.height - BAR_HEIGHT) / 2;
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.bar);
        graphics2D.clear(0);
        graphics2D.setRenderingQuality(Graphics2D.RENDERING_QUALITY_BEST);
        this.fill(graphics2D, this.trackPaint, n3, n4, n - KNOB_SIZE, BAR_HEIGHT, BAR_HEIGHT);
        if (n2 > 0) {
            this.fill(graphics2D, this.fillPaint, n3, n4, n2, BAR_HEIGHT, BAR_HEIGHT);
        }
        this.fill(graphics2D, this.knobPaint, n2, (this.height - KNOB_SIZE) / 2, KNOB_SIZE, KNOB_SIZE, KNOB_SIZE);
        graphics2D.releaseTarget();
    }

    private void fill(Graphics2D graphics2D, SolidPaint solidPaint, int n, int n2, int n3, int n4, int n5) {
        this.path.clear();
        this.path.appendRoundedRectangle(n, n2, n3, n4, n5, n5);
        graphics2D.setFill(solidPaint);
        graphics2D.fillPath(this.path);
    }

    private static String toTime(int n) {
        int n2 = n / 3600;
        int n3 = n / 60 % 60;
        int n4 = n % 60;
        StringBuffer stringBuffer = new StringBuffer(8);
        if (n2 > 0) {
            stringBuffer.append(n2).append(':');
            if (n3 < 10) {
                stringBuffer.append('0');
            }
        }
        stringBuffer.append(n3).append(':');
        if (n4 < 10) {
            stringBuffer.append('0');
        }
        return stringBuffer.append(n4).toString();
    }
}
