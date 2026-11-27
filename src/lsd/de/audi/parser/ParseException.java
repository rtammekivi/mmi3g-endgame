/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser;

public class ParseException
extends Exception {
    private static final long serialVersionUID = -3225539367226750945L;
    private int tokenIndex = 0;

    public ParseException(String string, int n) {
        this(string);
        this.tokenIndex = n;
    }

    public ParseException(String string) {
        super(string);
    }

    public String getMessage() {
        String string = super.getMessage();
        return string;
    }

    public int getTokenIndex() {
        return this.tokenIndex;
    }
}

