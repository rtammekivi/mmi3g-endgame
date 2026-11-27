/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractCellWidget;

public abstract class AbstractRangeCellWidget
extends AbstractCellWidget {
    protected int currentValue = 0;
    protected int maximum = 1;
    protected int minimum = 0;
    protected int steps = 1;

    public AbstractRangeCellWidget() {
        super(7);
    }

    public void setLimits(int n, int n2, int n3) {
        if (n3 < 1) {
            n3 = 1;
        }
        this.minimum = n;
        this.maximum = n2;
        this.steps = n3;
    }

    public void setValue(int n) {
        this.currentValue = n;
    }
}

