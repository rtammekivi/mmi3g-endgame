/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractSideBarMenuWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ClockCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ICellManager;
import de.audi.tghu.hmi.view.ISideBarMenuManager;
import de.audi.tghu.hmi.view.SideBarChoiceWidget;

public class SideBarChoiceWidgetAsia
extends SideBarChoiceWidget
implements ICellManager {
    private ClockCellWidget clockCell = null;
    private boolean selected = false;

    public SideBarChoiceWidgetAsia() {
        this.role |= 0x820;
    }

    public void cellChanged(AbstractCellWidget abstractCellWidget) {
        this.setCompositeDirty(0);
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && this.hasState(36)) {
            int n = keyEvent.getKeyCode();
            switch (n) {
                case 17: {
                    keyEvent.consume();
                    this.selected = !this.selected;
                    if (this.parent != null && this.parent.isInstance(4096)) {
                        ((ISideBarMenuManager)((Object)this.parent)).selectionChanged(this);
                    }
                    if (!(this.model == null || this.model.getModelType() != 2)) {
                        ChoiceModelGUI choiceModelGUI = (ChoiceModelGUI)this.model;
                        choiceModelGUI.keyPressed();
                        choiceModelGUI.keyTyped();
                    }
                    break;
                }
                case 15: {
                    if (this.selected) {
                        keyEvent.consume();
                        this.selected = false;
                        if (!(this.parent == null || !this.parent.isInstance(4096))) {
                            ((ISideBarMenuManager)((Object)this.parent)).selectionChanged(this);
                        }
                    }
                    break;
                }
                default:
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (((AbstractSideBarMenuWidget)this.parent).getOpenCloseBehavior() == 5) {
            this.keyPressed(keyEvent);
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.selected) {
            wheelButtonEvent.consume();
        }
    }

    public void add(AbstractWidget abstractWidget) {
        if (abstractWidget instanceof ClockCellWidget) {
            this.clockCell = (ClockCellWidget)abstractWidget;
        }
        super.add(abstractWidget);
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.clockCell != null) {
            this.clockCell.setAlignment(2, 0, 0, -1);
            this.clockCell.setStandardComposite(this.composites, this.compositeDirty, 0);
        }
    }

    public void setInvalid(boolean bl) {
        super.setInvalid(bl);
        if (this.clockCell != null) {
            this.clockCell.setInvalid(bl);
        }
    }

    public boolean isSelected() {
        return this.selected;
    }
}

