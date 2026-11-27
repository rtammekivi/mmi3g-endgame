/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.amfmtuner;

import java.io.StringWriter;

public class HDPSDInfo {
    public String genre;
    public long language;
    public String shortDescription;
    public String contentField;
    public String price;
    public String validUntil;
    public String contactURL;
    public short receivedAs;
    public String nameOfSeller;
    public String comrDescription;
    public String mimeType;
    public byte[] binaryData;

    public HDPSDInfo() {
        this.genre = null;
        this.language = 0L;
        this.shortDescription = null;
        this.contentField = null;
        this.price = null;
        this.validUntil = null;
        this.contactURL = null;
        this.receivedAs = 0;
        this.nameOfSeller = null;
        this.comrDescription = null;
        this.mimeType = null;
        this.binaryData = null;
    }

    public HDPSDInfo(String string, long l, String string2, String string3, String string4, String string5, String string6, short s, String string7, String string8, String string9, byte[] byArray) {
        this.genre = string;
        this.language = l;
        this.shortDescription = string2;
        this.contentField = string3;
        this.price = string4;
        this.validUntil = string5;
        this.contactURL = string6;
        this.receivedAs = s;
        this.nameOfSeller = string7;
        this.comrDescription = string8;
        this.mimeType = string9;
        this.binaryData = byArray;
    }

    public String getGenre() {
        return this.genre;
    }

    public long getLanguage() {
        return this.language;
    }

    public String getShortDescription() {
        return this.shortDescription;
    }

    public String getContentField() {
        return this.contentField;
    }

    public String getPrice() {
        return this.price;
    }

    public String getValidUntil() {
        return this.validUntil;
    }

    public String getContactURL() {
        return this.contactURL;
    }

    public short getReceivedAs() {
        return this.receivedAs;
    }

    public String getNameOfSeller() {
        return this.nameOfSeller;
    }

    public String getComrDescription() {
        return this.comrDescription;
    }

    public String getMimeType() {
        return this.mimeType;
    }

    public byte[] getBinaryData() {
        return this.binaryData;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("HDPSDInfo(");
        stringWriter.write(this.genre);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.language));
        stringWriter.write(",");
        stringWriter.write(this.shortDescription);
        stringWriter.write(",");
        stringWriter.write(this.contentField);
        stringWriter.write(",");
        stringWriter.write(this.price);
        stringWriter.write(",");
        stringWriter.write(this.validUntil);
        stringWriter.write(",");
        stringWriter.write(this.contactURL);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.receivedAs));
        stringWriter.write(",");
        stringWriter.write(this.nameOfSeller);
        stringWriter.write(",");
        stringWriter.write(this.comrDescription);
        stringWriter.write(",");
        stringWriter.write(this.mimeType);
        stringWriter.write(",");
        if (null == this.binaryData) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.binaryData.length; ++i) {
                stringWriter.write(String.valueOf(this.binaryData[i]));
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

