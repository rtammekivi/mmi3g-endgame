/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractCheckBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractComboBoxCellWidget;
import de.audi.tghu.hmi.view.AbstractRangeCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ChoiceLabelCellWidget;
import de.audi.tghu.hmi.view.ContainerCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ImageCellWidget;
import de.audi.tghu.hmi.view.ImageLabelCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.WidgetConstants;
import java.util.ArrayList;
import java.util.Iterator;

public abstract class AbstractCellFactory
implements WidgetConstants {
    protected ArrayList checkBoxCellPool = null;
    protected ArrayList choiceImageCellPool = null;
    protected ArrayList choiceLabelCellPool = null;
    protected ArrayList comboBoxCellPool = null;
    protected ArrayList containerCellPool = null;
    protected ArrayList imageCellPool = null;
    protected ArrayList imageLabelCellPool = null;
    protected ArrayList labelCellPool = null;
    protected ArrayList rangeCellPool = null;
    protected HMITerminalImpl terminal;
    private static int labelCellStatisticCounter = 0;

    public abstract AbstractCheckBoxCellWidget getCheckBoxCell();

    public ChoiceImageCellWidget getChoiceImageCell() {
        ChoiceImageCellWidget choiceImageCellWidget = null;
        int n = this.choiceImageCellPool.size();
        if (n > 0) {
            choiceImageCellWidget = (ChoiceImageCellWidget)this.choiceImageCellPool.remove(n - 1);
        } else {
            choiceImageCellWidget = new ChoiceImageCellWidget();
            choiceImageCellWidget.setPooled(true);
        }
        return choiceImageCellWidget;
    }

    public ContainerCellWidget getContainerCell() {
        ContainerCellWidget containerCellWidget = null;
        int n = this.containerCellPool.size();
        if (n > 0) {
            containerCellWidget = (ContainerCellWidget)this.containerCellPool.remove(n - 1);
        } else {
            containerCellWidget = new ContainerCellWidget();
            containerCellWidget.setPooled(true);
        }
        return containerCellWidget;
    }

    public ChoiceLabelCellWidget getChoiceLabelCell() {
        ChoiceLabelCellWidget choiceLabelCellWidget = null;
        int n = this.choiceLabelCellPool.size();
        if (n > 0) {
            choiceLabelCellWidget = (ChoiceLabelCellWidget)this.choiceLabelCellPool.remove(n - 1);
        } else {
            choiceLabelCellWidget = new ChoiceLabelCellWidget();
            choiceLabelCellWidget.setPooled(true);
            ++labelCellStatisticCounter;
        }
        return choiceLabelCellWidget;
    }

    public abstract AbstractComboBoxCellWidget getComboBoxCell();

    public ImageCellWidget getImageCell() {
        ImageCellWidget imageCellWidget = null;
        int n = this.imageCellPool.size();
        if (n > 0) {
            imageCellWidget = (ImageCellWidget)this.imageCellPool.remove(n - 1);
        } else {
            imageCellWidget = new ImageCellWidget();
            imageCellWidget.setPooled(true);
        }
        return imageCellWidget;
    }

    public ImageLabelCellWidget getImageLabelCell() {
        ImageLabelCellWidget imageLabelCellWidget = null;
        int n = this.imageLabelCellPool.size();
        if (n > 0) {
            imageLabelCellWidget = (ImageLabelCellWidget)this.imageLabelCellPool.remove(n - 1);
        } else {
            imageLabelCellWidget = new ImageLabelCellWidget();
            imageLabelCellWidget.setPooled(true);
            ++labelCellStatisticCounter;
        }
        return imageLabelCellWidget;
    }

    public LabelCellWidget getLabelCell() {
        LabelCellWidget labelCellWidget = null;
        int n = this.labelCellPool.size();
        if (n > 0) {
            labelCellWidget = (LabelCellWidget)this.labelCellPool.remove(n - 1);
        } else {
            labelCellWidget = new LabelCellWidget();
            labelCellWidget.setPooled(true);
            ++labelCellStatisticCounter;
        }
        return labelCellWidget;
    }

    public abstract AbstractRangeCellWidget getRangeCell();

    public void releaseCell(AbstractCellWidget abstractCellWidget) {
        if (abstractCellWidget != null) {
            AbstractWidget.logChannel.log(10000000, "AbstractCellFactory#releaseCell: cellType: %1 ", (long)abstractCellWidget.getCellType());
            if (abstractCellWidget.model != null) {
                AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: model is not null at: %1 ", (Object)abstractCellWidget);
            }
            abstractCellWidget.cleanUp(false);
            switch (abstractCellWidget.getCellType()) {
                case 1: {
                    if (!this.labelCellPool.contains(abstractCellWidget)) {
                        this.labelCellPool.add(abstractCellWidget);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: LabelCell content: %1 is already in factory", (Object)abstractCellWidget);
                    break;
                }
                case 2: {
                    if (!this.choiceLabelCellPool.contains(abstractCellWidget)) {
                        this.choiceLabelCellPool.add(abstractCellWidget);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: ChoiceLabelCell content: %1 is already in factory", (Object)abstractCellWidget);
                    break;
                }
                case 3: {
                    if (!this.imageCellPool.contains(abstractCellWidget)) {
                        this.imageCellPool.add(abstractCellWidget);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: ImageCell is already in factory: %1", (Object)abstractCellWidget);
                    break;
                }
                case 4: {
                    if (!this.choiceImageCellPool.contains(abstractCellWidget)) {
                        this.choiceImageCellPool.add(abstractCellWidget);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: ChoiceImageCell is already in factory: %1", (Object)abstractCellWidget);
                    break;
                }
                case 5: {
                    if (!this.checkBoxCellPool.contains(abstractCellWidget)) {
                        this.checkBoxCellPool.add(abstractCellWidget);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: CheckBoxCell is already in factory: %1", (Object)abstractCellWidget);
                    break;
                }
                case 6: {
                    if (!this.comboBoxCellPool.contains(abstractCellWidget)) {
                        this.comboBoxCellPool.add(abstractCellWidget);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: ComboBoxCell is already in factory: %1", (Object)abstractCellWidget);
                    break;
                }
                case 7: {
                    if (!this.rangeCellPool.contains(abstractCellWidget)) {
                        this.rangeCellPool.add(abstractCellWidget);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: RangeCell is already in factory: %1", (Object)abstractCellWidget);
                    break;
                }
                case 10: {
                    if (!this.imageLabelCellPool.contains(abstractCellWidget)) {
                        this.imageLabelCellPool.add(abstractCellWidget);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: ImageLabelCell is already in factory: %1", (Object)abstractCellWidget);
                    break;
                }
                case 8: {
                    if (!this.containerCellPool.contains(abstractCellWidget)) {
                        this.containerCellPool.add(abstractCellWidget);
                        break;
                    }
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: ContainerCell is already in factory: %1", (Object)abstractCellWidget);
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: unknown cell type: %1 ", (long)abstractCellWidget.getCellType());
                    break;
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractCellFactory#releaseCell: Trying to release a cellWidget which is null");
        }
    }

    public void resetFactory() {
        this.freeResources();
        this.initializeFactory();
    }

    protected void initializeFactory() {
        this.labelCellPool = new ArrayList(10);
        this.choiceLabelCellPool = new ArrayList(10);
        this.imageCellPool = new ArrayList(10);
        this.choiceImageCellPool = new ArrayList(10);
        this.checkBoxCellPool = new ArrayList(10);
        this.comboBoxCellPool = new ArrayList(10);
        this.rangeCellPool = new ArrayList(10);
        this.imageLabelCellPool = new ArrayList(10);
        this.containerCellPool = new ArrayList(15);
    }

    private void freeResources() {
        this.terminal.getHWGManager().makeContextCurrent();
        this.freeResourcesOfPool(this.labelCellPool);
        this.freeResourcesOfPool(this.choiceLabelCellPool);
        this.freeResourcesOfPool(this.imageCellPool);
        this.freeResourcesOfPool(this.choiceImageCellPool);
        this.freeResourcesOfPool(this.checkBoxCellPool);
        this.freeResourcesOfPool(this.comboBoxCellPool);
        this.freeResourcesOfPool(this.rangeCellPool);
        this.freeResourcesOfPool(this.imageLabelCellPool);
        this.freeResourcesOfPool(this.containerCellPool);
    }

    private void freeResourcesOfPool(ArrayList arrayList) {
        if (arrayList == null) {
            return;
        }
        Iterator iterator = arrayList.iterator();
        while (iterator.hasNext()) {
            ((AbstractCellWidget)iterator.next()).cleanUp(true);
        }
        arrayList.clear();
    }

    public void logStatistics() {
        System.out.println("AbstractCellFactory#logStatistics factory: " + this);
        System.out.println("AbstractCellFactory#logStatistics no of checkboxcells in pool: " + this.checkBoxCellPool.size());
        System.out.println("AbstractCellFactory#logStatistics no of choiceimagecells in pool: " + this.choiceImageCellPool.size());
        System.out.println("AbstractCellFactory#logStatistics no of choicelabelcells in pool: " + this.choiceLabelCellPool.size());
        System.out.println("AbstractCellFactory#logStatistics no of comboboxcells in pool: " + this.comboBoxCellPool.size());
        System.out.println("AbstractCellFactory#logStatistics no of containercells in pool: " + this.containerCellPool.size());
        System.out.println("AbstractCellFactory#logStatistics no of imagecells in pool: " + this.imageCellPool.size());
        System.out.println("AbstractCellFactory#logStatistics no of imagelabelcells in pool: " + this.imageLabelCellPool.size());
        System.out.println("AbstractCellFactory#logStatistics no of labelcells in pool: " + this.labelCellPool.size());
        System.out.println("AbstractCellFactory#logStatistics no of rangecells in pool: " + this.rangeCellPool.size());
        System.out.println("AbstractCellFactory#freeResources number of labelCells outside factory: " + (labelCellStatisticCounter - this.labelCellPool.size() - this.imageLabelCellPool.size() - this.choiceLabelCellPool.size()));
    }
}

