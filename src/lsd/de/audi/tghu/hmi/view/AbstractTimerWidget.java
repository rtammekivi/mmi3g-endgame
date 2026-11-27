/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.model.MetricsModel;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractMultilineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.ListLineDescription;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.Composite;
import java.util.Calendar;
import java.util.Date;
import java.util.GregorianCalendar;

public abstract class AbstractTimerWidget
extends AbstractMultilineWidget {
    private static final int MAX_DAYS_IN_FUTURE = 30;
    private static final int TIME_OFFSET = 10;
    private static final String PLUS_STRING = "+";
    private static final String MINUS_STRING = "-";
    protected LabelCellWidget dateCell = null;
    protected LabelCellWidget daysCell = null;
    protected LabelCellWidget weekdaysCell = null;
    protected LabelCellWidget hoursCell = null;
    protected LabelCellWidget minutesCell = null;
    protected LabelCellWidget monthsCell = null;
    protected LabelCellWidget separatorDayMonthCell = null;
    protected LabelCellWidget separatorMinHourCell = null;
    protected LabelCellWidget separatorMonthYearCell = null;
    private LabelCellWidget timeCell = null;
    private LabelCellWidget offsetCell = null;
    protected LabelCellWidget plusMinusCell = null;
    protected LabelCellWidget amPmCell = null;
    protected LabelCellWidget yearsCell = null;
    private static final String zeroString = "00";
    private static final String thirtyString = "30";
    private int amLabelId = -1;
    private int dateLabelId = -1;
    private int pmLabelId = -1;
    private int separatorTimeId = -1;
    private int separatorDateDayMonthId = -1;
    private int separatorDateMonthDayId = -1;
    private int timeLabelId = -1;
    private int offsetLabelId = -1;
    protected LabelCellWidget[] editableCells = null;
    private boolean isAM;
    private int days = -1;
    protected int editedTimerCell = -1;
    private int hours = -1;
    private int minutes = -1;
    private int months = -1;
    private int years = -1;
    private Calendar calendar = null;
    private static Calendar referenceCalendar = new GregorianCalendar();
    protected int timerType = -1;
    protected int timeFormat = -1;
    protected int dateFormat = -1;
    private static LineDescription lineDescDateDaysFirst;
    private static LineDescription lineDescOffset;
    private LineDescription lineDescTimeAMPM;
    private static LineDescription lineDescTime24H;

    public void setAmLabelId(int n) {
        this.amLabelId = n;
    }

    public void setCurrentLineDescription(int n, int n2) {
        this.lineDescriptionIndex[n] = n2;
        super.setCurrentLineDescription(n, n2);
    }

    public void setDateLabelId(int n) {
        this.dateLabelId = n;
    }

    public boolean isFocusable(int n) {
        return n == 0;
    }

    public void setHighlighted(int n) {
        if (this.isEnabled()) {
            boolean bl = n >= 0 && n <= this.currentRows;
            this.setHighlighted(bl);
            if (bl && this.editedTimerCell > -1) {
                return;
            }
            this.setAllCellsHighlighted(bl);
        }
    }

    private void setAllCellsHighlighted(boolean bl) {
        if (this.cellWidgetTable != null) {
            AbstractCellWidget abstractCellWidget;
            for (int i = 0; i < this.currentRows; ++i) {
                for (int j = 0; j < this.cellWidgetTable[i].length; ++j) {
                    abstractCellWidget = this.cellWidgetTable[i][j];
                    if (abstractCellWidget != null) {
                        abstractCellWidget.setHighlighted(bl);
                    }
                }
            }
            this.setVisibleRowsDirty(true);
        }
    }

    public void setEnabled(boolean bl) {
        super.setEnabled(bl);
        if (this.cellWidgetTable != null) {
            AbstractCellWidget abstractCellWidget;
            for (int i = 0; i < this.cellWidgetTable.length; ++i) {
                for (int j = 0; j < this.cellWidgetTable[i].length; ++j) {
                    abstractCellWidget = this.cellWidgetTable[i][j];
                    if (abstractCellWidget != null) {
                        abstractCellWidget.setEnabled(bl);
                    }
                }
            }
            this.setVisibleRowsDirty(true);
        }
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        this.setBounds(n, n2, n3, n4);
        this.lineOffset = n5;
        this.visibleRows = n6;
        this.pageLine = n7;
        if (n6 > 0) {
            this.setOnScreen(true);
            HWGManager hWGManager = this.terminal.getHWGManager();
            if (n6 == 2) {
                this.composites[0] = hWGManager.getMenuLine();
                this.composites[0].setPosition(0, n2 - hWGManager.getMenuClippingY());
                this.composites[0].setOpacity(this.opacity);
                this.composites[1] = hWGManager.getMenuLine();
                this.composites[1].setPosition(0, n2 + hWGManager.getLayout().getRowOverall() - hWGManager.getMenuClippingY());
                this.composites[1].setOpacity(this.opacity);
                for (int i = 0; i < n6; ++i) {
                    this.setCellsOnScreen(i, true);
                    this.setStandardComposite(i, this.composites, this.compositeDirty, i);
                }
            }
            if (n6 == 1) {
                if (this.currentRows == 2) {
                    if (n5 == 1) {
                        this.composites[1] = hWGManager.getMenuLine();
                        this.composites[1].setPosition(0, n2 - hWGManager.getMenuClippingY());
                        this.composites[1].setOpacity(this.opacity);
                        this.setCellsOnScreen(0, false);
                        this.setCellsOnScreen(1, true);
                        this.setStandardComposite(1, this.composites, this.compositeDirty, 1);
                    } else {
                        this.composites[0] = hWGManager.getMenuLine();
                        this.composites[0].setPosition(0, n2 - hWGManager.getMenuClippingY());
                        this.composites[0].setOpacity(this.opacity);
                        this.setCellsOnScreen(0, true);
                        this.setStandardComposite(0, this.composites, this.compositeDirty, 0);
                        this.setCellsOnScreen(1, false);
                    }
                } else {
                    this.composites[0] = hWGManager.getMenuLine();
                    this.composites[0].setPosition(0, n2 - hWGManager.getMenuClippingY());
                    this.composites[0].setOpacity(this.opacity);
                    this.setCellsOnScreen(0, true);
                    this.setStandardComposite(0, this.composites, this.compositeDirty, 0);
                }
            }
            this.setVisibleRowsDirty(true);
        } else {
            this.setOnScreen(false);
        }
    }

    public void setPmLabelId(int n) {
        this.pmLabelId = n;
    }

    public void setTimeSeparator(int n) {
        this.separatorTimeId = n;
    }

    public void setDateSeparatorDayMonth(int n) {
        this.separatorDateDayMonthId = n;
    }

    public void setDateSeparatorMonthDay(int n) {
        this.separatorDateMonthDayId = n;
    }

    public int getRowsToFocus() {
        return this.currentRows;
    }

    public int getSizeForTabulator(int n) {
        int n2 = 0;
        if (n == 3) {
            int n3 = 0;
            if (this.cellWidgetTable != null) {
                for (int i = 0; i < this.cellWidgetTable.length; ++i) {
                    n3 = 0;
                    for (int j = 1; j < this.cellWidgetTable[i].length; ++j) {
                        if (this.cellWidgetTable[i][j] != null) {
                            n3 += this.cellWidgetTable[i][j].getSize();
                        }
                    }
                    if (!(n3 <= n2)) {
                        n2 = n3;
                    }
                }
            }
        }
        return n2 + 2 * this.getDistanceToBorder();
    }

    public void setTimeLabelId(int n) {
        this.timeLabelId = n;
    }

    public void setTimerType(int n, int n2, int n3) {
        this.timerType = n;
        this.timeFormat = n2;
        this.dateFormat = n3;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.initialize(hMITerminalImpl, abstractScreenFactory, false);
    }

    protected void initialize(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initializeTypeAndFormat();
        this.initializeLineDescriptions();
        this.setLineDescriptions(this.lineDescriptions);
        this.initializeCells();
        this.setCurrentLineDescriptions();
        this.setMemberCells();
        this.defineEditMode();
        this.updateFromModel();
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
    }

    private void changeFormat() {
        this.releaseStaticComposites();
        int n = this.visibleRows;
        int n2 = this.lineOffset;
        this.disconnecting();
        this.visibleRows = n;
        this.lineOffset = n2;
        this.initialize(this.terminal, this.screenFactory, false);
        ((IMenuManager)((Object)this.parent)).visibilityChanged(this);
    }

    private void setCurrentLineDescriptions() {
        for (int i = 0; i < this.lineDescriptions.length; ++i) {
            this.lineDescriptionIndex[i] = i;
            super.setCurrentLineDescription(i, i);
        }
    }

    private void setMemberCells() {
        switch (this.timerType) {
            case 1: {
                this.editableCells = new LabelCellWidget[2];
                this.setMemberCellsTime();
                this.setEditableCellsTime();
                break;
            }
            case 0: {
                this.editableCells = new LabelCellWidget[3];
                this.setMemberCellsDate();
                this.setEditableCellsDate();
                break;
            }
            case 2: {
                this.editableCells = new LabelCellWidget[3];
                this.setMemberCellsTime();
                this.setEditableCellsTime();
                this.setMemberCellsDate();
                this.setEditableCellsDate();
                break;
            }
            case 3: {
                this.editableCells = new LabelCellWidget[2];
                this.setMemberCellsTime();
                this.setEditableCellsTime();
                break;
            }
            case 10: {
                this.editableCells = new LabelCellWidget[1];
                this.setMemberCellsOffset();
                this.setEditableCellsOffset();
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#setMemberCells unknown timerType: %1", (long)this.timerType);
            }
        }
    }

    protected void setMemberCellsTime() {
        if (this.timeFormat != 10 && this.timeFormat != 11) {
            AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#initializeLineDescriptions unknown timerType: %1", (long)this.timerType);
            return;
        }
        this.timeCell = (LabelCellWidget)this.cellWidgetTable[0][0];
        if (this.timeCell != null) {
            this.timeCell.setTextId(this.timeLabelId);
        }
        this.hoursCell = (LabelCellWidget)this.cellWidgetTable[0][1];
        this.separatorMinHourCell = (LabelCellWidget)this.cellWidgetTable[0][2];
        if (this.separatorMinHourCell != null) {
            this.separatorMinHourCell.setTextId(this.separatorTimeId);
        }
        this.minutesCell = (LabelCellWidget)this.cellWidgetTable[0][3];
        if (this.timeFormat == 11) {
            this.amPmCell = (LabelCellWidget)this.cellWidgetTable[0][4];
        }
    }

    protected void setMemberCellsOffset() {
        this.offsetCell = (LabelCellWidget)this.cellWidgetTable[0][0];
        if (this.offsetCell != null) {
            this.offsetCell.setTextId(this.offsetLabelId);
        }
        this.plusMinusCell = (LabelCellWidget)this.cellWidgetTable[0][1];
        this.hoursCell = (LabelCellWidget)this.cellWidgetTable[0][2];
        this.separatorMinHourCell = (LabelCellWidget)this.cellWidgetTable[0][3];
        if (this.separatorMinHourCell != null) {
            this.separatorMinHourCell.setTextId(this.separatorTimeId);
        }
        this.minutesCell = (LabelCellWidget)this.cellWidgetTable[0][4];
    }

    private void setEditableCellsTime() {
        this.editableCells[0] = this.hoursCell;
        this.editableCells[1] = this.minutesCell;
    }

    private void setEditableCellsOffset() {
        this.editableCells[0] = this.plusMinusCell;
    }

    private void setEditableCellsDate() {
        if (this.dateFormat == 20 || this.dateFormat == 22 || this.dateFormat == 21) {
            if (this.currentRows == 1) {
                this.editableCells[0] = this.daysCell;
                this.editableCells[1] = this.monthsCell;
                this.editableCells[2] = this.yearsCell;
            } else {
                this.editableCells[2] = this.daysCell;
            }
        } else if (this.currentRows == 1) {
            this.editableCells[0] = this.monthsCell;
            this.editableCells[1] = this.daysCell;
            this.editableCells[2] = this.yearsCell;
        } else {
            this.editableCells[2] = this.daysCell;
        }
    }

    protected abstract int getDistanceToBorder();

    protected void setMemberCellsDateDaysFirst() {
        int n = this.currentRows - 1;
        this.dateCell = (LabelCellWidget)this.cellWidgetTable[n][0];
        if (this.dateCell != null) {
            this.dateCell.setTextId(this.dateLabelId);
        }
        this.daysCell = (LabelCellWidget)this.cellWidgetTable[n][1];
        this.separatorDayMonthCell = (LabelCellWidget)this.cellWidgetTable[n][2];
        if (this.separatorDayMonthCell != null) {
            this.separatorDayMonthCell.setTextId(this.separatorDateDayMonthId);
        }
        this.monthsCell = (LabelCellWidget)this.cellWidgetTable[n][3];
        this.separatorMonthYearCell = (LabelCellWidget)this.cellWidgetTable[n][4];
        if (this.separatorMonthYearCell != null) {
            this.separatorMonthYearCell.setTextId(this.separatorDateDayMonthId);
        }
        this.yearsCell = (LabelCellWidget)this.cellWidgetTable[n][5];
    }

    protected void setMemberCellsDateMonthFirst() {
        int n = this.currentRows - 1;
        this.dateCell = (LabelCellWidget)this.cellWidgetTable[n][0];
        if (this.dateCell != null) {
            this.dateCell.setTextId(this.dateLabelId);
        }
        this.monthsCell = (LabelCellWidget)this.cellWidgetTable[n][1];
        this.separatorDayMonthCell = (LabelCellWidget)this.cellWidgetTable[n][2];
        if (this.separatorDayMonthCell != null) {
            this.separatorDayMonthCell.setTextId(this.separatorDateMonthDayId);
        }
        this.daysCell = (LabelCellWidget)this.cellWidgetTable[n][3];
        this.separatorMonthYearCell = (LabelCellWidget)this.cellWidgetTable[n][4];
        if (this.separatorMonthYearCell != null) {
            this.separatorMonthYearCell.setTextId(this.separatorDateMonthDayId);
        }
        this.yearsCell = (LabelCellWidget)this.cellWidgetTable[n][5];
    }

    private void setMemberCellsDate() {
        switch (this.dateFormat) {
            case 20: {
                this.setMemberCellsDateDaysFirst();
                break;
            }
            case 23: {
                this.setMemberCellsDateMonthFirst();
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#setMemberCellsDate unknown dateFormat: %1", (long)this.dateFormat);
            }
        }
    }

    private void initializeTypeAndFormat() {
        if (this.model == null) {
            this.setTestTypeAndFormat();
            return;
        }
        if (this.model.getModelType() == 5) {
            this.timerType = 10;
            this.currentRows = 1;
            this.maxRows = 1;
            this.composites = new Composite[1];
            this.compositeDirty = new boolean[1];
        } else {
            this.timerType = ((DateMetric)((MetricsModel)this.model).getMetric()).getType();
            if (this.timerType == 2) {
                this.currentRows = 2;
                this.maxRows = 2;
                this.composites = new Composite[2];
                this.compositeDirty = new boolean[2];
            } else {
                this.currentRows = 1;
                this.maxRows = 1;
                this.composites = new Composite[1];
                this.compositeDirty = new boolean[1];
            }
            this.timeFormat = ((DateMetric)((MetricsModel)this.model).getMetric()).getTimeFormat();
            this.dateFormat = ((DateMetric)((MetricsModel)this.model).getMetric()).getDateFormat();
        }
    }

    private void setTestTypeAndFormat() {
        if (this.timerType == -1) {
            this.timerType = 2;
            this.timeFormat = 11;
            this.dateFormat = 20;
        }
        if (this.timerType == 2) {
            this.currentRows = 2;
            this.maxRows = 2;
            this.composites = new Composite[2];
            this.compositeDirty = new boolean[2];
        } else {
            this.currentRows = 1;
            this.maxRows = 1;
            this.composites = new Composite[1];
            this.compositeDirty = new boolean[1];
        }
    }

    private Calendar getCalendar() {
        if (this.calendar == null) {
            this.calendar = Calendar.getInstance();
        }
        return this.calendar;
    }

    public void disconnecting() {
        super.disconnecting();
        this.visibleRows = 0;
        this.lineOffset = 0;
        this.editedTimerCell = -1;
        for (int i = 0; i < this.currentRows; ++i) {
            this.releaseCells(i);
        }
        this.editableCells = null;
        this.timeCell = null;
        this.minutesCell = null;
        this.hoursCell = null;
        this.amPmCell = null;
        this.dateCell = null;
        this.weekdaysCell = null;
        this.daysCell = null;
        this.monthsCell = null;
        this.yearsCell = null;
        this.offsetCell = null;
        this.plusMinusCell = null;
        this.separatorMinHourCell = null;
        this.separatorDayMonthCell = null;
        this.separatorMonthYearCell = null;
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        if (this.isEnabled()) {
            if (this.visibleRows != this.currentRows) {
                AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#keyPressed Timer must be layouted so that both lines are visible on one screen");
                return;
            }
            if (!keyEvent.isConsumed() && this.hasState(36)) {
                int n2 = keyEvent.getKeyCode();
                if (n2 == 17) {
                    keyEvent.consume();
                    this.processEnter();
                } else if (n2 == 15 && this.editedTimerCell >= 0) {
                    keyEvent.consume();
                    this.updateFromModel();
                    this.processReturn();
                }
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (!this.isEnabled()) {
            return;
        }
        if (!this.isValidCell()) {
            return;
        }
        wheelButtonEvent.consume();
        if (this.model == null) {
            return;
        }
        int n = wheelButtonEvent.getDirection();
        int n2 = wheelButtonEvent.getClickCount();
        if (n == 0) {
            this.updateTimer(n2);
        } else {
            this.updateTimer(-1 * n2);
        }
        if (this.composites.length == 1) {
            this.setRowDirty(0);
        } else if (this.editableCells[this.editedTimerCell] == this.hoursCell || this.editableCells[this.editedTimerCell] == this.minutesCell) {
            this.setRowDirty(0);
        } else {
            this.setRowDirty(1);
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 9 || modelUpdateEvent.getModelType() == 5) {
            switch (modelUpdateEvent.getUpdateType()) {
                case 1: {
                    if (!(this.editedTimerCell >= 0)) {
                        this.updateFromModel();
                    }
                    break;
                }
                case 13: {
                    this.changeFormat();
                    break;
                }
                case 2: {
                    this.defineEditMode();
                    if (!this.isEnabled()) {
                        this.updateFromModel();
                    }
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#processModelUpdateEvent unknown update type: %1", (long)modelUpdateEvent.getUpdateType());
                }
            }
        }
    }

    private void defineEditMode() {
        if (this.model != null) {
            if (this.model.getStatus() == 0) {
                this.setEnabled(false);
            } else {
                this.setEnabled(true);
            }
        } else {
            AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#defineEditMode no model present");
        }
    }

    protected void initializeCells() {
        if (this.cellWidgetTable == null || this.cellWidgetTable.length != this.maxRows || this.cellWidgetTable.length > 0 && this.cellWidgetTable[0].length != this.maxColumns) {
            this.cellWidgetTable = new AbstractCellWidget[this.maxRows][this.maxColumns];
            this.noOfCells = new int[this.maxRows];
            this.lineDescriptionIndex = new int[this.maxRows];
        }
    }

    private boolean isValidCell() {
        if (this.editedTimerCell < 0 || this.editedTimerCell >= this.editableCells.length) {
            return false;
        }
        return true;
    }

    private LineDescription buildLineDescriptionTime() {
        switch (this.timeFormat) {
            case 10: {
                return this.buildLineDescTime24H();
            }
            case 11: {
                return this.buildLineDescTimeAMPM();
            }
        }
        AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#buildLineDescriptionTime unknown timeFormat: %1", (long)this.timeFormat);
        return null;
    }

    private LineDescription buildLineDescriptionDate() {
        switch (this.dateFormat) {
            case 20: {
                return this.buildLineDescDateSimple();
            }
            case 23: {
                return this.buildLineDescDateSimple();
            }
        }
        AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#buildLineDescriptionDate unknown dateFormat: %1", (long)this.dateFormat);
        return null;
    }

    private void initializeLineDescriptions() {
        switch (this.timerType) {
            case 1: {
                this.lineDescriptions = new LineDescription[1];
                this.lineDescriptions[0] = this.buildLineDescriptionTime();
                break;
            }
            case 0: {
                this.lineDescriptions = new LineDescription[1];
                this.lineDescriptions[0] = this.buildLineDescriptionDate();
                break;
            }
            case 2: {
                this.lineDescriptions = new LineDescription[2];
                this.lineDescriptions[0] = this.buildLineDescriptionTime();
                this.lineDescriptions[1] = this.buildLineDescriptionDate();
                break;
            }
            case 3: {
                this.lineDescriptions = new LineDescription[1];
                this.lineDescriptions[0] = this.buildLineDescriptionTime();
                break;
            }
            case 10: {
                this.lineDescriptions = new LineDescription[1];
                this.lineDescriptions[0] = this.buildLineDescriptionOffset();
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#initializeLineDescriptions unknown timerType: %1", (long)this.timerType);
            }
        }
    }

    private LineDescription buildLineDescDateSimple() {
        if (lineDescDateDaysFirst == null) {
            lineDescDateDaysFirst = new ListLineDescription();
            AbstractTimerWidget.lineDescDateDaysFirst.evaluationDirection = 0;
            AbstractTimerWidget.lineDescDateDaysFirst.cellTypes = new int[]{1, 1, 1, 1, 1, 1};
            AbstractTimerWidget.lineDescDateDaysFirst.cellAttributes = new int[6][8];
            int[] nArray = AbstractTimerWidget.lineDescDateDaysFirst.cellAttributes[0];
            nArray[0] = -1;
            nArray[1] = 0;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = AbstractTimerWidget.lineDescDateDaysFirst.cellAttributes[1];
            nArray[0] = 3;
            nArray[1] = 3;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray[7] = 3;
            nArray = AbstractTimerWidget.lineDescDateDaysFirst.cellAttributes[2];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = AbstractTimerWidget.lineDescDateDaysFirst.cellAttributes[3];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = AbstractTimerWidget.lineDescDateDaysFirst.cellAttributes[4];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = AbstractTimerWidget.lineDescDateDaysFirst.cellAttributes[5];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            AbstractTimerWidget.lineDescDateDaysFirst.cellSpaces = new int[]{3, 0, 0, 0, 0};
        }
        return lineDescDateDaysFirst;
    }

    private LineDescription buildLineDescriptionOffset() {
        if (lineDescOffset == null) {
            lineDescOffset = new ListLineDescription();
            AbstractTimerWidget.lineDescOffset.evaluationDirection = 0;
            AbstractTimerWidget.lineDescOffset.cellTypes = new int[]{1, 1, 1, 1, 1};
            AbstractTimerWidget.lineDescOffset.cellAttributes = new int[5][8];
            int[] nArray = AbstractTimerWidget.lineDescOffset.cellAttributes[0];
            nArray[0] = -1;
            nArray[1] = 0;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = AbstractTimerWidget.lineDescOffset.cellAttributes[1];
            nArray[0] = 3;
            nArray[1] = 3;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray[7] = 3;
            nArray = AbstractTimerWidget.lineDescOffset.cellAttributes[2];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = AbstractTimerWidget.lineDescOffset.cellAttributes[3];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = AbstractTimerWidget.lineDescOffset.cellAttributes[4];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            AbstractTimerWidget.lineDescOffset.cellSpaces = new int[]{3, 0, 0, 0};
        }
        return lineDescOffset;
    }

    private LineDescription buildLineDescTimeAMPM() {
        if (this.lineDescTimeAMPM == null) {
            this.lineDescTimeAMPM = new ListLineDescription();
            this.lineDescTimeAMPM.evaluationDirection = 0;
            this.lineDescTimeAMPM.cellTypes = new int[]{1, 1, 1, 1, 1};
            this.lineDescTimeAMPM.cellAttributes = new int[5][8];
            int[] nArray = this.lineDescTimeAMPM.cellAttributes[0];
            nArray[0] = -1;
            nArray[1] = 0;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = this.lineDescTimeAMPM.cellAttributes[1];
            nArray[0] = 3;
            nArray[1] = 3;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray[7] = 3;
            nArray = this.lineDescTimeAMPM.cellAttributes[2];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = this.lineDescTimeAMPM.cellAttributes[3];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = this.lineDescTimeAMPM.cellAttributes[4];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            this.lineDescTimeAMPM.cellSpaces = new int[]{3, 0, 0, 3};
        }
        return this.lineDescTimeAMPM;
    }

    private LineDescription buildLineDescTime24H() {
        if (lineDescTime24H == null) {
            lineDescTime24H = new ListLineDescription();
            AbstractTimerWidget.lineDescTime24H.evaluationDirection = 0;
            AbstractTimerWidget.lineDescTime24H.cellTypes = new int[]{1, 1, 1, 1};
            AbstractTimerWidget.lineDescTime24H.cellAttributes = new int[4][8];
            int[] nArray = AbstractTimerWidget.lineDescTime24H.cellAttributes[0];
            nArray[0] = -1;
            nArray[1] = 0;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = AbstractTimerWidget.lineDescTime24H.cellAttributes[1];
            nArray[0] = 3;
            nArray[1] = 3;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray[7] = 3;
            nArray = AbstractTimerWidget.lineDescTime24H.cellAttributes[2];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            nArray = AbstractTimerWidget.lineDescTime24H.cellAttributes[3];
            nArray[0] = -1;
            nArray[1] = 1;
            nArray[2] = -1;
            nArray[3] = 1;
            nArray[4] = -1;
            nArray[5] = 1;
            nArray[6] = 0;
            AbstractTimerWidget.lineDescTime24H.cellSpaces = new int[]{3, 0, 0};
        }
        return lineDescTime24H;
    }

    private void processEnter() {
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#processEnter");
        if (this.isValidCell()) {
            AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#processEnter called on valid cell");
            this.switchToNextCell();
            if (!this.isValidCell()) {
                AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#processEnter editing finished");
                if (this.timerType == 2) {
                    if (this.isTimeInPast()) {
                        this.bringTimeToPresent();
                    }
                    if (this.timeExceedsLimit()) {
                        this.bringTimeToLimit();
                    }
                }
                this.updateModel();
                this.processReturn();
            } else {
                AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#processEnter switch to next editable cell");
                if (this.switchFromTimeToDate()) {
                    if (this.isTimeInPast()) {
                        this.bringTimeToPresent();
                    }
                    if (this.timeExceedsLimit()) {
                        this.bringTimeToLimit();
                    }
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#processEnter start editing");
            this.switchToNextCell();
        }
    }

    private void bringTimeToPresent() {
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#bringTimeToFuture before correction: %1", (Object)this.calendar.getTime());
        this.days = referenceCalendar.get(5);
        this.calendar.set(5, this.days);
        this.months = referenceCalendar.get(2);
        this.calendar.set(2, this.months);
        this.years = referenceCalendar.get(1);
        this.calendar.set(1, this.years);
        if (this.isTimeInPast()) {
            ++this.days;
            this.calendar.add(5, 1);
        }
        this.correctDateValues();
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#bringTimeToFuture time after correction: %1", (Object)this.calendar.getTime());
    }

    private void bringTimeToLimit() {
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#bringTimeToLimit before correction: %1", (Object)this.calendar.getTime());
        this.days = referenceCalendar.get(5);
        this.calendar.set(5, this.days);
        this.months = referenceCalendar.get(2);
        this.calendar.set(2, this.months);
        this.years = referenceCalendar.get(1);
        this.calendar.set(1, this.years);
        this.calendar.add(5, 30);
        if (this.timeExceedsLimit()) {
            this.calendar.add(5, -1);
        }
        this.correctDateValues();
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#bringTimeToLimit after correction: %1", (Object)this.calendar.getTime());
    }

    private boolean switchFromTimeToDate() {
        return this.editableCells[this.editedTimerCell] == this.daysCell && this.timerType == 2;
    }

    private void processReturn() {
        this.setAllCellsHighlighted(true);
        this.editedTimerCell = -1;
    }

    private void switchToNextCell() {
        if (this.editedTimerCell >= 0 && this.editedTimerCell < this.editableCells.length) {
            this.highlightCurrentlyEditedCells(false);
        } else {
            this.setAllCellsHighlighted(false);
            this.cellWidgetTable[0][0].setHighlighted(true);
        }
        ++this.editedTimerCell;
        if (this.editedTimerCell >= 0 && this.editedTimerCell < this.editableCells.length) {
            this.highlightCurrentlyEditedCells(true);
        } else {
            this.setAllCellsHighlighted(true);
        }
    }

    private boolean isTimeInPast() {
        referenceCalendar.setTime(((DateMetric)SysApp.getInstance().getClock().getMetric()).getDate());
        return this.calendar.before(referenceCalendar);
    }

    private boolean timeExceedsLimit() {
        referenceCalendar.setTime(((DateMetric)SysApp.getInstance().getClock().getMetric()).getDate());
        this.calendar.add(5, -30);
        boolean bl = this.calendar.after(referenceCalendar);
        this.calendar.add(5, 30);
        return bl;
    }

    private void highlightCurrentlyEditedCells(boolean bl) {
        if (this.timerType == 10) {
            this.plusMinusCell.setHighlighted(bl);
            this.hoursCell.setHighlighted(bl);
            this.separatorMinHourCell.setHighlighted(bl);
            this.minutesCell.setHighlighted(bl);
        } else {
            this.editableCells[this.editedTimerCell].setHighlighted(bl);
            if (this.timerType == 2 && this.editedTimerCell == 2) {
                this.separatorDayMonthCell.setHighlighted(bl);
                this.monthsCell.setHighlighted(bl);
                this.separatorMonthYearCell.setHighlighted(bl);
                this.yearsCell.setHighlighted(bl);
            }
        }
        if (this.composites.length == 1) {
            this.setRowDirty(0);
        } else if (this.editableCells[this.editedTimerCell] == this.hoursCell || this.editableCells[this.editedTimerCell] == this.minutesCell) {
            this.setRowDirty(0);
        } else {
            this.setRowDirty(1);
        }
    }

    private void updateDateFromModel() {
        String string = null;
        this.days = this.calendar.get(5);
        string = String.valueOf(this.buildCellText(this.days));
        if (string == null) {
            string = "";
        }
        this.daysCell.setText(string);
        this.months = this.calendar.get(2);
        string = String.valueOf(this.buildCellText(this.months + 1));
        if (string == null) {
            string = "";
        }
        this.monthsCell.setText(string);
        this.years = this.calendar.get(1);
        string = String.valueOf(this.buildCellText(this.years));
        if (string == null) {
            string = "";
        }
        this.yearsCell.setText(string);
        if (this.weekdaysCell != null) {
            AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#updateDateFromModel No support for weekdays yet");
        }
    }

    private void updateFromModel() {
        if (this.model == null) {
            return;
        }
        if (this.model.getModelType() == 5) {
            this.updateOffsetFromModel();
        } else {
            this.getModelTime();
            switch (this.timerType) {
                case 1: {
                    this.updateTimeFromModel();
                    break;
                }
                case 0: {
                    this.updateDateFromModel();
                    break;
                }
                case 2: {
                    this.updateTimeFromModel();
                    this.updateDateFromModel();
                    break;
                }
                case 3: {
                    this.updateTimeFromModel();
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#updateFromModel cannot handle undefined timertype: %1", (long)this.timerType);
                }
            }
        }
        this.setVisibleRowsDirty(true);
    }

    private void setVisibleRowsDirty(boolean bl) {
        if (this.isVisible() && this.composites != null && this.composites.length >= this.lineOffset + this.visibleRows && this.compositeDirty != null && this.compositeDirty.length >= this.lineOffset + this.visibleRows && this.visibleRows > 0 && this.currentRows > 0) {
            for (int i = this.lineOffset; i < this.lineOffset + this.visibleRows; ++i) {
                if (this.composites[i] != null) {
                    this.setRowDirty(i);
                }
            }
        }
    }

    private void getModelTime() {
        Date date = ((DateMetric)((MetricsModel)this.model).getMetric()).getDate();
        this.getCalendar().setTime(date);
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#getModelTime time in model: %1", (Object)date);
    }

    private void updateMinutes(int n) {
        this.minutes += n;
        this.minutes = this.minutes % 60;
        if (this.minutes < 0) {
            this.minutes = 60 + this.minutes;
        }
        this.calendar.set(12, this.minutes);
        this.minutesCell.setText(this.buildCellText(this.minutes));
    }

    private void updateHours(final int n) {
        this.calendar.roll(11, n);
        if (this.timeFormat == 10) {
            this.hours = this.calendar.get(11);
        }
        else {
            this.hours = this.calendar.get(10);
            this.isAM = (this.calendar.get(9) == 0);
            if (this.hours == 0) {
                this.hours = 12;
            }
            if (this.isAM) {
                this.amPmCell.setTextId(this.amLabelId);
            }
            else {
                this.amPmCell.setTextId(this.pmLabelId);
            }
        }
        this.hoursCell.setText(this.buildCellText(this.hours));
    }

    private void updateDays(int n) {
        this.days += n;
        this.calendar.add(5, n);
        if (this.timerType == 2) {
            if (this.isTimeInPast()) {
                this.bringTimeToPresent();
            }
            if (this.timeExceedsLimit()) {
                this.bringTimeToLimit();
            }
        }
        if (this.calendar.get(1) > 2099) {
            this.calendar.set(5, 31);
            this.calendar.set(2, 11);
        }
        this.correctDateValues();
    }

    private void updateMonths(int n) {
        this.months += n;
        this.calendar.add(2, n);
        if (this.calendar.get(1) > 2099) {
            this.calendar.set(2, 11);
        }
        this.correctDateValues();
    }

    private void updateYears(int n) {
        this.years += n;
        this.calendar.add(1, n);
        this.correctDateValues();
    }

    private void updateModel() {
        if (this.model == null) {
            return;
        }
        if (this.timerType == 10) {
            this.updateRangeModel();
        } else {
            if (!(this.timerType != 0 && this.timerType != 2 || this.checkDate())) {
                AbstractWidget.logChannel.log(10000, "AbstractTimerWidget#updateModel User entered not valid date");
                this.updateFromModel();
                return;
            }
            this.updateMetricModel();
        }
    }

    private void updateMetricModel() {
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#updateModel new time: %1", (Object)this.calendar.getTime());
        ((DateMetric)((MetricsModel)this.model).getMetric()).setDate(this.calendar.getTime());
        ((MetricsModel)this.model).metricsUpdated();
    }

    private void updateRangeModel() {
        ((RangeModel)this.model).setValue(this.minutes);
    }

    private boolean checkDate() {
        return this.days == this.calendar.get(5);
    }

    private String buildCellText(int n) {
        if (n < 10) {
            StringBuffer stringBuffer = new StringBuffer("0");
            stringBuffer.append(n);
            return stringBuffer.toString();
        }
        return String.valueOf(n);
    }

    private void updateOffsetFromModel() {
        this.minutes = ((RangeModel)this.model).getValue();
        this.fillOffsetCells();
    }

    private void fillOffsetCells() {
        if (this.minutes < 0) {
            this.plusMinusCell.setText(MINUS_STRING);
        } else {
            this.plusMinusCell.setText(PLUS_STRING);
        }
        this.hoursCell.setText(this.buildHoursOffsetText());
        this.minutesCell.setText(this.buildMinutesOffsetText());
    }

    private String buildMinutesOffsetText() {
        boolean bl;
        bl = this.minutes % 60 != 0;
        if (bl) {
            return thirtyString;
        }
        return zeroString;
    }

    private String buildHoursOffsetText() {
        return this.buildCellText(Math.abs(this.minutes / 60));
    }

    private void updateTimeFromModel() {
        this.minutes = this.calendar.get(12);
        if (this.timeFormat == 10) {
            this.hours = this.calendar.get(11);
        } else {
            this.hours = this.calendar.get(10);
            if (this.hours == 0) {
                this.hours = 12;
            }
            int n = -1;
            if (this.calendar.get(9) == 0) {
                this.isAM = true;
                n = this.amLabelId;
            } else {
                this.isAM = false;
                n = this.pmLabelId;
            }
            this.amPmCell.setTextId(n);
        }
        String string = String.valueOf(this.buildCellText(this.hours));
        if (string == null) {
            string = "";
        }
        this.hoursCell.setText(string);
        string = String.valueOf(this.buildCellText(this.minutes));
        if (string == null) {
            string = "";
        }
        this.minutesCell.setText(string);
    }

    private void updateTimer(int n) {
        if (this.timerType == 10) {
            this.updateOffset(n);
        } else {
            LabelCellWidget labelCellWidget = this.editableCells[this.editedTimerCell];
            if (labelCellWidget == this.hoursCell) {
                this.updateHours(n);
            } else if (labelCellWidget == this.minutesCell) {
                this.updateMinutes(n);
            } else if (labelCellWidget == this.daysCell) {
                this.updateDays(n);
            } else if (labelCellWidget == this.monthsCell) {
                this.updateMonths(n);
            } else {
                this.updateYears(n);
            }
        }
    }

    private void updateOffset(int n) {
        this.minutes += n * 30;
        if (this.minutes < -720 || this.minutes > 720) {
            this.minutes = this.minutes % 720;
            if (this.minutes < 0) {
                this.minutes = 750 + this.minutes;
            } else {
                this.minutes = -750 + this.minutes;
            }
        }
        this.fillOffsetCells();
    }

    private void correctDateValues() {
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#correctDateValue time before correction: %1", (Object)this.calendar.getTime());
        if (this.calendar.get(1) < 2000) {
            this.calendar.set(1, 2000);
        } else if (this.calendar.get(1) > 2037) {
            this.calendar.set(1, 2037);
        }
        this.days = this.calendar.get(5);
        this.daysCell.setText(this.buildCellText(this.days));
        this.months = this.calendar.get(2);
        this.monthsCell.setText(this.buildCellText(this.months + 1));
        this.years = this.calendar.get(1);
        this.yearsCell.setText(this.buildCellText(this.years));
        if (this.timerType == 0) {
            this.setRowDirty(0);
        } else {
            this.setRowDirty(1);
        }
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#correctDateValue time after correction: %1", (Object)this.calendar.getTime());
    }

    public void setOffsetLabelId(int n) {
        this.offsetLabelId = n;
    }

    public void comboBoxOpened(boolean bl) {
        super.comboBoxOpened(bl);
        AbstractCellWidget abstractCellWidget = null;
        for (int i = 0; i < this.currentRows; ++i) {
            for (int j = 1; j < this.cellWidgetTable[i].length; ++j) {
                abstractCellWidget = this.cellWidgetTable[i][j];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setVisible(!bl);
                }
            }
        }
        this.setVisibleRowsDirty(true);
    }

    public void preparePageFlipAnimation(int n) {
        System.out.println("Timer#preparePageflipanimation lineOffset = " + this.lineOffset + " visibleRows = " + n + " this: " + this);
        AbstractWidget.logChannel.log(1000000, "AbstractTimerWidget#preparePageFlipAnimation nothing to do with hwg-library");
    }

    public int renderNextLine(int n, int n2, int n3, int n4) {
        this.width = n3;
        this.height = n4;
        return this.renderLine(n, n2);
    }

    public int renderPreviousLine(int n, int n2, int n3, int n4, int n5) {
        this.width = n3;
        this.height = n4;
        return this.renderLine(n, n2 - n5);
    }

    private int renderLine(int n, int n2) {
        if (this.composites == null || this.compositeDirty == null) {
            AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#renderLine composites = %1 compositeDirty = %2", (Object)this.composites, (Object)this.compositeDirty);
            return 0;
        }
        if (n < this.currentRows) {
            if (this.composites.length >= n) {
                this.composites[n] = this.terminal.getHWGManager().getMenuLine();
                this.composites[n].setPosition(0, n2);
                this.composites[n].setOpacity(this.opacity);
                this.setOnScreen(true);
                AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[n];
                AbstractCellWidget abstractCellWidget;
                for (int i = 0; i < this.noOfCells[n]; ++i) {
                    abstractCellWidget = abstractCellWidgetArray[i];
                    abstractCellWidget.setOnScreen(true);
                    abstractCellWidget.setStandardComposite(this.composites, this.compositeDirty, n);
                }
                this.setRowDirty(n);
                return 1;
            }
            AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#renderLine lineNumber = %1 composites.length = %2", (long)n, (long)this.composites.length);
            return 0;
        }
        AbstractWidget.logChannel.log(10000000, "AbstractTimerWidget#renderLine lineNumber >= currentRows");
        return 0;
    }

    public void pageFlipStopped() {
        AbstractWidget.logChannel.log(1000000, "AbstractTimerWidget#pageFlipStopped nothing has to be done here");
    }

    public boolean isHighlighted(int n) {
        return this.isHighlighted();
    }

    protected void evaluateRow(RedrawContext redrawContext, int n, int n2) {
        LineEngine lineEngine = LineEngine.getInstance();
        AbstractCellWidget[] abstractCellWidgetArray;
        AbstractCellWidget abstractCellWidget;
        LineDescription lineDescription = this.lineDescriptions[this.lineDescriptionIndex[n]];
        abstractCellWidgetArray = this.cellWidgetTable[n];
        lineEngine.initializeEngine(lineDescription, abstractCellWidgetArray, this.noOfCells[n], this.width);
        if (lineDescription != null && this.noOfCells[n] > 0) {
            lineEngine.evaluatePositions();
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                abstractCellWidget = abstractCellWidgetArray[i];
                if (abstractCellWidget != null) {
                    if (i > 0) {
                        abstractCellWidget.setLeftPosition(abstractCellWidget.getLeftPosition() + this.getDistanceToBorder());
                        abstractCellWidget.setRightPosition(abstractCellWidget.getRightPosition() + this.getDistanceToBorder());
                    }
                    abstractCellWidget.setBounds(abstractCellWidget.getLeftPosition(), 0, abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1, n2);
                }
            }
        }
    }
}

