/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractFastScrollWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.TextElement;

public class FastScrollWidgetEvolution
extends AbstractFastScrollWidget {
    private static final int COMPOSITE_BACKGROUND = 0;
    private static final int COMPOSITE_BAR_BACKGROUND = 1;
    private static final int COMPOSITE_BAR_SLIDER = 2;
    private static final int SLIDER_MIN_HEIGHT = 18;
    private static final int SLIDER_MAX_HEIGHT = 78;
    private static final int BAR_X = 1;
    private static final int BAR_Y = 1;
    private static final int BAR_WIDTH = 12;
    private static final int BAR_HEIGHT = 206;
    private static final int BAR_CONTENT_HEIGHT = 200;
    private static final int SLIDER_TEXTURE_X = 3;
    private static final int SLIDER_TEXTURE_WIDTH = 6;
    private static final int SLIDER_TEXTURE_HEIGHT = 103;
    private TextElement currNumberTextElement = null;
    private TextElement maxNumberTextElement = null;
    private Bitmap sliderTexture = null;
    private Path sliderPath = null;
    private int renderedSliderHeight = -1;

    public FastScrollWidgetEvolution() {
    }

    public FastScrollWidgetEvolution(int n, int n2, int n3, int n4) {
        this.setBounds(n, n2, n3, n4);
    }

    public int getCompositeCount() {
        return 3;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.setCompositesDirty(true);
    }

    public void disconnecting() {
        super.disconnecting();
        this.freeComposites();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.currNumberTextElement != null) {
            hWGManager.destroyDrawable(this.currNumberTextElement);
            this.currNumberTextElement = null;
        }
        if (this.maxNumberTextElement != null) {
            hWGManager.destroyDrawable(this.maxNumberTextElement);
            this.maxNumberTextElement = null;
        }
        if (this.sliderTexture != null) {
            hWGManager.destroyDrawable(this.sliderTexture);
            this.sliderTexture = null;
        }
        this.renderedSliderHeight = -1;
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        super.keyTurned(wheelButtonEvent);
        this.setCompositeDirty(2);
    }

    public void render(RedrawContext redrawContext) {
        this.initializeHWGElements(redrawContext);
        if (this.compositeDirty[1]) {
            this.renderBarBackground(redrawContext);
        }
        if (this.compositeDirty[2]) {
            this.renderBarSlider(redrawContext);
            this.updatePositionTextElements();
        }
    }

    private void initializeHWGElements(RedrawContext redrawContext) {
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getComposite(this.width, this.height);
            hWGManager.addDrawable(this.composites[0], 60);
            this.composites[0].setPosition(this.x, this.y);
            this.composites[0].setOpacity(this.opacity);
        }
        if (this.composites[1] == null) {
            this.composites[1] = hWGManager.getComposite(12, 206);
            this.composites[0].addDrawable(this.composites[1], 60);
            this.composites[1].setPosition(1, 1);
        }
        if (this.currNumberTextElement == null) {
            this.currNumberTextElement = hWGManager.getTextElement(redrawContext.getCurrentFont(), "", redrawContext.getColor(1));
            this.currNumberTextElement.setPosition(40, 109);
            this.currNumberTextElement.setBaselinePos(0, 30);
            this.composites[0].addDrawable(this.currNumberTextElement, 20);
        }
        if (this.maxNumberTextElement == null) {
            this.maxNumberTextElement = hWGManager.getTextElement(redrawContext.getCurrentFont(), "", redrawContext.getColor(1));
            this.maxNumberTextElement.setPosition(40, 159);
            this.maxNumberTextElement.setBaselinePos(0, 30);
            this.composites[0].addDrawable(this.maxNumberTextElement, 20);
        }
        if (this.composites[2] == null) {
            this.composites[2] = hWGManager.getComposite(6, 103);
            this.composites[1].addDrawable(this.composites[2], 100);
        }
        if (this.sliderTexture == null) {
            this.sliderTexture = hWGManager.getBitmap(3, 6, 103);
            this.composites[2].addDrawable(this.sliderTexture, 50);
        }
        if (this.sliderPath == null) {
            this.sliderPath = new Path(2, 4);
        }
    }

    private void updatePositionTextElements() {
        String string = "Aktuell: ";
        String string2 = "Gesamt: ";
        if (this.textIDs != null && this.textIDs.length > 1 && this.screenFactory != null) {
            string = this.screenFactory.getText(this.textIDs[0]);
            string2 = this.screenFactory.getText(this.textIDs[1]);
        } else {
            AbstractWidget.logChannel.log(10000, "FastScrollWidgetBasic#updatePositionTextElements textIDs array is null or too short - textIDs: %1 screenFactory: %2 ", (Object)this.textIDs, (Object)this.screenFactory);
        }
        this.currNumberTextElement.setString(string + this.currentValue);
        this.maxNumberTextElement.setString(string2 + this.maxValue);
    }

    private void renderBarBackground(RedrawContext redrawContext) {
        Bitmap bitmap = this.getBitmap(0);
        this.composites[1].addDrawable(bitmap, 110);
    }

    private void renderBarSlider(RedrawContext redrawContext) {
        int n = this.calculateSliderHeight();
        if (n != this.renderedSliderHeight) {
            this.renderSlider(redrawContext, n);
        }
        int n2 = this.calculateSliderYPosition(n);
        this.composites[2].setPosition(3, n2);
    }

    private void renderSlider(RedrawContext redrawContext, int n) {
        this.sliderPath.clear();
        this.sliderPath.appendLine(3.0f, 3.0f, 3.0f, (float)n + 3.0f);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(this.sliderTexture);
        graphics2D.clear(0);
        graphics2D.setStroke(RedrawContext.whitePaint);
        graphics2D.setStrokeCapStyle(5889);
        graphics2D.setStrokeWidth(6.0f);
        graphics2D.strokePath(this.sliderPath);
        graphics2D.releaseTarget();
        this.sliderTexture.setModulateColor(redrawContext.getColor(1));
        this.renderedSliderHeight = n;
    }

    private int calculateSliderHeight() {
        int n2 = this.maxValue - this.minValue;
        if (n2 < 1) {
            n2 = 1;
        }
        int n;
        if ((n = 20000 / n2) < 18) {
            n = 18;
        } else if (n > 78) {
            n = 78;
        }
        return n;
    }

    private int calculateSliderYPosition(int n) {
        float f = this.maxValue - this.minValue;
        if (f < 1.0f) {
            f = 1.0f;
        }
        return (int)((float)(193 - n) / f * (float)this.currentValue + 0.5f) + 3;
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: 
            case 4: {
                this.setCompositeDirty(2);
                break;
            }
            default:
        }
        super.processModelUpdateEvent(modelUpdateEvent);
    }
}

