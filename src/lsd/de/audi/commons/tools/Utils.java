/*
 * Decompiled with CFR 0.152.
 */
package de.audi.commons.tools;

import java.io.IOException;
import java.io.StreamTokenizer;
import java.io.StringReader;
import java.util.ArrayList;

public class Utils {
    public static String[] tokenizeLine(String string) {
        ArrayList arrayList = new ArrayList();
        StreamTokenizer streamTokenizer = new StreamTokenizer(new StringReader(string));
        streamTokenizer.resetSyntax();
        streamTokenizer.quoteChar(34);
        streamTokenizer.slashSlashComments(true);
        streamTokenizer.wordChars(40, 122);
        streamTokenizer.commentChar(35);
        try {
            while (streamTokenizer.nextToken() != -1) {
                if (streamTokenizer.sval != null) {
                    arrayList.add(streamTokenizer.sval);
                }
            }
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
        return (String[])(Object)arrayList.toArray(new String[arrayList.size()]);
    }
}

