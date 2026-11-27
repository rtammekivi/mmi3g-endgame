/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.ListCell;

public class IconCell
implements ListCell {
    public static final int TYPE_ICON_SIMPLE = 0;
    public static final int TYPE_ICON_TEXT = 1;
    public static final int FONT_SIZE_IN_POINTS = 0;
    public static final int FONT_SIZE_IN_PIXELS = 1;
    private int type;
    private int resourceId;
    private String resourcePath;
    private String iconText;
    private int fontReference;
    private int fontSize;
    private int fontSizeType = 1;
    private int textColor;
    private int deltaX;
    private int deltaY;

    public IconCell(int n, String string, int n2, int n3, int n4, int n5, int n6) {
        this.resourceId = n;
        this.iconText = string;
        this.fontReference = n2;
        this.fontSize = n3;
        this.textColor = n4;
        this.deltaX = n5;
        this.deltaY = n6;
        this.type = 1;
    }

    public IconCell(String string, String string2, int n, int n2, int n3, int n4, int n5) {
        this.resourcePath = string;
        this.iconText = string2;
        this.fontReference = n;
        this.fontSize = n2;
        this.textColor = n3;
        this.deltaX = n4;
        this.deltaY = n5;
        this.type = 1;
    }

    public IconCell(int n) {
        this.resourceId = n;
        this.type = 0;
    }

    public IconCell(String string) {
        this.resourcePath = string;
        this.type = 0;
    }

    public boolean equals(ListCell listCell) {
        if (listCell == null || !(listCell instanceof IconCell)) {
            return false;
        }
        IconCell iconCell = (IconCell)listCell;
        if (this.resourceId == iconCell.resourceId && this.type == iconCell.type && this.iconText == iconCell.iconText && this.fontReference == iconCell.fontReference && this.fontSize == iconCell.fontSize && this.textColor == iconCell.textColor && this.deltaY == iconCell.deltaY && this.deltaX == iconCell.deltaX) {
            return true;
        }
        return false;
    }

    public int getDeltaX() {
        return this.deltaX;
    }

    public int getDeltaY() {
        return this.deltaY;
    }

    public int getTextColor() {
        return this.textColor;
    }

    public int getFontReference() {
        return this.fontReference;
    }

    public int getFontSize() {
        return this.fontSize;
    }

    public String getIconText() {
        return this.iconText;
    }

    public int getResourceId() {
        return this.resourceId;
    }

    public int getType() {
        return this.type;
    }

    public int getFontSizeType() {
        return this.fontSizeType;
    }

    public void setFontSizeType(int n) {
        this.fontSizeType = n;
    }

    public boolean loadIconViaPath() {
        return this.resourcePath != null;
    }

    public void initializeIconTextID(int n, String string, int n2, int n3, int n4, int n5, int n6) {
        this.resourceId = n;
        this.resourcePath = null;
        this.iconText = string;
        this.fontReference = n2;
        this.fontSize = n3;
        this.textColor = n4;
        this.deltaX = n5;
        this.deltaY = n6;
        this.type = 1;
    }

    public void initializeIconTextPath(String string, String string2, int n, int n2, int n3, int n4, int n5) {
        this.resourceId = -1;
        this.resourcePath = string;
        this.iconText = string2;
        this.fontReference = n;
        this.fontSize = n2;
        this.textColor = n3;
        this.deltaX = n4;
        this.deltaY = n5;
        this.type = 1;
    }

    public void initializeIconSimpleID(int n) {
        this.resourceId = n;
        this.resourcePath = null;
        this.iconText = null;
        this.fontReference = -1;
        this.fontSize = -1;
        this.textColor = -1;
        this.deltaX = -1;
        this.deltaY = -1;
        this.type = 0;
    }

    public void initializeIconSimplePath(String string) {
        this.resourceId = -1;
        this.resourcePath = string;
        this.iconText = null;
        this.fontReference = -1;
        this.fontSize = -1;
        this.textColor = -1;
        this.deltaX = -1;
        this.deltaY = -1;
        this.type = 0;
    }

    public String getResourcePath() {
        return this.resourcePath;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("resourceId: ").append(this.resourceId);
        stringBuffer.append(", resourcePath: ").append(this.resourcePath);
        if (this.type == 1) {
            stringBuffer.append(", iconText: ").append(this.iconText);
            stringBuffer.append(", fontReference: ").append(this.fontReference);
            stringBuffer.append(", fontSize: ").append(this.fontSize);
            stringBuffer.append(", textColor: ").append(this.textColor);
            stringBuffer.append(", deltaX: ").append(this.deltaX);
            stringBuffer.append(", deltaY: ").append(this.deltaY);
        }
        return stringBuffer.toString();
    }
}

