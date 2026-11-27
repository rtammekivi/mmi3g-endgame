/*
 * Decompiled with CFR 0.152.
 */
package de.audi.commons.tools;

import de.audi.commons.tools.LineReader;
import de.audi.commons.tools.TokenReaderIFC;
import de.audi.commons.tools.Utils;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.UnsupportedEncodingException;

public class TokenReader
extends LineReader
implements TokenReaderIFC {
    private String[] tokens;
    private boolean reReadLastLine = false;

    public TokenReader(String string) throws FileNotFoundException, UnsupportedEncodingException {
        super(string);
    }

    public String[] readTokens() throws IOException {
        if (!this.reReadLastLine) {
            String string = super.readln();
            this.tokens = Utils.tokenizeLine(string);
        } else {
            this.reReadLastLine = false;
        }
        return this.tokens;
    }

    public String getToken(int n) {
        if (this.tokens != null && this.tokens.length >= n) {
            return this.tokens[n];
        }
        return "";
    }

    public void setReReadLastLine() {
        this.reReadLastLine = true;
    }

    public int getCurrentLine() {
        return this.getLastReadLine();
    }
}

