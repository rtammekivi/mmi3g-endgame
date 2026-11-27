/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

public interface TextToolExport {
    public static final int WIDTH_DESIRED = 0;
    public static final int WIDTH_ACTUAL = 1;
    public static final int HEIGHT_DESIRED = 2;
    public static final int HEIGHT_ACTUAL = 3;

    public int[] getTextMaxDimension();
}

