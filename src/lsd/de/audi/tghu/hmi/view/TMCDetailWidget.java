/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.IconCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.ChoiceImageCellWidget;
import de.audi.tghu.hmi.view.ContainerCellWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.ImageLabelCellWidget;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.MenuItem;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Composite;
import java.util.ArrayList;

public class TMCDetailWidget
extends AbstractWidget
implements MenuItem {
    public static final int POSITION_ROAD_ICON_ID = 0;
    public static final int POSITION_DIRECTION_OF_ROAD_1 = 1;
    public static final int POSITION_ARROW_ICON = 2;
    public static final int POSITION_DIRECTION_OF_ROAD_2 = 3;
    public static final int POSITION_START_LOCATION = 4;
    public static final int POSITION_END_LOCATION = 5;
    public static final int POSITION_DISTANCE = 16;
    public static final int POSITION_DELAY = 17;
    public static final int POSITION_SPEED = 18;
    public static final int POSITION_DURATION = 19;
    public static final int NO_OF_LIST_CELLS = 20;
    private static final int INDEX_TEXT_BETWEEN = 0;
    private static final int INDEX_TEXT_AND = 1;
    private static final int INDEX_TEXT_DISTANCE = 2;
    private static final int INDEX_TEXT_DELAY = 3;
    private static final int INDEX_TEXT_AVERAGE_SPEED = 4;
    private static final int INDEX_TEXT_DURATION = 5;
    public static final int MAX_FILL_TEXTS = 6;
    private ListCell[] modelCells = null;
    private int lineOffset = -1;
    private int visibleRows = -1;
    private int visibleRowsPerPage;
    private int[] textIDs;
    protected int widgetID = -1;
    private boolean updateWhilePageFlip = false;

    public TMCDetailWidget() {
        this.role |= 0x21;
    }

    public boolean isFocusable(int n) {
        return false;
    }

    public void setHighlighted(int n) {
    }

    public boolean isHighlighted(int n) {
        return false;
    }

    public int getMaxNumberOfRows() {
        if (this.children != null) {
            return this.children.size();
        }
        return 0;
    }

    public int getNumberOfRows() {
        if (this.children != null) {
            return this.children.size();
        }
        return 0;
    }

    public int getRowsToFocus() {
        return this.getNumberOfRows();
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        if (n6 > 0) {
            this.setInvalid(true);
            this.setBounds(n, n2, n3, n4);
            this.setOnScreen(true);
            this.lineOffset = n5;
            this.visibleRows = n6;
            this.manageVisibilityOfCells();
        } else {
            this.setOnScreen(false);
        }
    }

    private void manageVisibilityOfCells() {
        final int rowOverall = super.terminal.getLayout().getRowOverall();
        int size = super.children.size();
        AbstractCellWidget abstractCellWidget;
        for (int i = 0; i < size; ++i) {
            abstractCellWidget = (AbstractCellWidget)super.children.get(i);
            if (i < this.lineOffset || i >= this.lineOffset + this.visibleRows) {
                abstractCellWidget.setOnScreen(false);
                abstractCellWidget.setInvalid(false);
                abstractCellWidget.setStandardComposite(null, null, -1);
            }
            else {
                abstractCellWidget.setOnScreen(true);
                abstractCellWidget.setInvalid(true);
                super.composites[i] = super.terminal.getHWGManager().getMenuLine();
                super.compositeDirty[i] = true;
                super.composites[i].setOpacity(super.opacity);
                super.composites[i].setPosition(0, (i - this.lineOffset) * rowOverall);
                abstractCellWidget.setStandardComposite(super.composites, super.compositeDirty, i);
            }
        }
    }

    public int getSelected() {
        return -1;
    }

    public int getSizeForTabulator(int n) {
        return 0;
    }

    public void setVisibleRowsPerPage(int n) {
        this.visibleRowsPerPage = n;
    }

    public void comboBoxOpened(boolean bl) {
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.modelCells = new ListCell[20];
        if (this.parent != null && this.parent.role == 2) {
            this.width = ((IMenuManager)((Object)this.parent)).getPaintAreaWidth();
        } else {
            this.width = 0;
        }
        if (((ListModelGUI)((Object)this.model)).getRow(0, this.modelCells)) {
            this.readModelData(bl);
        } else {
            AbstractWidget.logChannel.log(10000, "TMCDetailWidget#connected cannot read line number 0");
        }
        this.initializeComposites();
    }

    private void initializeComposites() {
        if (this.children != null) {
            int n = this.children.size();
            this.composites = new Composite[n];
            this.compositeDirty = new boolean[n];
        } else {
            this.composites = new Composite[this.visibleRowsPerPage];
            this.compositeDirty = new boolean[this.visibleRowsPerPage];
            AbstractWidget.logChannel.log(10000, "TMCDetailWidget#connected no children configured");
        }
    }

    public void disconnecting() {
        super.disconnecting();
        this.modelCells = null;
        this.releaseCells();
    }

    private void releaseCells() {
        if (this.children != null) {
            int n = this.children.size();
            AbstractCellWidget abstractCellWidget;
            AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
            for (int i = 0; i < n; ++i) {
                abstractCellWidget = (AbstractCellWidget)this.children.get(i);
                if (abstractCellWidget != null) {
                    abstractCellWidget.setStandardComposite(null, null, -1);
                    abstractCellFactory.releaseCell(abstractCellWidget);
                }
            }
            this.children = null;
        }
    }

    public void keyLongPressed(int n) {
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
    }

    public void notifyFocusedPosition(int n) {
    }

    public void pageFlipStopped() {
        if (this.updateWhilePageFlip) {
            this.refreshView();
        }
        this.updateWhilePageFlip = false;
    }

    public void preparePageFlipAnimation(int n) {
    }

    public int releaseNextLine(int n) {
        ContainerCellWidget containerCellWidget;
        if (this.children != null && this.lineOffset + this.visibleRows <= this.children.size() && (containerCellWidget = (ContainerCellWidget)this.children.get(this.lineOffset + this.visibleRows - 1)) != null) {
            containerCellWidget.setStandardComposite(null, null, -1);
            containerCellWidget.setOnScreen(false);
        }
        if (this.composites[this.lineOffset + this.visibleRows - 1] != null) {
            this.terminal.getHWGManager().releaseMenuLine(this.composites[this.lineOffset + this.visibleRows - 1]);
            this.composites[this.lineOffset + this.visibleRows - 1] = null;
            --this.visibleRows;
            return 1;
        }
        return 0;
    }

    public int releasePreviousLine(int n) {
        ContainerCellWidget containerCellWidget;
        if (this.children != null && this.lineOffset < this.children.size() && this.lineOffset >= 0 && (containerCellWidget = (ContainerCellWidget)this.children.get(this.lineOffset)) != null) {
            containerCellWidget.setStandardComposite(null, null, -1);
            containerCellWidget.setOnScreen(false);
        }
        if (this.lineOffset >= 0 && this.lineOffset < this.composites.length && this.composites[this.lineOffset] != null) {
            this.terminal.getHWGManager().releaseMenuLine(this.composites[this.lineOffset]);
            this.composites[this.lineOffset] = null;
            ++this.lineOffset;
            --this.visibleRows;
            return 1;
        }
        return 0;
    }

    public void releaseStaticComposites() {
        if (this.composites != null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            for (int i = 0; i < this.composites.length; ++i) {
                if (this.composites[i] != null) {
                    this.composites[i].clearDrawables();
                    hWGManager.releaseMenuLine(this.composites[i]);
                    this.composites[i] = null;
                    this.compositeDirty[i] = false;
                }
            }
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.composites != null && this.compositeDirty != null) {
            for (int i = 0; i < this.composites.length; ++i) {
                if (!(!this.compositeDirty[i] || this.composites[i] == null)) {
                    this.composites[i].clearDrawables();
                }
            }
        }
    }

    public int renderNextLine(int n, int n2, int n3, int n4) {
        if (this.children != null && this.lineOffset + this.visibleRows < this.children.size()) {
            this.setRowVisible(this.lineOffset + this.visibleRows, n2);
        }
        if (this.lineOffset + this.visibleRows < this.composites.length && this.composites[this.lineOffset + this.visibleRows] != null) {
            ++this.visibleRows;
            return 1;
        }
        return 0;
    }

    private void setRowVisible(int n, int n2) {
        ContainerCellWidget containerCellWidget = (ContainerCellWidget)this.children.get(n);
        if (containerCellWidget != null) {
            this.composites[n] = this.terminal.getHWGManager().getMenuLine();
            if (this.composites[n] != null) {
                this.composites[n].setPosition(0, n2);
                this.composites[n].setOpacity(this.opacity);
                containerCellWidget.setStandardComposite(this.composites, this.compositeDirty, n);
                containerCellWidget.setOnScreen(true);
                containerCellWidget.setInvalid(true);
                this.setCompositeDirty(n);
                this.setOnScreen(true);
            }
        }
    }

    public int renderPreviousLine(int n, int n2, int n3, int n4, int n5) {
        if (this.children != null && this.lineOffset <= this.children.size() && this.lineOffset > 0) {
            this.setRowVisible(this.lineOffset - 1, n2 - n5);
        }
        if (this.lineOffset > 0 && this.composites[this.lineOffset - 1] != null) {
            ++this.visibleRows;
            --this.lineOffset;
            return 1;
        }
        return 0;
    }

    protected void afterPaint(final RedrawContext redrawContext) {
        if (super.children != null) {
            for (int size = super.children.size(), i = 0; i < size; ++i) {
                ((AbstractWidget)super.children.get(i)).setInvalid(false);
            }
        }
        super.afterPaint(redrawContext);
    }

    private void addChoiceImageCell(ContainerCellWidget containerCellWidget, int n, int n2, int n3) {
        AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
        ChoiceImageCellWidget choiceImageCellWidget = abstractCellFactory.getChoiceImageCell();
        choiceImageCellWidget.setBitmaps(this.bitmapIndices);
        choiceImageCellWidget.setRange(n, n2);
        choiceImageCellWidget.setValue(n3 << 2);
        choiceImageCellWidget.setWidthBehaviour(true);
        choiceImageCellWidget.setAlignment(1, 0, 0, 0);
        choiceImageCellWidget.terminal = this.terminal;
        containerCellWidget.add(choiceImageCellWidget);
    }

    private void addImageLabelCell(ContainerCellWidget containerCellWidget, IconCell iconCell) {
        AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
        ImageLabelCellWidget imageLabelCellWidget = abstractCellFactory.getImageLabelCell();
        imageLabelCellWidget.terminal = this.terminal;
        imageLabelCellWidget.setAlignment(1, 0, 0, 0);
        imageLabelCellWidget.initializeFromIconCell(iconCell);
        containerCellWidget.add(imageLabelCellWidget);
    }

    private void addLabelCell(ContainerCellWidget containerCellWidget, String string) {
        LabelCellWidget labelCellWidget = this.terminal.getCellFactory().getLabelCell();
        labelCellWidget.setText(string);
        labelCellWidget.terminal = this.terminal;
        containerCellWidget.add(labelCellWidget);
    }

    private AbstractCellWidget[] breakTextCell(AbstractCellWidget abstractCellWidget, int n) {
        ArrayList arrayList = new ArrayList();
        LabelCellWidget labelCellWidget = null;
        String string = ((LabelCellWidget)abstractCellWidget).getLabelText();
        String[] stringArray = this.terminal.getStringUtility().wrapText(string, this.getFont(0), n, this.width);
        if (stringArray != null && stringArray[0] != null) {
            ((LabelCellWidget)abstractCellWidget).setText(stringArray[0]);
            arrayList.add(0, abstractCellWidget);
            AbstractCellFactory abstractCellFactory = this.terminal.getCellFactory();
            for (int i = 1; i < stringArray.length; ++i) {
                labelCellWidget = abstractCellFactory.getLabelCell();
                labelCellWidget.terminal = this.terminal;
                labelCellWidget.setText(stringArray[i]);
                arrayList.add(i, labelCellWidget);
            }
        }
        return (AbstractCellWidget[])(Object)arrayList.toArray(new AbstractCellWidget[arrayList.size()]);
    }

    private void doLineBreak(ContainerCellWidget containerCellWidget, boolean bl) {
        ArrayList arrayList = containerCellWidget.removeNotFittingCells();
        if (arrayList != null && arrayList.get(0) != null) {
            if (((AbstractCellWidget)arrayList.get(0)).getCellType() == 1) {
                this.doLineBreakOnText(containerCellWidget, bl, arrayList);
            } else {
                this.doLineBreakOnImage(bl, arrayList);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "TMCDetailWidget#doLineBreak line doesn't have to be broken");
        }
    }

    private void doLineBreakOnImage(boolean bl, ArrayList arrayList) {
        ContainerCellWidget containerCellWidget = this.insertNextLine(bl);
        if (((AbstractCellWidget)arrayList.get(0)).getContentWidth() > this.width) {
            AbstractWidget.logChannel.log(10000, "TMCDetailWidget#doLineBreakOnImage Cell is to wide for row");
            containerCellWidget.add((AbstractCellWidget)arrayList.remove(0));
            if (arrayList.size() > 0) {
                containerCellWidget = this.insertNextLine(bl);
                this.fillLine(bl, arrayList, containerCellWidget);
            }
        } else {
            this.fillLine(bl, arrayList, containerCellWidget);
        }
    }

    private void doLineBreakOnText(ContainerCellWidget containerCellWidget, boolean bl, ArrayList arrayList) {
        ContainerCellWidget containerCellWidget2 = null;
        int n = containerCellWidget.getSizeForNextCell();
        AbstractCellWidget[] abstractCellWidgetArray = null;
        abstractCellWidgetArray = this.breakTextCell((AbstractCellWidget)arrayList.remove(0), n);
        if (abstractCellWidgetArray != null && abstractCellWidgetArray[0] != null) {
            containerCellWidget.add(abstractCellWidgetArray[0]);
            for (int i = 1; i < abstractCellWidgetArray.length; ++i) {
                containerCellWidget2 = this.insertNextLine(bl);
                containerCellWidget2.add(abstractCellWidgetArray[i]);
            }
            if (containerCellWidget2 != null && arrayList.size() > 0) {
                this.fillLine(bl, arrayList, containerCellWidget2);
            }
        }
    }

    private void fillLine(boolean bl, ArrayList arrayList, ContainerCellWidget containerCellWidget) {
        int n = arrayList.size();
        for (int i = 0; i < n; ++i) {
            containerCellWidget.add((AbstractCellWidget)arrayList.get(i));
        }
        if (!containerCellWidget.areAllCellsFittingIn()) {
            this.doLineBreak(containerCellWidget, bl);
        }
    }

    private ContainerCellWidget insertNextLine(boolean bl) {
        ContainerCellWidget containerCellWidget = this.terminal.getCellFactory().getContainerCell();
        containerCellWidget.setBounds(0, 0, this.width, this.terminal.getLayout().getRowHeight());
        containerCellWidget.setCellSpacing(8);
        containerCellWidget.setAlignment(1, 0, 0, 0);
        this.add(containerCellWidget);
        containerCellWidget.connected(this.terminal, this.screenFactory, bl);
        return containerCellWidget;
    }

    private void readDataDelay(boolean bl) {
        String string = ((TextListCell)this.modelCells[17]).getText();
        if (!string.equals("")) {
            ContainerCellWidget containerCellWidget = this.insertNextLine(bl);
            this.addLabelCell(containerCellWidget, this.screenFactory.getText(this.textIDs[3]));
            this.addLabelCell(containerCellWidget, string);
            if (!containerCellWidget.areAllCellsFittingIn()) {
                this.doLineBreak(containerCellWidget, bl);
            }
        }
    }

    private void readDataDistance(boolean bl) {
        String string = ((TextListCell)this.modelCells[16]).getText();
        if (!string.equals("")) {
            ContainerCellWidget containerCellWidget = this.insertNextLine(bl);
            this.addLabelCell(containerCellWidget, this.screenFactory.getText(this.textIDs[2]));
            this.addLabelCell(containerCellWidget, string);
            if (!containerCellWidget.areAllCellsFittingIn()) {
                this.doLineBreak(containerCellWidget, bl);
            }
        }
    }

    private void readDataDuration(boolean bl) {
        String string = ((TextListCell)this.modelCells[19]).getText();
        if (!string.equals("")) {
            ContainerCellWidget containerCellWidget = this.insertNextLine(bl);
            this.addLabelCell(containerCellWidget, this.screenFactory.getText(this.textIDs[5]));
            this.addLabelCell(containerCellWidget, string);
            if (!containerCellWidget.areAllCellsFittingIn()) {
                this.doLineBreak(containerCellWidget, bl);
            }
        }
    }

    private void readDataEvent(boolean bl) {
        IconCell iconCell = null;
        iconCell = (IconCell)this.modelCells[6];
        String string = ((TextListCell)this.modelCells[7]).getText();
        ContainerCellWidget containerCellWidget;
        int n = 0;
        while (iconCell != null || !string.equals("")) {
            containerCellWidget = this.insertNextLine(bl);
            if (iconCell != null) {
                this.addImageLabelCell(containerCellWidget, iconCell);
            }
            if (!string.equals("")) {
                this.addLabelCell(containerCellWidget, string);
            }
            if (!containerCellWidget.areAllCellsFittingIn()) {
                this.doLineBreak(containerCellWidget, bl);
            }
            if (++n > 4) break;
            iconCell = (IconCell)this.modelCells[5 + 2 * n + 1];
            string = ((TextListCell)this.modelCells[5 + 2 * n + 2]).getText();
        }
    }

    private void readDataLocationDetail(boolean bl) {
        String string = ((TextListCell)this.modelCells[4]).getText();
        String string2 = ((TextListCell)this.modelCells[5]).getText();
        boolean bl3 = string != null && !string.equals("") && string2 != null && !string2.equals("");
        boolean bl2;
        bl2 = string != null && !string.equals("") || string2 != null && !string2.equals("");
        if (bl2) {
            ContainerCellWidget containerCellWidget = this.insertNextLine(bl);
            if (bl3) {
                this.addLabelCell(containerCellWidget, this.screenFactory.getText(this.textIDs[0]));
            }
            if (string != null && !string.equals("")) {
                this.addLabelCell(containerCellWidget, string);
            }
            if (bl3) {
                this.addLabelCell(containerCellWidget, this.screenFactory.getText(this.textIDs[1]));
            }
            if (string2 != null && !string2.equals("")) {
                this.addLabelCell(containerCellWidget, string2);
            }
            if (!containerCellWidget.areAllCellsFittingIn()) {
                this.doLineBreak(containerCellWidget, bl);
            }
        }
    }

    private void readDataLocationGeneral(final boolean b) {
        final ContainerCellWidget insertNextLine = this.insertNextLine(b);
        final IconCell iconCell = (IconCell)this.modelCells[0];
        if (iconCell != null) {
            this.addImageLabelCell(insertNextLine, iconCell);
        }
        final String text = ((TextListCell)this.modelCells[1]).getText();
        if (text != null) {
            this.addLabelCell(insertNextLine, text);
        }
        final int value = ((IntegerListCell)this.modelCells[2]).getValue();
        if (value > -1) {
            this.addChoiceImageCell(insertNextLine, 0, 8, value);
        }
        final String text2 = ((TextListCell)this.modelCells[3]).getText();
        if (text2 != null) {
            this.addLabelCell(insertNextLine, text2);
        }
        if (!insertNextLine.areAllCellsFittingIn()) {
            this.doLineBreak(insertNextLine, b);
        }
    }

    private void readDataSpeed(boolean bl) {
        String string = ((TextListCell)this.modelCells[18]).getText();
        if (!string.equals("")) {
            ContainerCellWidget containerCellWidget = this.insertNextLine(bl);
            this.addLabelCell(containerCellWidget, this.screenFactory.getText(this.textIDs[4]));
            this.addLabelCell(containerCellWidget, string);
            if (!containerCellWidget.areAllCellsFittingIn()) {
                this.doLineBreak(containerCellWidget, bl);
            }
        }
    }

    private void readModelData(boolean bl) {
        this.readDataLocationGeneral(bl);
        this.readDataLocationDetail(bl);
        this.readDataEvent(bl);
        this.readDataDistance(bl);
        this.readDataDelay(bl);
        this.readDataSpeed(bl);
        this.readDataDuration(bl);
    }

    public boolean supportsToolTip() {
        return false;
    }

    public void showToolTip(int n, int n2, boolean bl) {
        AbstractWidget.logChannel.log(10000000, "TMCDetailWidget#showToolTip method must be overwritten to show tooltip");
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (this.terminal.getAnimationController().isAnimationRunning(0)) {
            this.updateWhilePageFlip = true;
        } else if (modelUpdateEvent.getModelType() == 4) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: 
                case 6: 
                case 7: 
                case 8: 
                case 9: 
                case 10: 
                case 14: {
                    this.refreshView();
                    break;
                }
                case 2: 
                case 3: {
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "TMCDetailWidget#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    private void refreshView() {
        this.releaseStaticComposites();
        this.disconnecting();
        this.connected(this.terminal, this.screenFactory, true);
        ((IMenuManager)((Object)this.parent)).sizeChanged(this, true, 0);
    }

    public void setTextIDs(int[] nArray) {
        this.textIDs = nArray;
    }

    public void setWidgetID(int n) {
        this.widgetID = n;
    }

    public int getWidgetID() {
        return this.widgetID;
    }

    public void setSDSMode(boolean bl) {
    }

    public boolean isEnumerable(int n) {
        return false;
    }
}

