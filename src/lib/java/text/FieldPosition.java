/*
 * Decompiled with CFR 0.152.
 */
package java.text;

public class FieldPosition {
    private int myField;
    private int beginIndex;
    private int endIndex;

    public FieldPosition(int n) {
        this.myField = n;
    }

    void clear() {
        this.endIndex = 0;
        this.beginIndex = 0;
    }

    public boolean equals(Object object) {
        if (!(object instanceof FieldPosition)) {
            return false;
        }
        FieldPosition fieldPosition = (FieldPosition)object;
        return this.myField == fieldPosition.myField && this.beginIndex == fieldPosition.beginIndex && this.endIndex == fieldPosition.endIndex;
    }

    public int getBeginIndex() {
        return this.beginIndex;
    }

    public int getEndIndex() {
        return this.endIndex;
    }

    public int getField() {
        return this.myField;
    }

    public int hashCode() {
        return this.myField * 10 + this.beginIndex * 100 + this.endIndex;
    }

    public void setBeginIndex(int n) {
        this.beginIndex = n;
    }

    public void setEndIndex(int n) {
        this.endIndex = n;
    }

    public String toString() {
        return String.valueOf(this.getClass().getName()) + "[field=" + this.myField + ", beginIndex=" + this.beginIndex + ", endIndex=" + this.endIndex + "]";
    }
}

