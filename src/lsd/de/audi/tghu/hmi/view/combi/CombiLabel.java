/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.combi.AbstractCombiLabel;
import de.audi.tghu.hmi.view.combi.CombiController;
import de.audi.tghu.hmi.view.combi.CombiTitle;
import de.audi.tghu.hmi.view.combi.CombiUtil;
import de.audi.tghu.hmi.view.combi.CombiWidget;

public class CombiLabel
extends AbstractCombiLabel
implements CombiWidget,
CombiTitle {
    private int logicalID = -1;
    protected boolean dirtyFlag = false;
    private int type;
    private CombiController combiController;

    public void render(RedrawContext redrawContext) {
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (bl) {
            this.setDirtyFlag(true);
        }
    }

    protected void updateText() {
        super.updateText();
        this.setInvalid(true);
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        this.setInvalid(true);
    }

    public void setActive(boolean bl) {
        super.setActive(bl);
        this.setInvalid(true);
    }

    public void setHighlighted(boolean bl) {
        super.setHighlighted(bl);
        this.setInvalid(true);
    }

    public int getType() {
        return this.type;
    }

    public void setType(int n) {
        this.type = n;
    }

    public int getStatus() {
        return 0;
    }

    public void setCombiController(CombiController combiController) {
        this.combiController = combiController;
    }

    public void addDirtyCombiElements(CombiElementBank combiElementBank, boolean bl) {
        if (this.dirtyFlag && this.isVisible() && this.isActive()) {
            if (bl) {
                switch (this.logicalID) {
                    case 5: 
                    case 6: 
                    case 7: 
                    case 8: {
                        CombiTextElement combiTextElement = combiElementBank.getTextElementAt(this.logicalID);
                        combiTextElement.setText(this.text);
                        break;
                    }
                    default: {
                        CombiUtil.getLogChannel().log(100000000, "CombiLabel#addDirtyCombiElements() - logical id %1 not supported on hidden screens!", (long)this.logicalID);
                        break;
                    }
                }
            } else {
                CombiTextElement combiTextElement = combiElementBank.getTextElementAt(this.logicalID);
                combiTextElement.setText(this.text);
            }
        }
    }

    public boolean isCell() {
        return true;
    }

    public boolean isFrame() {
        return false;
    }

    public void setDirtyFlag(boolean bl) {
        this.dirtyFlag = bl;
    }

    public void setLogicalWidgetID(int n) {
        this.logicalID = n;
    }
}

