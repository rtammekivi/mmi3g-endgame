// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiTextElement;
import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.atip.hmi.modelaccess.FastScrollingModelGUI;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.AbstractFastScrollWidget;

public class CombiFastScroll extends AbstractFastScrollWidget implements CombiWidget
{
    private int logicalID;
    protected boolean dirtyFlag;
    protected int currentValueID;
    protected String currentValueText;
    protected int maxValueID;
    protected String maxValueText;
    
    public CombiFastScroll() {
        this.logicalID = -1;
        this.dirtyFlag = false;
        this.currentValueID = -1;
        this.currentValueText = null;
        this.maxValueID = -1;
        this.maxValueText = null;
    }
    
    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        super.connected(hmiTerminalImpl, abstractScreenFactory, b);
        this.currentValueText = abstractScreenFactory.getText(this.currentValueID);
        this.maxValueText = abstractScreenFactory.getText(this.maxValueID);
        this.setInvalid(true);
    }
    
    public void keyPressed(final KeyEvent keyEvent) {
        CombiUtil.getLogChannel().log(10000000, "CombiFastScroll#keyPressed( %1 )", keyEvent);
        if (!keyEvent.isConsumed() && this.hasState(36) && keyEvent.getKeyCode() == 20 && super.model != null) {
            if (super.model.getModelType() == 14) {
                keyEvent.consume();
                final FastScrollingModelGUI fastScrollingModelGUI = (FastScrollingModelGUI)super.model;
                fastScrollingModelGUI.keyPressed();
                fastScrollingModelGUI.keyTyped();
            }
            else {
                AbstractWidget.logChannel.log(10000, "CombiFastScroll#keyPressed unknown modelType %1", super.model.getModelType());
            }
        }
    }
    
    public void keyTurned(final WheelButtonEvent wheelButtonEvent) {
        super.keyTurned(wheelButtonEvent);
        this.setInvalid(true);
    }
    
    public void render(final RedrawContext redrawContext) {
    }
    
    public void setInvalid(final boolean invalid) {
        super.setInvalid(invalid);
        if (invalid) {
            this.setDirtyFlag(true);
        }
    }
    
    public void setCurrentValueID(final int currentValueID) {
        this.currentValueID = currentValueID;
    }
    
    public void setMaxValueID(final int maxValueID) {
        this.maxValueID = maxValueID;
    }
    
    protected String getCurrentValueText() {
        return this.currentValueText + ' ' + super.currentValue;
    }
    
    protected String getMaxValueText() {
        return this.maxValueText + ' ' + super.maxValue;
    }
    
    public void addDirtyCombiElements(final CombiElementBank combiElementBank, final boolean b) {
        if (this.dirtyFlag && this.isOnScreen()) {
            final CombiTextElement textElement = combiElementBank.getTextElementAt(this.logicalID);
            if (textElement != null) {
                textElement.setText(this.getCurrentValueText());
                textElement.setHighlighted(false);
            }
            final CombiTextElement textElement2 = combiElementBank.getTextElementAt(this.logicalID + 1);
            if (textElement2 != null) {
                textElement2.setText(this.getMaxValueText());
                textElement2.setHighlighted(false);
            }
        }
    }
    
    public boolean isCell() {
        return true;
    }
    
    public boolean isFrame() {
        return false;
    }
    
    public void setDirtyFlag(final boolean dirtyFlag) {
        this.dirtyFlag = dirtyFlag;
    }
    
    public void setLogicalWidgetID(final int logicalID) {
        this.logicalID = logicalID;
    }
}
