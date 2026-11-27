/*
 * Decompiled with CFR 0.152.
 */
package de.audi.parser;

import de.audi.commons.tools.TokenReader;
import de.audi.commons.tools.TokenReaderIFC;
import de.audi.parser.EngineeringFileFilter;
import de.audi.parser.LinkInfo;
import de.audi.parser.ParseException;
import de.audi.parser.element.ElementParserIFC;
import de.audi.tghu.development.manager.LogMan;
import de.audi.tghu.development.model.LinkModel;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.model.ScreenModel;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.FilenameFilter;
import java.io.IOException;
import java.io.UnsupportedEncodingException;
import java.util.ArrayList;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Vector;

public class ScreenParser {
    public static final int SCREENID_MAIN = 0;
    private static String BASE_DIR = "/mnt/flash/efs1/engdefs";
    private static final String PROPERTY_KEY_BASE_DIR = "de.audi.tghu.engineering.base_dir";
    private static ScreenParser screenParser = null;
    private ScreenModel currentScreen;
    private Hashtable screenTable;
    private Hashtable screenNames;
    private Hashtable screenLinkingTable;
    private int runningScreenId;
    private TokenReaderIFC reader;
    int x = 0;

    private ScreenParser() {
    }

    public void init(File file) throws ParseException, InterruptedException {
        BASE_DIR = file.getAbsolutePath();
        this.init();
    }

    private void parserLog(String string) {
        LogMan.log((String)("Error in: " + this.reader.getFileName() + " at Line " + this.reader.getCurrentLine() + "\n" + string + "\n"));
    }

