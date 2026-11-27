/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.AbstractCellWidget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.IMenuManager;
import de.audi.tghu.hmi.view.LineDescription;
import de.audi.tghu.hmi.view.LineDescriptionCustomHandler;
import de.audi.tghu.hmi.view.WidgetConstants;

public class LineEngine
implements WidgetConstants {
    private static final int LEFT_POSITION = -1;
    private static final int LENGTH = 0;
    private static final int RIGHT_POSITION = 1;
    private static LineEngine lineEngine = null;
    private static LineDescription currentLineDescription = null;
    private static AbstractCellWidget[] cells = null;
    private static int noOfCells = 0;
    private static int width = 0;
    private static boolean[] positionCalculated = new boolean[10];
    private static IMenuManager menuManager = null;

    private LineEngine() {
    }

    public static LineEngine getInstance() {
        if (lineEngine == null) {
            lineEngine = new LineEngine();
        }
        return lineEngine;
    }

    public void setMenuManager(IMenuManager iMenuManager) {
        menuManager = iMenuManager;
    }

    public void evaluatePositions() {
        if (currentLineDescription != null && LineEngine.currentLineDescription.cellAttributes != null && LineEngine.currentLineDescription.cellSpaces != null && cells != null) {
            if (LineEngine.currentLineDescription.evaluationDirection == 2) {
                int n2;
                int n;
                if (noOfCells > positionCalculated.length) {
                    positionCalculated = new boolean[noOfCells];
                }
                for (n = 0; n < noOfCells; ++n) {
                    LineEngine.positionCalculated[n] = false;
                }
                for (n = 0; n < noOfCells; ++n) {
                    n2 = LineEngine.currentLineDescription.calcOrder[n];
                    if (0 < n2 && n2 < noOfCells - 1 && positionCalculated[n2 - 1] && positionCalculated[n2 + 1]) {
                        this.calculateStartPosition(n2, -1);
                        this.calculateStartPosition(n2, 1);
                    } else {
                        this.calculatePositions(LineEngine.currentLineDescription.calcOrder[n]);
                    }
                    LineEngine.positionCalculated[n2] = true;
                }
            } else {
                int n = 0;
                int n3 = noOfCells;
                int n4 = 1;
                if (LineEngine.currentLineDescription.evaluationDirection == 1) {
                    n = noOfCells - 1;
                    n3 = -1;
                    n4 = -1;
                }
                int n5 = 0;
                for (int i = n; i != n3; i += n4) {
                    n5 = 0;
                    if (LineEngine.currentLineDescription.cellAttributes[i][1] == 0) {
                        ++n5;
                    }
                    if (LineEngine.currentLineDescription.cellAttributes[i][3] == 0) {
                        ++n5;
                    }
                    if (LineEngine.currentLineDescription.cellAttributes[i][5] == 0) {
                        ++n5;
                    }
                    if (n5 < 2) {
                        this.calculatePositions(i);
                        continue;
                    }
                    this.fixedPositions(i);
                }
            }
        }
        if (currentLineDescription != null && LineEngine.currentLineDescription.customType != -1) {
            LineDescriptionCustomHandler.formatCustomized(currentLineDescription, cells, noOfCells, width);
        }
    }

    public void initializeEngine(LineDescription lineDescription, AbstractCellWidget[] abstractCellWidgetArray, int n, int n2) {
        currentLineDescription = lineDescription;
        cells = abstractCellWidgetArray;
        noOfCells = n;
        width = n2;
    }

    private void setPosition(int n, int n2, int n3) {
        AbstractWidget.logChannel.log(100000000, "LineEngine#setPosition position: %1 positionValue: %2", (long)n3, (long)n2);
        if (n3 == -1) {
            cells[n].setLeftPosition(n2);
        } else if (n3 == 1) {
            cells[n].setRightPosition(n2);
        }
    }

    private int getTabulatorValue(int n, int n2) {
        int n3 = 0;
        if (n2 == -1) {
            n3 = LineEngine.currentLineDescription.cellAttributes[n][0];
        } else if (n2 == 1) {
            n3 = LineEngine.currentLineDescription.cellAttributes[n][2];
        } else {
            AbstractWidget.logChannel.log(10000, "LineEngine#getTabulatorValue unknown position: %1 for cellIndex: %2", (long)n2, (long)n);
        }
        if (menuManager != null) {
            return menuManager.getTabulatorPosition(n3);
        }
        AbstractWidget.logChannel.log(10000, "LineEngine#getTabulatorValue no menuManager set. MenuManager is: %1", (Object)menuManager);
        return 0;
    }

    private void calculateEndPosition(int n, int n2) {
        int n3 = width - 1;
        int n4 = 0;
        int n5 = 0;
        int n6 = 0;
        int n7 = 0;
        if (cells[n] != null) {
            if (n2 == -1) {
                n7 = 1;
                n6 = LineEngine.currentLineDescription.cellAttributes[n][1];
            } else if (n2 == 1) {
                n7 = -1;
                n6 = LineEngine.currentLineDescription.cellAttributes[n][3];
            }
            if (LineEngine.currentLineDescription.cellAttributes[n][5] != 0 && n6 != 0) {
                if (n6 == 3) {
                    n5 = this.getTabulatorValue(n, n2);
                } else {
                    int n8 = cells[n].getSize();
                    if (LineEngine.currentLineDescription.cellAttributes[n][5] == 2 && n8 > LineEngine.currentLineDescription.cellAttributes[n][4]) {
                        n8 = LineEngine.currentLineDescription.cellAttributes[n][4];
                    }
                    n5 = this.currentValue(n, n7);
                    n5 += (n8 - 1) * n2;
                    if (LineEngine.currentLineDescription.cellAttributes[n][3] == 2) {
                        n3 = this.fixedValue(n, n2);
                    }
                }
            } else if (n6 == 0) {
                n5 = this.fixedValue(n, n2);
            } else if (LineEngine.currentLineDescription.cellAttributes[n][5] == 0) {
                n5 = this.currentValue(n, n7);
                n5 += (LineEngine.currentLineDescription.cellAttributes[n][4] - 1) * n2;
            }
            n5 = this.keepPositionValid(n5, n4, n3);
            this.setPosition(n, n5, n2);
        }
    }

    private void calculatePositions(int n) {
        if (0 <= n && n < noOfCells) {
            int n2 = 0;
            if (LineEngine.currentLineDescription.evaluationDirection == 2) {
                n2 = LineEngine.currentLineDescription.cellAttributes[n][6];
            } else {
                n2 = LineEngine.currentLineDescription.evaluationDirection;
            }
            switch (n2) {
                case 0: {
                    this.calculateStartPosition(n, -1);
                    this.calculateEndPosition(n, 1);
                    break;
                }
                case 1: {
                    this.calculateStartPosition(n, 1);
                    this.calculateEndPosition(n, -1);
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(100000000, "LineEngine#calculatePositions unknown evaluation direction: ", (long)n2);
                }
            }
        }
    }

    private void calculateStartPosition(int n, int n2) {
        int n3 = width - 1;
        int n4 = 0;
        int n5 = 0;
        int n6 = 0;
        if (cells[n] != null) {
            if (n2 == -1) {
                n6 = LineEngine.currentLineDescription.cellAttributes[n][1];
            } else if (n2 == 1) {
                n6 = LineEngine.currentLineDescription.cellAttributes[n][3];
            } else {
                AbstractWidget.logChannel.log(10000, "LineEngine#calculateStartPosition invalid positionType: ", (long)n2);
                n6 = LineEngine.currentLineDescription.cellAttributes[n][1];
            }
            if (n6 == 0) {
                n5 = this.fixedValue(n, n2);
            } else if (n6 == 3) {
                n5 = this.getTabulatorValue(n, n2);
            } else {
                n5 = this.evaluateSpacing(n, n2);
                if (n6 == 2) {
                    n3 = this.fixedValue(n, n2);
                }
            }
            n5 = this.keepPositionValid(n5, n4, n3);
            this.setPosition(n, n5, n2);
        }
    }

    private int currentValue(int n, int n2) {
        if (n2 == -1) {
            return cells[n].getLeftPosition();
        }
        if (n2 == 1) {
            return cells[n].getRightPosition();
        }
        AbstractWidget.logChannel.log(10000, "LineEngine#currentValue position unknown: %1 ", (long)n2);
        return -1;
    }

    private int evaluateSpacing(int n, int n2) {
        int n3 = -1;
        int n4 = 0;
        boolean bl = true;
        int n5 = 0;
        if (n2 == 1) {
            if (n >= noOfCells - 1) {
                bl = false;
                AbstractWidget.logChannel.log(10000, "LineEngine#evaluateSpacing invalid cellIndex: ", (long)n);
            }
        } else if (n2 == -1) {
            n5 = -1;
            if (n <= 0) {
                bl = false;
                AbstractWidget.logChannel.log(10000, "LineEngine#evaluateSpacing invalid cellIndex: ", (long)n);
            }
        }
        if (bl && LineEngine.currentLineDescription.cellAttributes != null && LineEngine.currentLineDescription.cellSpaces != null) {
            AbstractCellWidget abstractCellWidget = cells[n + n2];
            n4 = LineEngine.currentLineDescription.cellSpaces[n + n5];
            if (abstractCellWidget != null) {
                int n6 = 0;
                if (n2 == 1) {
                    n6 = abstractCellWidget.getLeftPosition();
                } else if (n2 == -1) {
                    n6 = abstractCellWidget.getRightPosition();
                }
                n3 = n6 + n4 * -n2;
            }
        } else {
            AbstractWidget.logChannel.log(10000, "LineEngine#evaluateSpacing no spacing - not implemented yet");
        }
        return n3;
    }

    private int fixedLeftPosition(int n) {
        int n2 = 0;
        if (LineEngine.currentLineDescription.cellAttributes[n][0] == -1) {
            n2 = 0;
        } else {
            n2 = LineEngine.currentLineDescription.cellAttributes[n][0];
        }
        return n2;
    }

    private void fixedPositions(int n) {
        AbstractCellWidget abstractCellWidget = cells[n];
        if (abstractCellWidget != null) {
            int n2 = 0;
            int n3 = 0;
            if (LineEngine.currentLineDescription.cellAttributes[n][1] == 0 && LineEngine.currentLineDescription.cellAttributes[n][3] == 0) {
                n2 = this.fixedLeftPosition(n);
                n3 = this.fixedRightPosition(n);
            } else if (LineEngine.currentLineDescription.cellAttributes[n][1] == 0 && LineEngine.currentLineDescription.cellAttributes[n][5] == 0) {
                n2 = this.fixedLeftPosition(n);
                int n4 = LineEngine.currentLineDescription.cellAttributes[n][4];
                n3 = n2 + n4 - 1;
            } else if (LineEngine.currentLineDescription.cellAttributes[n][3] == 0 && LineEngine.currentLineDescription.cellAttributes[n][5] == 0) {
                n3 = this.fixedRightPosition(n);
                int n5 = LineEngine.currentLineDescription.cellAttributes[n][4];
                n2 = n3 - n5 + 1;
            }
            abstractCellWidget.setLeftPosition(n2);
            abstractCellWidget.setRightPosition(n3);
        }
    }

    private int fixedRightPosition(int n) {
        int n2 = 0;
        if (LineEngine.currentLineDescription.cellAttributes[n][2] == -1) {
            n2 = width - 1;
        } else {
            n2 = LineEngine.currentLineDescription.cellAttributes[n][2];
        }
        return n2;
    }

    private int fixedValue(int n, int n2) {
        switch (n2) {
            case -1: {
                return this.fixedLeftPosition(n);
            }
            case 1: {
                return this.fixedRightPosition(n);
            }
            case 0: {
                return this.fixedLeftPosition(n);
            }
        }
        AbstractWidget.logChannel.log(10000, "LineEngine#calculateStartPosition invalid value type: ", (long)n2);
        return 0;
    }

    private int keepPositionValid(int n, int n2, int n3) {
        if (n > n3) {
            n = n3;
        }
        if (n < n2) {
            n = n2;
        }
        return n;
    }
}

