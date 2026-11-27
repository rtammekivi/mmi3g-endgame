/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser.element;

import de.audi.commons.tools.TokenReaderIFC;
import de.audi.parser.ParseException;
import de.audi.parser.element.AbstractElementParser;
import de.audi.parser.element.ElementParserIFC;
import de.audi.tghu.development.model.ExportModel;
import de.audi.tghu.development.model.ScreenElementModel;
import java.io.IOException;

public class ExportParser
extends AbstractElementParser
implements ElementParserIFC {
    public ScreenElementModel parseElement(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        ExportModel exportModel = null;
        String string;
        String string2;
        String string3;
        if (stringArray[0].equalsIgnoreCase("export")) {
            exportModel = new ExportModel();
            string = null;
            string2 = null;
            string3 = null;
            try {
                String[] stringArray2;
                while (tokenReaderIFC.ready()) {
                    stringArray2 = tokenReaderIFC.readTokens();
                    if (!(stringArray2.length <= 0)) {
                        if (stringArray2[0].equalsIgnoreCase("label")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException("Export: wrong number of arguments for VALUE");
                            }
                            string = stringArray2[1];
                            continue;
                        }
                        if (stringArray2[0].equals("screen")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException("Export: wrong number of arguments for SCREEN");
                            }
                            string3 = stringArray2[1];
                            continue;
                        }
                        if (stringArray2[0].equals("scope")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException("Export: wrong number of arguments for SCOPE");
                            }
                            string2 = stringArray2[1];
                            continue;
                        }
                        tokenReaderIFC.setReReadLastLine();
                        break;
                    }
                }
                exportModel.setLabel(string);
                exportModel.setScreen(string3);
                exportModel.setScope(string2);
            }
            catch (IOException iOException) {
                throw new ParseException("Could not read the next TokenLine!");
            }
            if (!exportModel.areRequiredFieldsSet()) {
                throw new ParseException("EXPORT: invalid number of parameters");
            }
        } else {
            throw new ParseException("Wrong parser used: ExportParser!");
        }
        return exportModel;
    }
}

