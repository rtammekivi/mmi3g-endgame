/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.hmi.combi.CombiCursorBarElement;
import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.tghu.combi.app.CombiAbstractFrame;

public class CombiListFrame
extends CombiAbstractFrame {
    private CombiTextElement ciElementSubtitle;
    private CombiTextElement ciElementListLine1;
    private CombiTextElement ciElementListLine2;
    private CombiTextElement ciElementListLine3;
    private CombiTextElement ciElementListLine4;
    private CombiCursorBarElement ciElementListCursorBar;

    public CombiListFrame() {
        this.setUpdated(false);
        this.ciElementListCursorBar = new CombiCursorBarElement();
        this.ciElementListLine1 = new CombiTextElement();
        this.ciElementListLine2 = new CombiTextElement();
        this.ciElementListLine3 = new CombiTextElement();
        this.ciElementListLine4 = new CombiTextElement();
        this.ciElementSubtitle = new CombiTextElement();
    }

    public CombiListFrame(CombiElementBank combiElementBank) {
        this.copyData(combiElementBank, false);
    }

    public CombiListFrame(CombiElementBank combiElementBank, boolean bl) {
        this.copyData(combiElementBank, bl);
    }

    protected CombiListFrame(String string, String string2, String string3, String string4, String string5, int n, int n2) {
        this.setUpdated(true);
        this.ciElementSubtitle = new CombiTextElement();
        this.ciElementSubtitle.text = string;
        this.ciElementSubtitle.dirty = true;
        this.ciElementListLine1 = new CombiTextElement();
        this.ciElementListLine1.text = string2;
        this.ciElementListLine1.dirty = true;
        this.ciElementListLine2 = new CombiTextElement();
        this.ciElementListLine2.text = string3;
        this.ciElementListLine2.dirty = true;
        this.ciElementListLine3 = new CombiTextElement();
        this.ciElementListLine3.text = string4;
        this.ciElementListLine3.dirty = true;
        this.ciElementListLine4 = new CombiTextElement();
        this.ciElementListLine4.text = string5;
        this.ciElementListLine4.dirty = true;
        this.ciElementListCursorBar = new CombiCursorBarElement();
        this.ciElementListCursorBar.position = n;
        this.ciElementListCursorBar.dirty = true;
        this.ciElementListCursorBar.showCursor = true;
        this.ciElementListCursorBar.showArrowDown = true;
        this.ciElementListCursorBar.showArrowUp = true;
    }

    public void copyData(CombiElementBank combiElementBank, boolean bl) {
        this.setUpdated(false);
        if (this.ciElementListCursorBar == null) {
            this.ciElementListCursorBar = new CombiCursorBarElement();
            this.ciElementListLine1 = new CombiTextElement();
            this.ciElementListLine2 = new CombiTextElement();
            this.ciElementListLine3 = new CombiTextElement();
            this.ciElementListLine4 = new CombiTextElement();
            this.ciElementSubtitle = new CombiTextElement();
        }
        if (combiElementBank.getCursorBarElement().dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getCursorBarElement().copy(this.ciElementListCursorBar);
            combiElementBank.getCursorBarElement().dirty = false;
            this.ciElementListCursorBar.dirty = true;
        }
        if (combiElementBank.getTextElementAt((int)1).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(1).copy(this.ciElementListLine1);
            combiElementBank.getTextElementAt((int)1).dirty = false;
            this.ciElementListLine1.dirty = true;
            if (combiElementBank.getTextElementAt((int)1).text == null) {
                this.ciElementListLine1.text = "";
            }
        }
        if (combiElementBank.getTextElementAt((int)2).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(2).copy(this.ciElementListLine2);
            combiElementBank.getTextElementAt((int)2).dirty = false;
            this.ciElementListLine2.dirty = true;
            if (combiElementBank.getTextElementAt((int)2).text == null) {
                this.ciElementListLine2.text = "";
            }
        }
        if (combiElementBank.getTextElementAt((int)3).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(3).copy(this.ciElementListLine3);
            combiElementBank.getTextElementAt((int)3).dirty = false;
            this.ciElementListLine3.dirty = true;
            if (combiElementBank.getTextElementAt((int)3).text == null) {
                this.ciElementListLine3.text = "";
            }
        }
        if (combiElementBank.getTextElementAt((int)4).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(4).copy(this.ciElementListLine4);
            combiElementBank.getTextElementAt((int)4).dirty = false;
            this.ciElementListLine4.dirty = true;
            if (combiElementBank.getTextElementAt((int)4).text == null) {
                this.ciElementListLine4.text = "";
            }
        }
        if (combiElementBank.getTextElementAt((int)13).dirty || bl) {
            this.setUpdated(true);
            combiElementBank.getTextElementAt(13).copy(this.ciElementSubtitle);
            combiElementBank.getTextElementAt((int)13).dirty = false;
            this.ciElementSubtitle.dirty = true;
            if (combiElementBank.getTextElementAt((int)13).text == null) {
                this.ciElementSubtitle.text = "";
            }
        }
    }

    public CombiTextElement getCiElementListLine1() {
        return this.ciElementListLine1;
    }

    public CombiTextElement getCiElementListLine2() {
        return this.ciElementListLine2;
    }

    public CombiTextElement getCiElementListLine3() {
        return this.ciElementListLine3;
    }

    public CombiTextElement getCiElementListLine4() {
        return this.ciElementListLine4;
    }

    public CombiCursorBarElement getCiElementListCursorBar() {
        return this.ciElementListCursorBar;
    }

    public CombiTextElement getCiElementSubtitle() {
        return this.ciElementSubtitle;
    }

    public void deinitialize() {
        this.ciElementListCursorBar.dirty = false;
        this.ciElementListLine1.dirty = false;
        this.ciElementListLine2.dirty = false;
        this.ciElementListLine3.dirty = false;
        this.ciElementListLine4.dirty = false;
        this.ciElementSubtitle.dirty = false;
        this.setDSIResponseExpected(false);
        this.setUpdated(false);
    }
}

