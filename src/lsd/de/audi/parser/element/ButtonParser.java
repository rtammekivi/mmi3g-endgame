/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser.element;

import de.audi.commons.tools.TokenReaderIFC;
import de.audi.parser.ParseException;
import de.audi.parser.element.AbstractElementParser;
import de.audi.parser.element.ElementParserIFC;
import de.audi.tghu.development.model.ButtonModel;
import de.audi.tghu.development.model.ScreenElementModel;
import java.io.IOException;

public class ButtonParser
extends AbstractElementParser
implements ElementParserIFC {
    public ScreenElementModel parseElement(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        ButtonModel buttonModel = null;
        if (stringArray[0].toLowerCase().equals((Object)"button")) {
            buttonModel = new ButtonModel();
            try {
                String[] stringArray2;
                while (tokenReaderIFC.ready()) {
                    stringArray2 = tokenReaderIFC.readTokens();
                    if (!(stringArray2.length <= 0)) {
                        if (stringArray2[0].toLowerCase().equals((Object)"value")) {
                            int n;
                            long l;
                            if (stringArray2.length != 5) {
                                throw new ParseException((String)"Button: wrong number of arguments for value");
                            }
                            try {
                                n = Integer.decode((String)stringArray2[2]).intValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"Button: NAMESPACE not a number", (int)2);
                            }
                            try {
                                l = Long.decode((String)stringArray2[3]).longValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"Button: KEY not a number", (int)3);
                            }
                            buttonModel.setKeyValue((int)this.getDataSource((String)stringArray2[1]), (int)n, (long)l, (String)stringArray2[4]);
                            continue;
                        }
                        if (stringArray2[0].equals((Object)"label")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"Button: wrong number of arguments for LABEL");
                            }
                            buttonModel.setLabel((String)stringArray2[1]);
                            continue;
                        }
                        if (stringArray2[0].equals((Object)"poll")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"Button: wrong number of arguments for POLL");
                            }
                            try {
                                buttonModel.setRefreshInterval((int)Integer.decode((String)stringArray2[1]).intValue());
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"Button: POLL not a number", (int)1);
                            }
                        }
                        tokenReaderIFC.setReReadLastLine();
                        break;
                    }
                }
            }
            catch (IOException iOException) {
                throw new ParseException((String)"Could not read the next TokenLine!");
            }
            if (!buttonModel.areRequiredFieldsSet()) {
                throw new ParseException((String)"BUTTON: invalid number of parameters");
            }
        } else {
            throw new ParseException((String)"Wrong parser used: ButtonParser!");
        }
        return buttonModel;
    }
}

