/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.tghu.hmi.view.combi.CombiScreen;

public class CombiScreenWidget
extends CombiScreen {
    public static final int WIDTH = 400;
    public static final int HEIGHT = 300;

    public CombiScreenWidget() {
        this(0);
    }

    public CombiScreenWidget(int n) {
        super(n);
        this.setBounds(0, 0, 400, 300);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        this.terminal.getHWGManager().makeContextCurrent();
        super.processModelUpdateEvent(modelUpdateEvent);
    }

    public void triggerRepaint() {
        this.terminal.getRootWindow().repaint();
    }

    public void paint() {
        this.managePaint(this.terminal.getRedrawContext());
        super.paint();
    }
}

