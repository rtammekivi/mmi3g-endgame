/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.Helpers;
import java.util.ArrayList;
import org.dsi.ifc.base.DSINonFatalException;

public class DSIElement {
    public static final int INITIALPAYLOADSIZE = 256;
    public short componentType;
    public short elementType;
    public byte[] payloadData;
    public int payloadSize;
    private ArrayList elements;
    private boolean inUse = false;

    public DSIElement() {
        this.init((short)0, (short)0);
    }

    public DSIElement(short s, short s2) {
        this.init(s, s2);
    }

    public DSIElement(DSIElement dSIElement) throws DSINonFatalException {
        this.init(dSIElement.getComponentType(), dSIElement.getElementType());
        this.setPayloadData(dSIElement.getPayloadData(), dSIElement.getPayloadSize());
    }

    protected void init(short s, short s2) {
        this.componentType = s;
        this.elementType = s2;
        this.payloadData = new byte[256];
        this.payloadSize = 0;
        this.elements = new ArrayList();
    }

    public short getComponentType() {
        return this.componentType;
    }

    public short getElementType() {
        return this.elementType;
    }

    public byte[] getPayloadData() {
        return this.payloadData;
    }

    public int getPayloadSize() {
        return this.payloadSize;
    }

    public void setComponentType(short s) {
        this.componentType = s;
    }

    public void setElementType(short s) {
        this.elementType = s;
    }

    public void setPayloadData(byte[] byArray, int n) {
        this.payloadData = byArray;
        this.payloadSize = n;
    }

    public void addElement(DSIElement dSIElement) {
        this.elements.add(dSIElement);
    }

    protected void reallocPayload(int n) {
        if (n > this.payloadSize) {
            this.payloadData = new byte[n];
        }
    }

    public String toString() {
        return "DSIElement(" + String.valueOf(this.componentType) + "," + String.valueOf(this.elementType) + "," + (null == this.elements ? "null" : String.valueOf(this.elements.size())) + "," + String.valueOf(this.payloadSize) + "," + Helpers.getHexDump(this.payloadData, false) + ")";
    }

    public final boolean isInUse() {
        return this.inUse;
    }

    public final void setInUse(boolean bl) {
        this.inUse = bl;
    }

    public final void reset() {
        this.setInUse(false);
    }
}

