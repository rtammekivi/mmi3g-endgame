/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser.element;

import de.audi.commons.tools.TokenReaderIFC;
import de.audi.parser.ParseException;
import de.audi.parser.element.AbstractElementParser;
import de.audi.parser.element.ElementParserIFC;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.model.TableColumnModel;
import de.audi.tghu.development.model.TableModel;
import java.io.IOException;
import java.util.ArrayList;

public class NumericlistParser
extends AbstractElementParser
implements ElementParserIFC {
    public ScreenElementModel parseElement(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        TableModel tableModel = null;
        TableColumnModel tableColumnModel = null;
        ArrayList arrayList = null;
        int n = 0;
        if (stringArray[0].toLowerCase().equals((Object)"numericlist")) {
            tableModel = new TableModel();
            try {
                String[] stringArray2;
                while (tokenReaderIFC.ready()) {
                    stringArray2 = tokenReaderIFC.readTokens();
                    if (!(stringArray2.length <= 0)) {
                        if (stringArray2[0].toLowerCase().equals((Object)"content")) {
                            int n2;
                            long l;
                            if (stringArray2.length != 4) {
                                throw new ParseException((String)"NUMERICLIST: wrong number of arguments for content");
                            }
                            try {
                                n2 = Integer.decode((String)stringArray2[2]).intValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"NUMERICLIST: NAMESPACE not a number", (int)2);
                            }
                            try {
                                l = Long.decode((String)stringArray2[3]).longValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"NUMERICLIST: KEY not a number", (int)3);
                            }
                            tableModel.setKeyValue((int)this.getDataSource((String)stringArray2[1]), (int)n2, (long)l);
                            tableModel.setMaxRows((int)1);
                            tableModel.setOrientation((int)1);
                            continue;
                        }
                        if (stringArray2[0].toLowerCase().equals((Object)"label")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"NUMERICLIST: wrong number of arguments for LABEL");
                            }
                            tableModel.setLabel((String)stringArray2[1]);
                            continue;
                        }
                        if (stringArray2[0].toLowerCase().equals((Object)"poll")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"NUMERICLIST: wrong number of arguments for POLL");
                            }
                            try {
                                tableModel.setRefreshInterval((int)Integer.decode((String)stringArray2[1]).intValue());
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"NUMERICLIST: POLL not a number", (int)1);
                            }
                        }
                        if (stringArray2[0].toLowerCase().equals((Object)"row")) {
                            if (arrayList == null) {
                                arrayList = new ArrayList();
                            }
                            tableColumnModel = new TableColumnModel();
                            if (stringArray2.length == 2) {
                                tableColumnModel.setLabel((String)stringArray2[1]);
                                arrayList.add((Object)tableColumnModel);
                                ++n;
                                continue;
                            }
                            if (stringArray2.length == 4) {
                                double d;
                                tableColumnModel.setLabel((String)stringArray2[1]);
                                try {
                                    d = Double.parseDouble((String)stringArray2[2]);
                                }
                                catch (NumberFormatException numberFormatException) {
                                    throw new ParseException((String)("NUMERICLIST: FACTOR param not a number in row: " + n), (int)2);
                                }
                                tableColumnModel.setFormat((double)d, (String)stringArray2[3]);
                                arrayList.add((Object)tableColumnModel);
                                ++n;
                                continue;
                            }
                            throw new ParseException((String)"NUMERICLIST: wrong number of arguments for content");
                        }
                        tokenReaderIFC.setReReadLastLine();
                        break;
                    }
                }
            }
            catch (IOException iOException) {
                throw new ParseException((String)"Could not read the next TokenLine!");
            }
            if (arrayList != null && arrayList.size() > 0) {
                int n3 = arrayList.size();
                TableColumnModel[] tableColumnModelArray = new TableColumnModel[n3];
                for (int i = 0; i < n3; ++i) {
                    tableColumnModelArray[i] = (TableColumnModel)arrayList.get((int)i);
                }
                arrayList = null;
                tableModel.setColumns(tableColumnModelArray);
                tableModel.setTLVCoding((boolean)false);
            } else {
                throw new ParseException((String)"required for NUMERIC LIST: at least 1 row");
            }
            if (!tableModel.areRequiredFieldsSet()) {
                throw new ParseException((String)"NUMERICLIST: invalid number of parameters");
            }
        } else {
            throw new ParseException((String)"Wrong parser used: NumericlistParser!");
        }
        return tableModel;
    }
}

