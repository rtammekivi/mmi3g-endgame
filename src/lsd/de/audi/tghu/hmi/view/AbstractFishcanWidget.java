/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractWidget;

public abstract class AbstractFishcanWidget
extends AbstractWidget {
    public static final int FULL = 0;
    public static final int SUBTITLE = 1;
    public static final int SPELLER = 2;
    protected int type = 0;

    public void setType(int n) {
        this.type = n;
    }

    public int getType() {
        return this.type;
    }

    public abstract int getPosSubtitleLine();

    public void setOpacity(final float n) {
        super.opacity = n;
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setOpacity(n);
            }
        }
    }

    public void setBorderOpacity(float f) {
        AbstractWidget.logChannel.log(1000000, "AbstractFishcan#setBorderOpacity this method has to be overwritten to animate Fishcan");
    }

    public void moveBorderComposites(float f) {
        AbstractWidget.logChannel.log(1000000, "AbstractFishcan#moveBorderComposites this method has to be overwritten to animate Fishcan");
    }
}

