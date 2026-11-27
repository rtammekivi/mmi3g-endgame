/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.profilemanager;

import java.io.StringWriter;

public class ProfileInfo {
    public long num;
    public String name;
    public String pin;
    public long[] accessRightsToProfile;

    public ProfileInfo() {
        this.num = 0L;
        this.name = null;
        this.pin = null;
        this.accessRightsToProfile = null;
    }

    public ProfileInfo(long l, String string, String string2, long[] lArray) {
        this.num = l;
        this.name = string;
        this.pin = string2;
        this.accessRightsToProfile = lArray;
    }

    public long getNum() {
        return this.num;
    }

    public String getName() {
        return this.name;
    }

    public String getPin() {
        return this.pin;
    }

    public long[] getAccessRightsToProfile() {
        return this.accessRightsToProfile;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ProfileInfo(");
        stringWriter.write(String.valueOf(this.num));
        stringWriter.write(",");
        stringWriter.write(this.name);
        stringWriter.write(",");
        stringWriter.write(this.pin);
        stringWriter.write(",");
        if (null == this.accessRightsToProfile) {
            stringWriter.write("<null>");
        } else {
            for (int i = 0; i < this.accessRightsToProfile.length; ++i) {
                stringWriter.write(String.valueOf(this.accessRightsToProfile[i]));
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

