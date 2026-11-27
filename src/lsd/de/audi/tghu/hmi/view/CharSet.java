/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import java.io.UnsupportedEncodingException;

public class CharSet {
    private int type = 0;
    private String fileName = null;
    private char[] characters = null;
    private int[] deltaX = null;
    private int[] deltaY = null;
    private float[] deltaW = null;
    private byte[] flags = null;
    private char[][] characterTable = null;
    private boolean edited = false;

    public CharSet(char[] cArray, int[] nArray, int[] nArray2, float[] fArray, byte[] byArray) {
        this(cArray, null, nArray, nArray2, fArray, byArray);
    }

    public CharSet(char[] cArray, char[][] cArray2, int[] nArray, int[] nArray2, float[] fArray, byte[] byArray) {
        this.characters = cArray;
        this.characterTable = cArray2;
        this.deltaX = nArray;
        this.deltaY = nArray2;
        this.deltaW = fArray;
        this.flags = byArray;
    }

    public void setFileName(String string) {
        this.fileName = string;
    }

    public String getFileName() {
        return this.fileName;
    }

    public void setType(int n) {
        this.type = n;
    }

    public int getType() {
        return this.type;
    }

    public void setCharacters(char[] cArray) {
        this.characters = cArray;
    }

    public char[] getCharacters() {
        return this.characters;
    }

    public void setCharacterTable(char[][] cArray) {
        this.characterTable = cArray;
    }

    public char[][] getCharacterTable() {
        if (this.characterTable == null) {
            this.characterTable = new char[this.characters.length][1];
            for (int i = 0; i < this.characters.length; ++i) {
                this.characterTable[i][0] = this.characters[i];
            }
        }
        return this.characterTable;
    }

    public int getLength() {
        return this.characters.length;
    }

    public void setDeltaX(int[] nArray) {
        this.deltaX = nArray;
    }

    public int[] getDeltaX() {
        return this.deltaX;
    }

    public void setDeltaY(int[] nArray) {
        this.deltaY = nArray;
    }

    public int[] getDeltaY() {
        return this.deltaY;
    }

    public void setDeltaW(float[] fArray) {
        this.deltaW = fArray;
    }

    public float[] getDeltaW() {
        return this.deltaW;
    }

    public void setFlags(byte[] byArray) {
        this.flags = byArray;
    }

    public byte[] getFlags() {
        return this.flags;
    }

    public void setEdited(boolean bl) {
        this.edited = bl;
    }

    public boolean hasBeenEdited() {
        return this.edited;
    }

    public boolean hasSubcharacters() {
        return this.characterTable != null && this.characterTable[0].length > 1;
    }

    public int getSubcharacterLength() {
        if (this.characterTable == null) {
            return 1;
        }
        return this.characterTable[0].length;
    }

    public byte[] getBytes(String string) {
        try {
            return new String(this.characters).getBytes(string);
        }
        catch (UnsupportedEncodingException unsupportedEncodingException) {
            unsupportedEncodingException.printStackTrace();
            return null;
        }
    }
}

