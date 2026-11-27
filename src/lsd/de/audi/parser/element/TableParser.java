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

public class TableParser
extends AbstractElementParser
implements ElementParserIFC {
    private static final int EXPECT_QUOTE_OPEN = 0;
    private static final int EXPECT_LABEL = 1;
    private static final int EXPECT_TYPE = 2;
    private static final int EXPECT_WIDTH = 3;
    private static final int EXPECT_FACTOR = 4;
    private static final int EXPECT_FORMAT = 5;
    private static final int EXPECT_QUOTE_CLOSE = 6;

    public ScreenElementModel parseElement(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        TableModel tableModel = null;
        if (stringArray[0].toLowerCase().equals((Object)"table")) {
            tableModel = new TableModel();
            try {
                String[] stringArray2;
                while (tokenReaderIFC.ready()) {
                    stringArray2 = tokenReaderIFC.readTokens();
                    if (!(stringArray2.length <= 0)) {
                        if (stringArray2[0].toLowerCase().equals((Object)"content")) {
                            if (stringArray2.length != 4) {
                                throw new ParseException((String)"TABLE: wrong number of arguments for content");
                            }
                            int n = 0;
                            long l = 0L;
                            try {
                                n = Integer.decode((String)stringArray2[2]).intValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"TABLE: NAMESPACE not a number", (int)2);
                            }
                            try {
                                l = Long.decode((String)stringArray2[3]).longValue();
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"TABLE: KEY not a number", (int)3);
                            }
                            tableModel.setKeyValue((int)this.getDataSource((String)stringArray2[1]), (int)n, (long)l);
                            continue;
                        }
                        if (stringArray2[0].toLowerCase().equals((Object)"label")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"TABLE: wrong number of arguments for LABEL");
                            }
                            tableModel.setLabel((String)stringArray2[1]);
                            continue;
                        }
                        if (stringArray2[0].toLowerCase().equals((Object)"poll")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"TABLE: wrong number of arguments for POLL");
                            }
                            try {
                                tableModel.setRefreshInterval((int)Integer.decode((String)stringArray2[1]).intValue());
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"TABLE: POLL not a number");
                            }
                        }
                        if (stringArray2[0].toLowerCase().equals((Object)"maxrows")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"TABLE: wrong number of arguments for MAXROWS");
                            }
                            try {
                                tableModel.setMaxRows((int)Integer.decode((String)stringArray2[1]).intValue());
                                continue;
                            }
                            catch (NumberFormatException numberFormatException) {
                                throw new ParseException((String)"TABLE: MAXROWS not a number");
                            }
                        }
                        if (stringArray2[0].toLowerCase().equals((Object)"orientation")) {
                            if (stringArray2.length != 2) {
                                throw new ParseException((String)"TABLE: wrong number of arguments for ORIENTATION");
                            }
                            if (stringArray2[1].toLowerCase().equals((Object)"horizontal")) {
                                tableModel.setOrientation((int)0);
                                continue;
                            }
                            if (stringArray2[1].toLowerCase().equals((Object)"vertical")) {
                                tableModel.setOrientation((int)1);
                                continue;
                            }
                            throw new ParseException((String)"TABLE: wrong value for key ORIENTATION", (int)1);
                        }
                        if (stringArray2[0].equals((Object)"columns")) {
                            TableColumnModel[] tableColumnModelArray = this.parseColumnDefs(stringArray2);
                            if (tableColumnModelArray != null) {
                                tableModel.setColumns(tableColumnModelArray);
                            }
                            continue;
                        }
                        tokenReaderIFC.setReReadLastLine();
                        break;
                    }
                }
            }
            catch (IOException iOException) {
                throw new ParseException((String)"Could not read the next TokenLine!");
            }
            if (!tableModel.areRequiredFieldsSet()) {
                throw new ParseException((String)"TABLE: invalid number of parameters");
            }
            if (!tableModel.maxrowsAreOK()) {
                throw new ParseException((String)"element TABLE contains illegal MAXROW");
            }
            tableModel.setTLVCoding((boolean)true);
        } else {
            throw new ParseException((String)"Wrong parser used: TableParser!");
        }
        return tableModel;
    }

    private TableColumnModel[] parseColumnDefs(String[] stringArray) throws ParseException {
        ArrayList arrayList = new ArrayList();
        TableColumnModel tableColumnModel = null;
        int n2 = 0;
        int n3 = 0;
        int n4;
        double d = 1.0;
        if (stringArray.length < 3) {
            throw new ParseException((String)"TABLE: not enough arguments for ORIENTATION");
        }
        int n;
        for (n = 1; n < stringArray.length; ++n) {
            if (n2 == 0) {
                ++n3;
                if (stringArray[n].equals((Object)"(")) {
                    n2 = 1;
                    continue;
                }
                throw new ParseException((String)("TABLE: no open bracket/space in col def #" + n3), (int)n);
            }
            if (n2 == 1) {
                tableColumnModel = new TableColumnModel();
                tableColumnModel.setLabel((String)stringArray[n]);
                n2 = 2;
                continue;
            }
            if (n2 == 2) {
                if (tableColumnModel == null) {
                    throw new ParseException((String)("TABLE: internal parse error in EXPECT TYPE in column definition #" + n3), (int)n);
                }
                if (stringArray[n].equals((Object)"String")) {
                    tableColumnModel.setDatatype((int)3);
                    n2 = 3;
                    continue;
                }
                if (stringArray[n].equals((Object)"int")) {
                    tableColumnModel.setDatatype((int)0);
                    n2 = 3;
                    continue;
                }
                throw new ParseException((String)("TABLE: wrong type in column definition #" + n3), (int)n);
            }
            if (n2 == 3) {
                if (tableColumnModel == null) {
                    throw new ParseException((String)("TABLE: internal parse error in EXPECT WIDTH in column definition #" + n3), (int)n);
                }
                n2 = 4;
                try {
                    n4 = Integer.parseInt((String)stringArray[n]);
                }
                catch (NumberFormatException numberFormatException) {
                    throw new ParseException((String)("TABLE: width not a number in column definition #" + n3), (int)n);
                }
                tableColumnModel.setWidth((int)n4);
                continue;
            }
            if (n2 == 4) {
                if (tableColumnModel == null) {
                    throw new ParseException((String)("TABLE: internal parse error in EXPECT FACTOR in column definition #" + n3), (int)n);
                }
                if (!stringArray[n].equals((Object)")")) {
                    try {
                        d = Double.parseDouble((String)stringArray[n]);
                    }
                    catch (NumberFormatException numberFormatException) {
                        throw new ParseException((String)("TABLE: no number/factor in col def #" + n3), (int)n);
                    }
                    if (tableColumnModel.getDatatype() == 3) {
                        throw new ParseException((String)("TABLE: factor/format not allowed with STRING col def #" + n3), (int)n);
                    }
                    n2 = 5;
                    continue;
                }
                if (stringArray[n].equals((Object)")")) {
                    n2 = 0;
                    arrayList.add((Object)tableColumnModel);
                    continue;
                }
                throw new ParseException((String)("TABLE: no closed bracket/space in col def #" + n3), (int)n);
            }
            if (n2 == 5) {
                if (tableColumnModel == null) {
                    throw new ParseException((String)("TABLE: internal parse error in EXPECT FORMAT in column definition #" + n3), (int)n);
                }
                if (!stringArray[n].equals((Object)")")) {
                    tableColumnModel.setFormat((double)d, (String)stringArray[n]);
                    n2 = 6;
                    continue;
                }
                if (stringArray[n].equals((Object)")")) {
                    throw new ParseException((String)("TABLE: format string missing in column definition #" + n3), (int)n);
                }
                throw new ParseException((String)("TABLE: no closed bracket/space in col def #" + n3), (int)n);
            }
            if (n2 == 6) {
                if (stringArray[n].equals((Object)")")) {
                    n2 = 0;
                    arrayList.add((Object)tableColumnModel);
                    continue;
                }
                throw new ParseException((String)("TABLE: no closed bracket/space in col def #" + n3), (int)n);
            }
            throw new ParseException((String)"TABLE: internal parse error: wrong internal state");
        }
        n = arrayList.size();
        if (n > 0) {
            TableColumnModel[] tableColumnModelArray = new TableColumnModel[n];
            for (int i = 0; i < n; ++i) {
                tableColumnModelArray[i] = (TableColumnModel)arrayList.get((int)i);
            }
            return tableColumnModelArray;
        }
        return null;
    }
}

