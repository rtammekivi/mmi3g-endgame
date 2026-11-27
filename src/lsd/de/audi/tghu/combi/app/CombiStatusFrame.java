/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiIntegerElement;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.tghu.combi.app.CombiAbstractFrame;

public class CombiStatusFrame
extends CombiAbstractFrame {
    private CombiTextElement ciElementTitle;
    private CombiTextElement ciElementTitleCenter;
    private CombiTextElement ciElementSubtitle;
    private CombiTextElement ciElementBargraph;
    private CombiIntegerElement style;
    private boolean bargraphVisible;

    public CombiStatusFrame() {
        this.setUpdated(false);
        this.bargraphVisible = false;
        this.ciElementTitle = new CombiTextElement();
        this.ciElementTitleCenter = new CombiTextElement();
        this.ciElementBargraph = new CombiTextElement();
        this.ciElementSubtitle = new CombiTextElement();
        this.style = new CombiIntegerElement();
    }

    public CombiStatusFrame(CombiElementBank combiElementBank) {
        this.copyData(combiElementBank, false);
    }

    public CombiStatusFrame(CombiElementBank combiElementBank, boolean bl) {
        this.copyData(combiElementBank, bl);
    }

    protected CombiStatusFrame(String string, String string2, String string3, int n, boolean bl, int n2) {
        this.setUpdated(true);
        this.ciElementTitle = new CombiTextElement();
        this.ciElementTitleCenter = new CombiTextElement();
        if (bl) {
            this.ciElementTitleCenter.text = string;
            this.ciElementTitle.text = "FEHLER #732";
            this.bargraphVisible = true;
        } else {
            this.ciElementTitleCenter.text = "FEHLER #932";
            this.ciElementTitle.text = string;
            this.bargraphVisible = false;
        }
        this.ciElementSubtitle = new CombiTextElement();
        this.ciElementSubtitle.text = string3;
        this.ciElementBargraph = new CombiTextElement();
        this.ciElementBargraph.text = string2;
        this.style = new CombiIntegerElement();
        this.style.value = n;
        this.style.dirty = true;
        if (n2 == 0) {
            this.ciElementTitle.dirty = true;
            this.ciElementTitleCenter.dirty = true;
            this.ciElementSubtitle.dirty = true;
            this.ciElementBargraph.dirty = true;
        } else if (n2 == 1) {
            this.ciElementTitleCenter.dirty = true;
        } else if (n2 == 2) {
            this.ciElementBargraph.dirty = true;
        }
    }

    public void copyData(CombiElementBank combiElementBank, boolean bl) {
        this.setUpdated(false);
        this.bargraphVisible = false;
        if (this.ciElementTitle == null) {
            this.ciElementTitle = new CombiTextElement();
            this.ciElementTitleCenter = new CombiTextElement();
            this.ciElementBargraph = new CombiTextElement();
            this.ciElementSubtitle = new CombiTextElement();
            this.style = new CombiIntegerElement();
        }
        combiElementBank.getIntegerElementAt(20).copy(this.style);
        combiElementBank.getIntegerElementAt((int)20).dirty = false;
        this.bargraphVisible = combiElementBank.isReceptionBarElementAvailable();
        if (combiElementBank.getTextElementAt((int)9).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(9).copy(this.ciElementTitle);
            combiElementBank.getTextElementAt((int)9).dirty = false;
            this.ciElementTitle.dirty = true;
            if (combiElementBank.getTextElementAt((int)9).text == null) {
                this.ciElementTitle.text = "";
            }
        }
        if (combiElementBank.getTextElementAt((int)12).dirty) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(12).copy(this.ciElementBargraph);
            combiElementBank.getTextElementAt((int)12).dirty = false;
            this.ciElementBargraph.dirty = true;
            if (combiElementBank.getTextElementAt((int)12).text == null) {
                this.ciElementBargraph.text = "";
            }
        }
        if (combiElementBank.getTextElementAt((int)11).dirty) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(11).copy(this.ciElementTitleCenter);
            combiElementBank.getTextElementAt((int)11).dirty = false;
            this.ciElementTitleCenter.dirty = true;
            if (combiElementBank.getTextElementAt((int)11).text == null) {
                this.ciElementTitleCenter.text = "";
            }
        }
        if (combiElementBank.getTextElementAt((int)13).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(13).copy(this.ciElementSubtitle);
            combiElementBank.getTextElementAt((int)13).dirty = false;
            if (combiElementBank.getTextElementAt((int)13).text == null) {
                this.ciElementSubtitle.text = "";
            }
            this.ciElementSubtitle.dirty = true;
        }
    }

    public CombiTextElement getCiElementTitle() {
        return this.ciElementTitle;
    }

    public CombiTextElement getCiElementTitleCenter() {
        return this.ciElementTitleCenter;
    }

    public CombiTextElement getCiElementBargraph() {
        return this.ciElementBargraph;
    }

    public CombiTextElement getCiElementSubtitle() {
        return this.ciElementSubtitle;
    }

    public CombiIntegerElement getCiElementStyle() {
        return this.style;
    }

    public CombiIntegerElement getStyle() {
        return this.style;
    }

    public void setStyle(int n) {
        this.style.value = n;
        this.style.dirty = true;
    }

    public boolean isBargraphVisible() {
        return this.bargraphVisible;
    }

    public void setBargraphVisible(boolean bl) {
        this.bargraphVisible = bl;
    }

    public void deinitialize() {
        this.bargraphVisible = false;
        this.ciElementTitle.dirty = false;
        this.ciElementTitle.text = "";
        this.ciElementTitleCenter.dirty = false;
        this.ciElementTitleCenter.text = "";
        this.ciElementBargraph.dirty = false;
        this.ciElementBargraph.text = "";
        this.ciElementSubtitle.dirty = false;
        this.ciElementSubtitle.text = "";
        this.style.dirty = false;
        this.style.value = -1;
        this.setDSIResponseExpected(false);
        this.setUpdated(false);
    }
}

