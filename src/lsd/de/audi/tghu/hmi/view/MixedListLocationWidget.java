/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.modelaccess.LabelModelGUI;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractMixedListItemWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.ListLineDescription;

public class MixedListLocationWidget
extends AbstractMixedListItemWidget {
    private static final ListLineDescription lineDescriptionLocation = new ListLineDescription();

    public MixedListLocationWidget() {
        this.currentLineDescriptions = new ListLineDescription[1];
        this.currentLineDescriptions[0] = lineDescriptionLocation;
        this.cellTable = new AbstractCellWidget[1][1];
    }

    public void setVisible(boolean bl) {
        super.setVisible(bl);
        if (bl) {
            this.setCompositeDirty(0);
        } else if (this.composites != null && this.composites[0] != null) {
            this.composites[0].clearDrawables();
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 3) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    this.update();
                    break;
                }
                case 2: 
                case 3: {
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "MixedLocationWidget#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    public void readModelData() {
        if (this.children == null || this.children.size() != 1) {
            this.initializeCellsLocation();
        }
        if (this.model != null) {
            if (this.model.getModelType() == 3) {
                ((LabelCellWidget)this.cellTable[0][0]).setText(((LabelModelGUI)((Object)this.model)).getText());
            } else {
                ((LabelCellWidget)this.cellTable[0][0]).setText("wrong modeltype");
                AbstractWidget.logChannel.log(10000, "MixedLocationWidget#readModelData wrong model type: %1", (long)this.model.getModelType());
            }
        } else {
            ((LabelCellWidget)this.cellTable[0][0]).setText("no model present");
            AbstractWidget.logChannel.log(10000, "MixedLocationWidget#readModelData no model present");
        }
        this.setCompositeDirty(0);
    }

    public void update() {
        this.readModelData();
    }

    private void initializeCellsLocation() {
        AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
        LabelCellWidget labelCellWidget = abstractCellFactory.getLabelCell();
        labelCellWidget.setStandardComposite(this.composites, this.compositeDirty, 0);
        labelCellWidget.setHeight(this.height);
        labelCellWidget.setY(0);
        labelCellWidget.setHighlighted(true);
        labelCellWidget.setAlignment(2, 0, 0, -1);
        labelCellWidget.terminal = this.terminal;
        this.add(labelCellWidget);
        this.cellTable[0][0] = labelCellWidget;
    }

    static {
        MixedListLocationWidget.lineDescriptionLocation.evaluationDirection = 0;
        MixedListLocationWidget.lineDescriptionLocation.cellTypes = new int[]{1};
        MixedListLocationWidget.lineDescriptionLocation.cellAttributes = new int[1][8];
        MixedListLocationWidget.lineDescriptionLocation.cellSpaces = new int[0];
        int[] nArray = MixedListLocationWidget.lineDescriptionLocation.cellAttributes[0];
        nArray[0] = -1;
        nArray[1] = 0;
        nArray[2] = -1;
        nArray[3] = 0;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
    }
}

