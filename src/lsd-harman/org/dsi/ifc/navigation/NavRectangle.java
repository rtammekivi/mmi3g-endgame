/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.navigation;

import java.io.StringWriter;

public class NavRectangle {
    public int x_left;
    public int x_right;
    public int y_bottom;
    public int y_up;

    public NavRectangle() {
        this.x_left = 0;
        this.x_right = 0;
        this.y_bottom = 0;
        this.y_up = 0;
    }

    public NavRectangle(int n, int n2, int n3, int n4) {
        this.x_left = n;
        this.x_right = n2;
        this.y_bottom = n3;
        this.y_up = n4;
    }

    public int getX_left() {
        return this.x_left;
    }

    public int getX_right() {
        return this.x_right;
    }

    public int getY_bottom() {
        return this.y_bottom;
    }

    public int getY_up() {
        return this.y_up;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("NavRectangle(");
        stringWriter.write(String.valueOf(this.x_left));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.x_right));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.y_bottom));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.y_up));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

