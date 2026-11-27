/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.addressbook;

import java.io.StringWriter;

public class ADBPersonalData {
    public String lastName;
    public String lastNameSnd;
    public String firstName;
    public String firstNameSnd;
    public String organizationName;
    public String position;

    public ADBPersonalData() {
        this.lastName = null;
        this.lastNameSnd = null;
        this.firstName = null;
        this.firstNameSnd = null;
        this.organizationName = null;
        this.position = null;
    }

    public ADBPersonalData(String string, String string2, String string3, String string4, String string5, String string6) {
        this.lastName = string;
        this.lastNameSnd = string2;
        this.firstName = string3;
        this.firstNameSnd = string4;
        this.organizationName = string5;
        this.position = string6;
    }

    public String getLastName() {
        return this.lastName;
    }

    public String getLastNameSnd() {
        return this.lastNameSnd;
    }

    public String getFirstName() {
        return this.firstName;
    }

    public String getFirstNameSnd() {
        return this.firstNameSnd;
    }

    public String getOrganizationName() {
        return this.organizationName;
    }

    public String getPosition() {
        return this.position;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("ADBPersonalData(");
        stringWriter.write(this.lastName);
        stringWriter.write(",");
        stringWriter.write(this.lastNameSnd);
        stringWriter.write(",");
        stringWriter.write(this.firstName);
        stringWriter.write(",");
        stringWriter.write(this.firstNameSnd);
        stringWriter.write(",");
        stringWriter.write(this.organizationName);
        stringWriter.write(",");
        stringWriter.write(this.position);
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

