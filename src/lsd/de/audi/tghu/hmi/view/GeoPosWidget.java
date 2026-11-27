/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.model.MetricsModel;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.metrics.GeoConstants;
import de.audi.atip.metrics.GeoMetric;
import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractMultilineWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.LabelCellWidget;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineEngine;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.atip.metrics.Metrics;

public abstract class GeoPosWidget
extends AbstractMultilineWidget
implements GeoConstants {
    private static final String TEXT_ZERO = "0";
    private static final String TEXT_ZERO_ZERO = "00";
    private static final String TEXT_DEGREE = "\u00b0";
    private static final String TEXT_MINUTES = "'";
    private static final String TEXT_SECONDS = "''";
    private static final String TEXT_COMMA = ",";
    private static final int POS_CELL_LABEL_INFO = 0;
    protected static final int POS_CELL_DEGREE = 1;
    protected static final int POS_CELL_DEGREE_SYMBOL = 2;
    protected static final int POS_CELL_MINUTES = 3;
    protected static final int POS_CELL_MINUTES_SYMBOL = 4;
    protected static final int POS_CELL_SECONDS = 5;
    protected static final int POS_CELL_SECONDS_COMMA = 6;
    protected static final int POS_CELL_SECONDS_AFTER_COMMA = 7;
    protected static final int POS_CELL_SECONDS_AFTER_COMMA_SYMBOL = 8;
    protected static final int POS_CELL_DIRECTION = 9;
    protected static int[] valueCellMapping = new int[5];
    private LineDescription[] geoLineDescs;
    private int[][] geoValues;
    private int[][] originalValues = new int[2][5];
    protected int inputType = 0;
    protected int inputField = 0;
    private int[] labelIndices;

    private LineDescription[] buildLineDescsGeo() {
        int[] nArray;
        LineDescription lineDescription = new LineDescription();
        lineDescription.evaluationDirection = 1;
        lineDescription.cellTypes = new int[]{1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
        lineDescription.cellAttributes = new int[10][8];
        nArray = lineDescription.cellAttributes[0];
        nArray[0] = -1;
        nArray[1] = 0;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[1];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[2];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[3];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[4];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[5];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[6];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[7];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[8];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 1;
        nArray[4] = -1;
        nArray[5] = 1;
        nArray[6] = 0;
        nArray = lineDescription.cellAttributes[9];
        nArray[0] = -1;
        nArray[1] = 1;
        nArray[2] = -1;
        nArray[3] = 0;
        nArray[4] = this.getWidthForDirectionChar();
        nArray[5] = 0;
        nArray[6] = 0;
        lineDescription.cellSpaces = new int[]{3, 0, 0, 0, 0, 0, 0, 0, 0};
        LineDescription[] lineDescriptionArray = new LineDescription[1];
        lineDescriptionArray[0] = lineDescription;
        return lineDescriptionArray;
    }

    protected abstract int getWidthForDirectionChar();

    public GeoPosWidget() {
        this.geoLineDescs = this.buildLineDescsGeo();
        this.setLineDescriptions(this.geoLineDescs);
        this.currentRows = 2;
        this.maxRows = 2;
        this.cellWidgetTable = new AbstractCellWidget[this.maxRows][this.maxColumns];
        this.noOfCells = new int[this.maxRows];
        this.lineDescriptionIndex = new int[this.maxRows];
        this.lineDescriptionIndex[0] = 0;
        this.lineDescriptionIndex[1] = 0;
        this.initializeForTest();
    }

    private void initializeForTest() {
        this.geoValues = new int[2][5];
        for (int i = 0; i < this.geoValues.length; ++i) {
            for (int j = 0; j < this.geoValues[i].length; ++j) {
                this.geoValues[i][j] = 1;
            }
        }
        MetricsModel metricsModel = new MetricsModel(1);
        GeoMetric geoMetric = new GeoMetric();
        geoMetric.setGeoValues(this.geoValues);
        metricsModel.setMetric(geoMetric);
        this.model = metricsModel;
    }

    protected int getCompositeCount() {
        return 2;
    }

    public void setPaintArea(int n, int n2, int n3, int n4, int n5, int n6, int n7) {
        if (n6 > 0) {
            this.setBounds(n, n2, n3, n4);
            this.setOnScreen(true);
            this.lineOffset = n5;
            this.visibleRows = n6;
            this.pageLine = n7;
            HWGManager hWGManager = this.terminal.getHWGManager();
            if (n6 == 1) {
                if (n5 == 1) {
                    this.composites[1] = hWGManager.getMenuLine();
                    this.composites[1].setPosition(0, n2 + hWGManager.getLayout().getRowOverall() - hWGManager.getMenuClippingY());
                    this.composites[1].setOpacity(this.opacity);
                    this.setCellsOnScreen(0, false);
                    this.setCellsOnScreen(1, true);
                    this.setStandardComposite(1, this.composites, this.compositeDirty, 0);
                    this.setRowDirty(1);
                } else {
                    this.composites[0] = hWGManager.getMenuLine();
                    this.composites[0].setPosition(0, n2 - hWGManager.getMenuClippingY());
                    this.composites[0].setOpacity(this.opacity);
                    this.setCellsOnScreen(0, true);
                    this.setCellsOnScreen(1, false);
                    this.setStandardComposite(0, this.composites, this.compositeDirty, 0);
                    this.setRowDirty(0);
                }
            } else {
                this.composites[0] = hWGManager.getMenuLine();
                this.composites[0].setPosition(0, n2 - hWGManager.getMenuClippingY());
                this.composites[0].setOpacity(this.opacity);
                this.composites[1] = hWGManager.getMenuLine();
                this.composites[1].setPosition(0, n2 + hWGManager.getLayout().getRowOverall() - hWGManager.getMenuClippingY());
                this.composites[1].setOpacity(this.opacity);
                for (int i = 0; i < n6; ++i) {
                    this.setCellsOnScreen(i, true);
                    this.setStandardComposite(i, this.composites, this.compositeDirty, i);
                    this.setRowDirty(i);
                }
            }
        } else {
            this.setOnScreen(false);
        }
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        this.initConnect(hmiTerminalImpl, abstractScreenFactory);
        if (super.multicolorBitmaps != null) {
            final int colorScheme = hmiTerminalImpl.getRedrawContext().getColorScheme();
            if (super.multicolorBitmaps.length > colorScheme) {
                super.bitmapIndices = super.multicolorBitmaps[colorScheme];
            }
        }
        this.setCurrentLineDescription(0, 0);
        this.setCurrentLineDescription(1, 0);
        this.initializeCells();
        this.inputType = 0;
        this.inputField = -1;
        this.updateFromModel();
        this.propagateConnected(hmiTerminalImpl, abstractScreenFactory, b);
    }

    public void disconnecting() {
        super.disconnecting();
        for (int i = 0; i < this.currentRows; ++i) {
            this.releaseCells(i);
        }
    }

    private String buildCellText(int n, int n2) {
        if (n2 == 3 && n < 100) {
            StringBuffer stringBuffer = new StringBuffer(TEXT_ZERO);
            if (n < 10) {
                stringBuffer.append(TEXT_ZERO);
            }
            stringBuffer.append(n);
            return stringBuffer.toString();
        }
        if (n2 == 2) {
            if (n < 10) {
                StringBuffer stringBuffer = new StringBuffer(TEXT_ZERO);
                stringBuffer.append(n);
                return stringBuffer.toString();
            }
            return String.valueOf(n);
        }
        return String.valueOf(n);
    }

    public void setHighlighted(int n) {
        boolean bl = n >= 0 && n <= this.currentRows;
        this.setHighlighted(bl);
        this.inputType = 0;
        this.inputField = -1;
        if (this.cellWidgetTable != null) {
            if (n == -1) {
                for (int i = 0; i < this.currentRows; ++i) {
                    this.setCellsHighlighted(i, false);
                }
            } else {
                for (int i = 0; i < this.currentRows; ++i) {
                    this.setCellsHighlighted(i, true);
                }
            }
        }
    }

    private void setRowsDirty() {
        if (this.visibleRows > 0) {
            if (this.lineOffset == 1) {
                this.setRowDirty(1);
            } else if (this.visibleRows == 1) {
                this.setRowDirty(0);
            } else {
                this.setRowDirty(0);
                this.setRowDirty(1);
            }
        }
    }

    public void comboBoxOpened(boolean bl) {
        AbstractCellWidget abstractCellWidget = null;
        for (int i = 0; i < this.currentRows; ++i) {
            for (int j = 1; j < this.cellWidgetTable[i].length; ++j) {
                abstractCellWidget = this.cellWidgetTable[i][j];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setVisible(!bl);
                }
            }
            this.setRowDirty(i);
        }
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
            AbstractWidget.logChannel.log(10000000, "GeoPosWidget#renderLine composites = %1 compositeDirty = %2", (Object)this.composites, (Object)this.compositeDirty);
            return 0;
        }
        if (n < this.currentRows) {
            if (this.composites.length > n) {
                this.composites[n] = this.terminal.getHWGManager().getMenuLine();
                this.composites[n].setPosition(0, n2);
                this.composites[n].setOpacity(this.opacity);
                this.setCompositeDirty(n);
                this.visibleRows = this.currentRows;
                this.lineOffset = 0;
                this.setOnScreen(true);
                AbstractCellWidget[] abstractCellWidgetArray = this.cellWidgetTable[n];
                AbstractCellWidget abstractCellWidget;
                for (int i = 0; i < this.noOfCells[n]; ++i) {
                    abstractCellWidget = abstractCellWidgetArray[i];
                    abstractCellWidget.setOnScreen(true);
                    abstractCellWidget.setStandardComposite(this.composites, this.compositeDirty, n);
                }
                return 1;
            }
            AbstractWidget.logChannel.log(10000000, "GeoPosWidget#renderLine lineNumber = %1 composites.length = %2", (long)n, (long)this.composites.length);
            return 0;
        }
        AbstractWidget.logChannel.log(10000000, "GeoPosWidget#renderLine lineNumber >= currentRows");
        return 0;
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.inputField > -1) {
            int n = wheelButtonEvent.getDirection();
            int n2 = wheelButtonEvent.getClickCount();
            if (n == 0) {
                this.update(n2);
            } else {
                this.update(-1 * n2);
            }
            this.setRowDirty(this.inputType);
            wheelButtonEvent.consume();
        }
    }

    private void update(int n) {
        switch (this.inputField) {
            case 0: {
                this.handleDegreeChange(n);
                break;
            }
            case 1: {
                this.updateWithBorders(n, 0, 59);
                break;
            }
            case 2: {
                this.updateWithBorders(n, 0, 59);
                break;
            }
            case 3: {
                this.updateWithBorders(n, 0, 9);
                break;
            }
            case 4: {
                this.updateWithBorders(n, 0, 1);
                break;
            }
            default: {
                AbstractWidget.logChannel.log(10000000, "GeoPosWidget#update illegal  updatefield %1", (long)this.inputField);
            }
        }
    }

    private void handleDegreeChange(int n) {
        if (this.inputType == 1) {
            if (this.geoValues[this.inputType][this.inputField] == 180) {
                this.adjustSmallerValues(false);
            }
            this.updateWithBorders(n, 0, 180);
            if (this.geoValues[this.inputType][this.inputField] == 180) {
                this.adjustSmallerValues(true);
            }
        } else {
            if (this.geoValues[this.inputType][this.inputField] == 90) {
                this.adjustSmallerValues(false);
            }
            this.updateWithBorders(n, 0, 90);
            if (this.geoValues[this.inputType][this.inputField] == 90) {
                this.adjustSmallerValues(true);
            }
        }
    }

    private void adjustSmallerValues(final boolean b) {
        String text;
        if (b) {
            for (int i = 1; i < 4; ++i) {
                this.originalValues[this.inputType][i] = this.geoValues[this.inputType][i];
                this.geoValues[this.inputType][i] = 0;
                if (i == 3) {
                    text = "0";
                }
                else {
                    text = "00";
                }
                ((LabelCellWidget)super.cellWidgetTable[this.inputType][GeoPosWidget.valueCellMapping[i]]).setText(text);
            }
        }
        else {
            for (int j = 1; j < 4; ++j) {
                this.geoValues[this.inputType][j] = this.originalValues[this.inputType][j];
                if (j == 3) {
                    text = this.buildCellText(this.geoValues[this.inputType][j], 1);
                }
                else {
                    text = this.buildCellText(this.geoValues[this.inputType][j], 2);
                }
                ((LabelCellWidget)super.cellWidgetTable[this.inputType][GeoPosWidget.valueCellMapping[j]]).setText(text);
            }
        }
    }

    private void updateWithBorders(int n, int n2, int n3) {
        String string = "";
        int n4 = this.geoValues[this.inputType][this.inputField];
        if (n4 + n < n2) {
            this.geoValues[this.inputType][this.inputField] = n3 + (n4 + n + 1) % n3;
        } else if (n4 + n > n3) {
            this.geoValues[this.inputType][this.inputField] = n2 + (n4 + n - 1) % n3;
        } else {
            this.geoValues[this.inputType][this.inputField] += n;
        }
        if (this.inputField == 4) {
            int n6 = this.getTextIDForDirection(this.inputType);
            ((LabelCellWidget)this.cellWidgetTable[this.inputType][valueCellMapping[this.inputField]]).setTextId(n6);
        } else {
            if (this.inputField == 0 && this.inputType == 1) {
                string = this.buildCellText(this.geoValues[this.inputType][this.inputField], 3);
            } else if (this.inputField == 3) {
                string = this.buildCellText(this.geoValues[this.inputType][this.inputField], 1);
            } else {
                string = this.buildCellText(this.geoValues[this.inputType][this.inputField], 2);
            }
            ((LabelCellWidget)this.cellWidgetTable[this.inputType][valueCellMapping[this.inputField]]).setText(string);
        }
    }

    private int getTextIDForDirection(int n) {
        int n2 = this.geoValues[n][4];
        if (n == 1) {
            if (n2 == 1) {
                return this.getLabelData(3);
            }
            return this.getLabelData(2);
        }
        if (n2 == 1) {
            return this.getLabelData(4);
        }
        return this.getLabelData(5);
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        if (modelUpdateEvent.getModelType() == 9) {
            this.updateFromModel();
            this.setRowsDirty();
            modelUpdateEvent.consume();
        }
    }

    private void fillCells() {
        if (this.cellWidgetTable != null && this.cellWidgetTable.length == 2) {
            ((LabelCellWidget)this.cellWidgetTable[0][0]).setTextId(this.getLabelData(0));
            ((LabelCellWidget)this.cellWidgetTable[0][1]).setText(this.buildCellText(this.geoValues[0][0], 2));
            ((LabelCellWidget)this.cellWidgetTable[0][2]).setText(TEXT_DEGREE);
            ((LabelCellWidget)this.cellWidgetTable[0][3]).setText(this.buildCellText(this.geoValues[0][1], 2));
            ((LabelCellWidget)this.cellWidgetTable[0][4]).setText(TEXT_MINUTES);
            ((LabelCellWidget)this.cellWidgetTable[0][5]).setText(this.buildCellText(this.geoValues[0][2], 2));
            ((LabelCellWidget)this.cellWidgetTable[0][6]).setText(TEXT_COMMA);
            ((LabelCellWidget)this.cellWidgetTable[0][7]).setText(this.buildCellText(this.geoValues[0][3], 1));
            ((LabelCellWidget)this.cellWidgetTable[0][8]).setText(TEXT_SECONDS);
            ((LabelCellWidget)this.cellWidgetTable[0][9]).setTextId(this.getTextIDForDirection(0));
            ((LabelCellWidget)this.cellWidgetTable[1][0]).setTextId(this.getLabelData(1));
            ((LabelCellWidget)this.cellWidgetTable[1][1]).setText(this.buildCellText(this.geoValues[1][0], 3));
            ((LabelCellWidget)this.cellWidgetTable[1][2]).setText(TEXT_DEGREE);
            ((LabelCellWidget)this.cellWidgetTable[1][3]).setText(this.buildCellText(this.geoValues[1][1], 2));
            ((LabelCellWidget)this.cellWidgetTable[1][4]).setText(TEXT_MINUTES);
            ((LabelCellWidget)this.cellWidgetTable[1][5]).setText(this.buildCellText(this.geoValues[1][2], 2));
            ((LabelCellWidget)this.cellWidgetTable[1][6]).setText(TEXT_COMMA);
            ((LabelCellWidget)this.cellWidgetTable[1][7]).setText(this.buildCellText(this.geoValues[1][3], 1));
            ((LabelCellWidget)this.cellWidgetTable[1][8]).setText(TEXT_SECONDS);
            ((LabelCellWidget)this.cellWidgetTable[1][9]).setTextId(this.getTextIDForDirection(1));
        }
    }

    protected void initializeCells() {
        if (this.cellWidgetTable != null && this.cellWidgetTable.length == 2) {
            this.cellWidgetTable[0][0].setAlignment(1, 0, 0, -1);
            this.cellWidgetTable[0][1].setAlignment(2, 0, 0, -1);
            this.cellWidgetTable[0][3].setAlignment(2, 0, 0, -1);
            this.cellWidgetTable[0][5].setAlignment(2, 0, 0, -1);
            this.cellWidgetTable[0][7].setAlignment(2, 0, 0, -1);
            this.cellWidgetTable[0][9].setAlignment(2, 0, this.getDistanceToBorder(), -1);
            this.cellWidgetTable[1][0].setAlignment(1, 0, 0, -1);
            this.cellWidgetTable[1][1].setAlignment(2, 0, 0, -1);
            this.cellWidgetTable[1][3].setAlignment(2, 0, 0, -1);
            this.cellWidgetTable[1][5].setAlignment(2, 0, 0, -1);
            this.cellWidgetTable[1][7].setAlignment(2, 0, 0, -1);
            this.cellWidgetTable[1][9].setAlignment(2, 0, this.getDistanceToBorder(), -1);
        }
    }

    protected abstract int getDistanceToBorder();

    public int getRowsToFocus() {
        return 2;
    }

    public int getSizeForTabulator(int n) {
        return 0;
    }

    public boolean isFocusable(int n) {
        return n == 0;
    }

    public boolean isHighlighted(int n) {
        return this.isHighlighted();
    }

    protected void evaluateRow(RedrawContext redrawContext, int n, int n2) {
        LineEngine lineEngine = LineEngine.getInstance();
        AbstractCellWidget[] abstractCellWidgetArray;
        AbstractCellWidget abstractCellWidget;
        LineDescription lineDescription = this.lineDescriptions[0];
        abstractCellWidgetArray = this.cellWidgetTable[n];
        lineEngine.initializeEngine(lineDescription, abstractCellWidgetArray, this.noOfCells[n], this.width);
        if (lineDescription != null && this.noOfCells[n] > 0) {
            lineEngine.evaluatePositions();
            for (int i = 0; i < this.noOfCells[n]; ++i) {
                abstractCellWidget = abstractCellWidgetArray[i];
                if (abstractCellWidget != null) {
                    abstractCellWidget.setBounds(abstractCellWidget.getLeftPosition(), 0, abstractCellWidget.getRightPosition() - abstractCellWidget.getLeftPosition() + 1, n2);
                }
            }
        }
    }

    public void keyPressed(KeyEvent keyEvent, int n) {
        if (!keyEvent.isConsumed() && this.hasState(36)) {
            int n2 = keyEvent.getKeyCode();
            if (n2 == 17) {
                this.processEnter();
                keyEvent.consume();
            } else if (n2 == 15 && this.inputField >= 0) {
                this.processReturn();
                keyEvent.consume();
            }
        }
    }

    private void processEnter() {
        if (this.inputField >= 0) {
            this.switchToNextField();
            if (this.inputField < 0) {
                this.updateModel();
                this.processReturn();
            }
        } else {
            this.switchToNextField();
        }
    }

    private void processReturn() {
        this.inputType = 0;
        this.inputField = -1;
        this.updateFromModel();
        this.setHighlighted(-1);
        this.setHighlighted(0);
    }

    private void switchToNextField() {
        int n;
        if (this.inputField >= 0 && this.inputField <= 4) {
            this.cellWidgetTable[this.inputType][valueCellMapping[this.inputField]].setHighlighted(false);
        } else {
            for (n = 0; n < this.currentRows; ++n) {
                this.setCellsHighlighted(n, false);
            }
            if (this.inputType == 0) {
                this.cellWidgetTable[0][0].setHighlighted(true);
            }
        }
        if (this.inputType == 1 && this.inputField == 0 && this.geoValues[this.inputType][this.inputField] == 180) {
            this.inputField = 4;
        } else if (this.inputType == 0 && this.inputField == 0 && this.geoValues[this.inputType][this.inputField] == 90) {
            this.inputField = 4;
        } else {
            ++this.inputField;
            if (this.inputField == 5) {
                if (this.inputType == 1) {
                    this.inputField = -1;
                    for (n = 0; n < this.currentRows; ++n) {
                        this.setCellsHighlighted(n, true);
                    }
                    return;
                }
                this.cellWidgetTable[0][0].setHighlighted(false);
                this.setRowDirty(0);
                this.inputField = 0;
                this.inputType = 1;
                this.cellWidgetTable[1][0].setHighlighted(true);
            }
        }
        this.cellWidgetTable[this.inputType][valueCellMapping[this.inputField]].setHighlighted(true);
        this.setRowDirty(this.inputType);
    }

    private void updateModel() {
        if (this.model != null && this.model.getModelType() == 9) {
            ((GeoMetric)((MetricsModel)this.model).getMetric()).setGeoValues(this.getDeepCopy(this.geoValues));
            ((MetricsModel)this.model).metricsUpdated();
        }
    }

    private int[][] getDeepCopy(int[][] nArray) {
        int[][] nArray2;
        if (nArray != null && nArray.length == 2) {
            nArray2 = new int[nArray.length][nArray[0].length];
            for (int i = 0; i < nArray.length; ++i) {
                for (int j = 0; j < nArray[0].length; ++j) {
                    nArray2[i][j] = nArray[i][j];
                }
            }
        } else {
            AbstractWidget.logChannel.log(10000000, "GeoPosWidget#getDeepCopy original doesn't have right dimensions");
            nArray2 = new int[2][5];
        }
        return nArray2;
    }

    private void updateFromModel() {
        if (this.model != null && this.model.getModelType() == 9) {
            this.geoValues = this.getDeepCopy(((GeoMetric)((MetricsModel)this.model).getMetric()).getGeoValues());
        }
        this.fillCells();
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
    }

    public void pageFlipStopped() {
    }

    public void preparePageFlipAnimation(int n) {
    }

    public void setLabelIndices(int[] nArray) {
        this.labelIndices = nArray;
    }

    private int getLabelData(int n) {
        if (this.labelIndices != null && n < this.labelIndices.length) {
            return this.labelIndices[n];
        }
        return -1;
    }

    static {
        GeoPosWidget.valueCellMapping[0] = 1;
        GeoPosWidget.valueCellMapping[1] = 3;
        GeoPosWidget.valueCellMapping[2] = 5;
        GeoPosWidget.valueCellMapping[3] = 7;
        GeoPosWidget.valueCellMapping[4] = 9;
    }
}

