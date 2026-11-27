/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.RedrawContext;

public class ContainerWidget
extends AbstractWidget {
    public ContainerWidget() {
    }

    public ContainerWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    public void render(RedrawContext redrawContext) {
    }

    public void setOpacity(final float n) {
        super.setOpacity(n);
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setOpacity(n);
            }
        }
    }

    public void setEnabled(final boolean b) {
        super.setEnabled(b);
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setEnabled(b);
            }
        }
    }

    public void setVisible(final boolean b) {
        super.setVisible(b);
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setVisible(b);
            }
        }
    }
}

