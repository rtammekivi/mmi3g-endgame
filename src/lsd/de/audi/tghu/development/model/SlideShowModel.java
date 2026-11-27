/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.model;

import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.renderer.ScreenRenderer;

public class SlideShowModel
extends ScreenElementModel {
    public SlideShowModel() {
        super(12, 1);
    }

    public SlideShowModel(int n, int n2) {
        super(n, n2);
    }

    public boolean areRequiredFieldsSet() {
        return this.isLabelSet;
    }

    public void performAction() {
        try {
            ScreenRenderer.getInstance().enterSlideShowScreen(this);
        }
        catch (Exception exception) {
            exception.printStackTrace();
        }
    }

    public void updateData(int n, long l, Object object) {
    }
}

