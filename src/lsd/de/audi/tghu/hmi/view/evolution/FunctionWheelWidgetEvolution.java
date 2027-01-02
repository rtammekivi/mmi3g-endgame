/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractFunctionWheelWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.Theme;

public class FunctionWheelWidgetEvolution
extends AbstractFunctionWheelWidget {
    private boolean rowLaidOut = false;

    public FunctionWheelWidgetEvolution(int n) {
        super(n);
    }

    public FunctionWheelWidgetEvolution(int n, int n2, int n3, int n4, int n5) {
        super(n);
        this.setBounds(n2, n3, n4, n5);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        if (Theme.isEnabled() && !this.rowLaidOut) {
            this.layoutRow();
            this.rowLaidOut = true;
        }
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    public void disconnecting() {
        this.connected = false;
        this.propagateDisconnecting();
        super.disconnecting();
    }

    public void render(RedrawContext redrawContext) {
    }

    protected void updateTooltip() {
        if (this.tooltip != null) {
            if (this.buttons[this.focusedPosition].isEnabled()) {
                this.tooltip.setStatus(this.focusedPosition);
                this.tooltip.setVisible(true);
            } else {
                this.tooltip.setVisible(false);
            }
        }
    }
}

