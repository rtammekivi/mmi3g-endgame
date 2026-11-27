/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser.element;

import de.audi.parser.ParseException;

public abstract class AbstractElementParser {
    protected static final String TYPE_INT = "int";
    protected static final String TYPE_STRING = "String";
    protected static final String SRC_PERSISTENCE = "per";
    protected static final String SRC_SYSTEM = "sys";
    protected static final String DATASRCNAME_PERSISTENCE = "per";
    protected static final String DATASRCNAME_SYSTEM = "sys";
    protected static final String HORIZONTAL = "horizontal";
    protected static final String VERTICAL = "vertical";

    protected int getDataSource(String string) throws ParseException {
        if (string != null && string.length() != 0) {
            if (string.equals("per")) {
                return 0;
            }
            if (string.equals("sys")) {
                return 1;
            }
        }
        throw new ParseException("Invalid data source specified");
    }
}

