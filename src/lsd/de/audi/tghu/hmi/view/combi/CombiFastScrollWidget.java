/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.CombiFastScroll;
import fi.hybrid.hwg.TextElement;

public class CombiFastScrollWidget
extends CombiFastScroll {
    private static final int COMPOSITE_BACKGROUND = 0;
    private TextElement currNumberTextElement = null;
    private TextElement maxNumberTextElement = null;

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.setCompositesDirty(true);
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        super.disconnecting();
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.currNumberTextElement != null) {
            hWGManager.destroyDrawable(this.currNumberTextElement);
            this.currNumberTextElement = null;
        }
        if (this.maxNumberTextElement != null) {
            hWGManager.destroyDrawable(this.maxNumberTextElement);
            this.maxNumberTextElement = null;
        }
    }

    public int getCompositeCount() {
        return 1;
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        super.keyTurned(wheelButtonEvent);
        this.setCompositeDirty(0);
    }

    public void render(RedrawContext redrawContext) {
        this.initializeHWGElements(redrawContext);
        if (this.compositeDirty[0]) {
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
        if (this.currNumberTextElement == null) {
            this.currNumberTextElement = hWGManager.getTextElement(redrawContext.getCurrentFont(), "", redrawContext.getColor(1));
            this.currNumberTextElement.setPosition(0, 10);
            this.currNumberTextElement.setBaselinePos(0, 15);
            this.composites[0].addDrawable(this.currNumberTextElement, 20);
        }
        if (this.maxNumberTextElement == null) {
            this.maxNumberTextElement = hWGManager.getTextElement(redrawContext.getCurrentFont(), "", redrawContext.getColor(1));
            this.maxNumberTextElement.setPosition(0, 50);
            this.maxNumberTextElement.setBaselinePos(0, 15);
            this.composites[0].addDrawable(this.maxNumberTextElement, 20);
        }
    }

    private void updatePositionTextElements() {
        this.currNumberTextElement.setString(this.getCurrentValueText());
        this.maxNumberTextElement.setString(this.getMaxValueText());
    }
}

