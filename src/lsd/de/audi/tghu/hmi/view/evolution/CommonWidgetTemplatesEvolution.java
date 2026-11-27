/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.evolution;

import de.audi.tghu.hmi.view.LabelWidget;
import de.audi.tghu.hmi.view.evolution.SoftKeyWidgetEvolution;
import fi.hybrid.a2dg.SolidPaint;

public class CommonWidgetTemplatesEvolution {
    public static LabelWidget getEvolutionTitleLabel(int n) {
        LabelWidget labelWidget = new LabelWidget(203, 4, 390, 50);
        labelWidget.setAlignment(2, 5);
        labelWidget.setTextId(n);
        return labelWidget;
    }

    public static LabelWidget getEvolutionSubtitleLabel(int n) {
        LabelWidget labelWidget = new LabelWidget(155, 66, 490, 50);
        labelWidget.setAlignment(2, 5);
        labelWidget.setHighlighted(true);
        labelWidget.setTextId(n);
        return labelWidget;
    }

    public static LabelWidget createEvolutionSKNWLabel(int n, SolidPaint[] solidPaintArray) {
        LabelWidget labelWidget = new LabelWidget(11, 4, 208, 50);
        labelWidget.setAlignment(1, 5);
        labelWidget.setTextId(n);
        labelWidget.setPaints(solidPaintArray);
        labelWidget.setChainedAction(9, 1025);
        return labelWidget;
    }

    public static SoftKeyWidgetEvolution createEvolutionSKNW(int[] nArray) {
        SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(0, 45, 158, 195);
        softKeyWidgetEvolution.setBitmaps(nArray);
        softKeyWidgetEvolution.setListenEvent(9);
        softKeyWidgetEvolution.setEvent(131);
        return softKeyWidgetEvolution;
    }

    public static LabelWidget createEvolutionSKSWLabel(int n, SolidPaint[] solidPaintArray) {
        LabelWidget labelWidget = new LabelWidget(11, 419, 208, 50);
        labelWidget.setAlignment(1, 5);
        labelWidget.setTextId(n);
        labelWidget.setPaints(solidPaintArray);
        labelWidget.setChainedAction(9, 1025);
        return labelWidget;
    }

    public static SoftKeyWidgetEvolution createEvolutionSKSW(int[] nArray) {
        SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(0, 240, 157, 204);
        softKeyWidgetEvolution.setBitmaps(nArray);
        softKeyWidgetEvolution.setListenEvent(10);
        softKeyWidgetEvolution.setEvent(133);
        return softKeyWidgetEvolution;
    }

    public static LabelWidget createEvolutionSKNELabel(int n, SolidPaint[] solidPaintArray) {
        LabelWidget labelWidget = new LabelWidget(581, 4, 208, 50);
        labelWidget.setAlignment(3, 5);
        labelWidget.setTextId(n);
        labelWidget.setPaints(solidPaintArray);
        labelWidget.setChainedAction(9, 1025);
        return labelWidget;
    }

    public static SoftKeyWidgetEvolution createEvolutionSKNE(int[] nArray) {
        SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(642, 45, 158, 195);
        softKeyWidgetEvolution.setBitmaps(nArray);
        softKeyWidgetEvolution.setListenEvent(11);
        softKeyWidgetEvolution.setEvent(132);
        return softKeyWidgetEvolution;
    }

    public static LabelWidget createEvolutionSKSELabel(int n, SolidPaint[] solidPaintArray) {
        LabelWidget labelWidget = new LabelWidget(581, 419, 208, 50);
        labelWidget.setAlignment(3, 5);
        labelWidget.setTextId(n);
        labelWidget.setPaints(solidPaintArray);
        labelWidget.setChainedAction(9, 1025);
        return labelWidget;
    }

    public static SoftKeyWidgetEvolution createEvolutionSKSE(int[] nArray) {
        SoftKeyWidgetEvolution softKeyWidgetEvolution = new SoftKeyWidgetEvolution(643, 240, 157, 204);
        softKeyWidgetEvolution.setBitmaps(nArray);
        softKeyWidgetEvolution.setListenEvent(12);
        softKeyWidgetEvolution.setEvent(134);
        return softKeyWidgetEvolution;
    }
}

