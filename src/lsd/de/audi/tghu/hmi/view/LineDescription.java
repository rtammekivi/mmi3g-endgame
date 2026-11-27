/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

public class LineDescription {
    public static final int ATT_LEFT_POSITION = 0;
    public static final int ATT_TYPE_LEFT_POS = 1;
    public static final int ATT_RIGHT_POSITION = 2;
    public static final int ATT_TYPE_RIGHT_POS = 3;
    public static final int ATT_LENGTH = 4;
    public static final int ATT_TYPE_LENGTH = 5;
    public static final int ATT_CELL_EVAL_DIRECTION = 6;
    public static final int ATT_CELL_TABULATOR_MAPPING = 7;
    public static final int FIXED = 0;
    public static final int DYNAMIC = 1;
    public static final int DYNAMIC_BOUNDED = 2;
    public static final int TABULATOR = 3;
    public static final int LEFT_TO_RIGHT = 0;
    public static final int RIGHT_TO_LEFT = 1;
    public static final int USER_DEFINED = 2;
    public static final int POSITION_FROM_BOUNDARY = -1;
    public static final int TABULATOR_NO_DEFAULT_VALUE = -1;
    public static final int TABULATOR_NO_CALCULATION = -2;
    public static final int CUSTOM_TYPE_TMC_EU = 0;
    public int[] calcOrder = null;
    public int[][] cellAttributes = null;
    public int[] cellSpaces = null;
    public int[] cellTypes = null;
    public int evaluationDirection = 0;
    public int customType = -1;

    public void setCustomType(int n) {
        this.customType = n;
    }
}