    private void parserLog(String string, int n) {
        LogMan.log((String)("Error in: " + this.reader.getFileName() + " at Line " + this.reader.getCurrentLine() + "\nToken = \"" + this.reader.getToken((int)n) + "\"\n" + string + "\n"));
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void init() throws ParseException, InterruptedException {
        synchronized (ScreenParser.screenParser) {
            String string;
            EngineeringFileFilter engineeringFileFilter;
            String[] stringArray;
            this.runningScreenId = 1;
            this.screenTable = new Hashtable((int)200);
            this.screenNames = new Hashtable((int)200);
            this.screenLinkingTable = new Hashtable((int)200);
            string = System.getProperty((String)PROPERTY_KEY_BASE_DIR, (String)BASE_DIR);
            if (!string.endsWith((String)"/")) {
                string = string + "/";
            }
            engineeringFileFilter = new EngineeringFileFilter();
            if ((stringArray = new File((String)string).list((FilenameFilter)engineeringFileFilter)) == null) {
                throw new ParseException((String)("No files found in directory " + string));
            }
            this.start(stringArray, (String)string);
            LogMan.log((String)("\nParser finished -> " + this.screenTable.size() + " screens parsed"));
            ScreenParser.screenParser.notifyAll();
        }
    }

    /*
     * Enabled aggressive block sorting
     * Enabled unnecessary exception pruning
     * Enabled aggressive exception aggregation
     */
    private void start(final String[] array, final String s) throws ParseException {
        for (int i = 0; i < array.length; ++i) {
            final String s2 = array[i];
            LogMan.log(4, "Parse file: " + s2);
            this.reader = null;
            try {
                this.reader = new TokenReader(s + File.separator + s2);
            }
            catch (final FileNotFoundException ex) {
                LogMan.log("File not found: " + s + File.separator + s2);
                continue;
            }
            catch (final UnsupportedEncodingException ex2) {
                LogMan.log("Unsupported Encoding in File: " + s + File.separator + s2);
                continue;
            }
            if (this.reader != null) {
                try {
                    String[] tokens;
                    while (this.reader.ready()) {
                        tokens = this.reader.readTokens();
                        if (tokens.length > 0) {
                            try {
                                final ScreenElementModel tokens2 = this.parseTokens(tokens, this.reader);
                                if (tokens2 != null) {
                                    this.currentScreen.addElement(tokens2);
                                }
                            }
                            catch (final ParseException ex3) {
                                this.parserLog(ex3.getMessage(), ex3.getTokenIndex());
                                break;
                            }
                        }
                    }
                }
                catch (final IOException ex4) {
                    LogMan.log("Could not read line!");
                }
            }
        }
        this.linkScreens();
    }

    private ScreenElementModel parseTokens(String[] stringArray, TokenReaderIFC tokenReaderIFC) throws ParseException {
        String string = stringArray[0].toUpperCase();
        ScreenElementModel screenElementModel = null;
        block: {
            if (stringArray[0].equals((Object)"screen")) {
                String string2;
                String string3;
                if (stringArray.length == 3) {
                    string2 = stringArray[1].toLowerCase();
                    string3 = stringArray[2].toLowerCase();
                    try {
                        if (string2.equals((Object)"main")) {
                            this.currentScreen = new ScreenModel((int)0);
                            this.currentScreen.setScreenName((String)string2);
                            Integer n = new Integer((int)0);
                            this.screenTable.put((Object)n, (Object)this.currentScreen);
                            this.screenNames.put((Object)string2, (Object)n);
                        } else {
                            this.currentScreen = new ScreenModel((int)this.runningScreenId);
                            this.currentScreen.setScreenName((String)string2);
                            Integer n = new Integer((int)this.runningScreenId);
                            this.screenTable.put((Object)n, (Object)this.currentScreen);
                            this.screenNames.put((Object)string2, (Object)n);
                            this.prepareLink((String)string2, (String)string3, (int)this.runningScreenId);
                            ++this.runningScreenId;
                        }
                    }
                    catch (NumberFormatException numberFormatException) {
                        this.parserLog((String)"screen id not a number");
                    }
                } else {
                    this.parserLog((String)"wrong number of arguments for SCREEN");
                }
                break block;
            }
            {
                try {
                    String string4 = "de.audi.parser.element." + string.substring((int)0, (int)1).toUpperCase() + string.substring((int)1).toLowerCase() + "Parser";
                    Class clazz = Class.forName((String)string4);
                    ElementParserIFC elementParserIFC = (ElementParserIFC)clazz.newInstance();
                    screenElementModel = elementParserIFC.parseElement(stringArray, (TokenReaderIFC)tokenReaderIFC);
                }
                catch (ClassNotFoundException classNotFoundException) {
                    this.parserLog((String)("Widget " + string + " not defined!"));
                }
                catch (InstantiationException instantiationException) {
                    this.parserLog((String)("Widget " + string + " cannot be instanciated!"));
                }
                catch (IllegalAccessException illegalAccessException) {
                    this.parserLog((String)("Widget " + string + " cannot be accessed!"));
                }
            }
        }
        return screenElementModel;
    }

    private void prepareLink(String string, String string2, int n) {
        Vector vector = (Vector)this.screenLinkingTable.get((Object)string2);
        if (vector == null) {
            vector = new Vector();
        }
        vector.add((Object)new LinkInfo((String)string, (int)n));
        this.screenLinkingTable.put((Object)string2, (Object)vector);
    }

    private void linkScreens() {
        LinkModel linkModel = null;
        Enumeration enumeration = this.screenLinkingTable.keys();
        String string;
        Vector vector;
        int i;
        while (enumeration.hasMoreElements()) {
            string = (String)enumeration.nextElement();
            vector = (Vector)this.screenLinkingTable.get((Object)string);
            for (i = 0; i < vector.size(); ++i) {
                Integer n = (Integer)this.screenNames.get((Object)string);
                if (n != null) {
                    LinkInfo linkInfo = (LinkInfo)vector.get((int)i);
                    linkModel = new LinkModel();
                    linkModel.setLabel((String)linkInfo.getLinkName());
                    linkModel.setScreenId((int)linkInfo.getLinkId());
                    ScreenModel screenModel = (ScreenModel)this.screenTable.get((Object)n);
                    if (screenModel != null) {
                        screenModel.addElement((ScreenElementModel)linkModel);
                    }
                }
            }
        }
    }

    public ScreenModel getScreen(int n) {
        ScreenModel screenModel = null;
        if (this.screenTable != null) {
            screenModel = (ScreenModel)this.screenTable.get((Object)new Integer((int)n));
        }
        if (screenModel == null) {
            screenModel = new ScreenModel((int)-1);
            screenModel.setScreenName((String)("Screen " + n + " not found!"));
        }
        return screenModel;
    }

    public ScreenModel getScreen(String string) {
        string = string.toLowerCase();
        int n = ((Integer)this.screenNames.get((Object)string)).intValue();
        return this.getScreen((int)n);
    }

    public ArrayList getScreens(String string, ArrayList arrayList) {
        if (string != null) {
            string = string.toLowerCase();
            arrayList.add((Object)this.getScreen((String)string));
            Vector vector = (Vector)this.screenLinkingTable.get((Object)string);
            if (vector != null) {
                for (int i = 0; i < vector.size(); ++i) {
                    LinkInfo linkInfo = (LinkInfo)vector.get((int)i);
                    this.getScreens((String)linkInfo.getLinkName(), (ArrayList)arrayList);
                }
            }
        }
        return arrayList;
    }

    public static ScreenParser getInstance() {
        if (screenParser == null) {
            screenParser = new ScreenParser();
        }
        return screenParser;
    }
}

