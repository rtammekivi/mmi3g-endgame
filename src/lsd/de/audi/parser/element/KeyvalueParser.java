/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser.element;

import de.audi.commons.tools.TokenReaderIFC;
import de.audi.parser.ParseException;
import de.audi.parser.element.AbstractElementParser;
import de.audi.parser.element.ElementParserIFC;
import de.audi.tghu.development.model.KeyValueModel;
import de.audi.tghu.development.model.ScreenElementModel;
import java.io.IOException;

public class KeyvalueParser
extends AbstractElementParser
implements ElementParserIFC {
    public ScreenElementModel parseElement(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        KeyValueModel keyValueModel = null;
        if (stringArray[0].toLowerCase().equals((Object)"keyvalue")) {
            keyValueModel = new KeyValueModel();
            try {
                String[] stringArray2;
                while (tokenReaderIFC.ready()) {
                    stringArray2 = tokenReaderIFC.readTokens();
                    if (!(stringArray2.length <= 0)) {
                        if (stringArray2[0].toLowerCase().equals((Object)"value")) {
                            int n;
                            long l;
                            if (stringArray2.length != 5) {
                                throw new ParseException((String)"KeyValue: wrong number of arguments for value");
                            }
                            try {
                                n = Integer.decode((String)stringArray2[3]).intValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"KeyValue: NAMESPACE not a number");
                            }
                            try {
                                l = Long.decode((String)stringArray2[4]).longValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"KeyValue: KEY not a number");
                            }
                            if (stringArray2[1].equals((Object)"int")) {
                                keyValueModel.setValueInt((int)this.getDataSource((String)stringArray2[2]), (int)n, (long)l);
                            }
                            if (stringArray2[1].equals((Object)"String")) {
                                keyValueModel.setValueString((int)this.getDataSource((String)stringArray2[2]), (int)n, (long)l);
                            }
                            continue;
                        }
                        if (stringArray2[0].equals((Object)"label")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"KeyValue: wrong number of arguments for LABEL");
                            }
                            keyValueModel.setLabel((String)stringArray2[1]);
                            continue;
                        }
                        if (stringArray2[0].equals((Object)"poll")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)("KeyValue: wrong number of arguments for POLL: " + stringArray2.length));
                            }
                            try {
                                keyValueModel.setRefreshInterval((int)Integer.decode((String)stringArray2[1]).intValue());
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"KeyValue: POLL not a number", (int)1);
                            }
                        }
                        if (stringArray2[0].equals((Object)"format")) {
                            if (stringArray2.length != 3) {
                                throw new ParseException((String)("KeyValue: wrong number of arguments for FORMAT: " + stringArray2.length));
                            }
                            try {
                                keyValueModel.setFormat((double)Double.parseDouble((String)stringArray2[1]), (String)stringArray2[2]);
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"KeyValue: FORMAT not a number", (int)1);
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
            catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
                throw new ParseException((String)"KEYVALUE: invalid number of parameters");
            }
            if (!keyValueModel.areRequiredFieldsSet()) {
                throw new ParseException((String)"KEYVALUE: invalid number of parameters");
            }
        } else {
            throw new ParseException((String)"Wrong parser used: KeyvalueParser!");
        }
        return keyValueModel;
    }
}

