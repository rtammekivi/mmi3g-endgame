/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.util.ArrayList;
import java.util.List;
import org.dsi.ifc.base.DSINonFatalException;

public class DSIElementBase {
    public static final short ET_UNKNOWN = -1;
    public static final short ET_BYTE = 2;
    public static final short ET_SHORT = 4;
    public static final short ET_INTEGER = 6;
    public static final short ET_LONG = 8;
    public static final short ET_BOOLEAN = 9;
    public static final short ET_STRING = 10;
    public static final short ET_CHAR = 11;
    public static final short ET_FLOAT = 12;
    public static final short ET_DOUBLE = 13;
    public static final short ET_LIST = 14;
    public static final short ET_BYTEARRAY = 81;
    public static final short ET_SHORTARRAY = 82;
    public static final short ET_INTARRAY = 83;
    public static final short ET_LONGARRAY = 84;
    public static final short ET_DOUBLEARRAY = 85;
    public static final short ET_FLOATARRAY = 86;
    public static final short ET_STRINGARRAY = 87;
    private short elementType;
    private Object simpleElement;

    public DSIElementBase() {
        this.init((short)-1, null);
    }

    public void init(short s, Object object) {
        this.elementType = s;
        this.simpleElement = object;
    }

    public void init(boolean bl) {
        this.init((short)9, new Boolean(bl));
    }

    public void init(byte by) {
        this.init((short)2, new Byte(by));
    }

    public void init(byte[] byArray) throws DSINonFatalException {
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        try {
            byteArrayOutputStream.write(byArray);
        }
        catch (IOException iOException) {
            throw new DSINonFatalException(iOException.getMessage());
        }
        this.init((short)81, byteArrayOutputStream);
    }

    public void init(int n) {
        this.init((short)6, new Integer(n));
    }

    public void init(int[] nArray) {
        ArrayList arrayList = new ArrayList();
        for (int i = 0; i < nArray.length; ++i) {
            arrayList.add(new Integer(nArray[i]));
        }
        this.init((short)83, arrayList);
    }

    public void init(long l) {
        this.init((short)8, new Long(l));
    }

    public void init(long[] lArray) {
        ArrayList arrayList = new ArrayList();
        for (int i = 0; i < lArray.length; ++i) {
            arrayList.add(new Long(lArray[i]));
        }
        this.init((short)84, arrayList);
    }

    public void init(short s) {
        this.init((short)4, new Short(s));
    }

    public void init(short[] sArray) {
        ArrayList arrayList = new ArrayList();
        for (int i = 0; i < sArray.length; ++i) {
            arrayList.add(new Short(sArray[i]));
        }
        this.init((short)82, arrayList);
    }

    public void init(float f) {
        this.init((short)12, new Float(f));
    }

    public void init(float[] fArray) {
        ArrayList arrayList = new ArrayList();
        for (int i = 0; i < fArray.length; ++i) {
            arrayList.add(new Float(fArray[i]));
        }
        this.init((short)86, arrayList);
    }

    public void init(double d) {
        this.init((short)13, new Double(d));
    }

    public void init(double[] dArray) {
        ArrayList arrayList = new ArrayList();
        for (int i = 0; i < dArray.length; ++i) {
            arrayList.add(new Double(dArray[i]));
        }
        this.init((short)85, arrayList);
    }

    public void init(List list) {
        this.init((short)14, list);
    }

    public void init(String string) {
        this.init((short)10, string);
    }

    public void init(String[] stringArray) {
        ArrayList arrayList = new ArrayList();
        for (int i = 0; i < stringArray.length; ++i) {
            arrayList.add(stringArray[i]);
        }
        this.init((short)87, arrayList);
    }

    public Object getSimpleElement() {
        return this.simpleElement;
    }

    public void setSimpleElement(Object object) {
        this.simpleElement = object;
    }

    public short getElementType() {
        return this.elementType;
    }

    public void reset() {
        this.init((short)-1, null);
    }

    public String toString() {
        return "DSIElementBase(" + super.toString() + "," + (null == this.simpleElement ? "null" : this.simpleElement.toString()) + ")";
    }
}

