/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.renderer;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.parser.ScreenParser;
import de.audi.tghu.development.EngineeringException;
import de.audi.tghu.development.app.Logger;
import de.audi.tghu.development.config.RendererConfigFactory;
import de.audi.tghu.development.config.RendererConfigIFC;
import de.audi.tghu.development.eis.EngineeringInfoService;
import de.audi.tghu.development.manager.LogMan;
import de.audi.tghu.development.manager.ResMan;
import de.audi.tghu.development.model.JobModel;
import de.audi.tghu.development.model.LabelModel;
import de.audi.tghu.development.model.RunnerModel;
import de.audi.tghu.development.model.ScreenElementModel;
import de.audi.tghu.development.model.ScreenModel;
import de.audi.tghu.development.model.SlideShowModel;
import de.audi.tghu.development.model.TableColumnModel;
import de.audi.tghu.development.model.TableModel;
import de.audi.tghu.development.renderer.ConsoleScreen;
import de.audi.tghu.development.renderer.JobScreen;
import de.audi.tghu.development.renderer.LinkListener;
import de.audi.tghu.development.renderer.ScreenInfo;
import de.audi.tghu.development.renderer.ScriptOutputReader;
import de.audi.tghu.development.renderer.SlideShowScreen;
import de.audi.tghu.development.widget.BIOSCtrlWidget;
import de.audi.tghu.development.widget.ButtonWidget;
import de.audi.tghu.development.widget.ChoiceWidget;
import de.audi.tghu.development.widget.CursorWidget;
import de.audi.tghu.development.widget.ExportWidget;
import de.audi.tghu.development.widget.JobWidget;
import de.audi.tghu.development.widget.KeyValueWidget;
import de.audi.tghu.development.widget.LabelWidget;
import de.audi.tghu.development.widget.LinkWidget;
import de.audi.tghu.development.widget.PathWidget;
import de.audi.tghu.development.widget.RunnerWidget;
import de.audi.tghu.development.widget.ScriptWidget;
import de.audi.tghu.development.widget.SlideShowWidget;
import de.audi.tghu.development.widget.SliderWidget;
import de.audi.tghu.development.widget.SpellerWidget;
import de.audi.tghu.development.widget.TableHeadingWidget;
import de.audi.tghu.development.widget.TableRowWidget;
import de.audi.tghu.development.widget.Widget;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.a2dg.SolidPaint;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Graphics;
import fi.hybrid.hwg.TextElement;
import java.io.File;
import java.io.PrintWriter;
import java.io.StringWriter;
import java.io.Writer;
import java.util.ArrayList;
import java.util.Stack;
import java.util.StringTokenizer;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.a2dg.Paint;
import java.util.Observer;

public class ScreenRenderer
extends AbstractWidget {
    public static final String VERSION = "0.8k";
    private static RendererConfigIFC rendererConfig = null;
    private static ScreenRenderer screenRenderer;
    protected static final int SCREENID_STARTUP = -2;
    protected static final int SCREENID_ERROR = -1;
    protected static final int LAYER_DEPTH = 10;
    protected static final int HIGHEST_LAYER = 0;
    protected static final int MENU_LAYER = 0;
    protected static final int TITLE_LAYER = 1;
    protected static final int BORDER_LAYER = 2;
    protected static final int POPUP_LAYER = 3;
    protected static final int ROW_LAYER_START = 4;
    protected static final int FULL_SCREEN_LAYER = 16;
    protected static final int NUM_LAYERS = 17;
    protected static final int ARROW_UP = 0;
    protected static final int ARROW_DOWN = 1;
    protected Widget[] widgets;
    protected Path pathFrame;
    protected Path pDown;
    protected Path pUp;
    protected Path pathPopupFrame;
    protected CursorWidget cursor;
    protected PathWidget[] arrows;
    protected SpellerWidget speller;
    protected Stack screenStack = new Stack();
    protected ScreenInfo currentScreen;
    protected Bitmap bmpMenu;
    protected TextElement teTitle;
    protected int[] rowLayerIdTable;
    protected Object screenInfoMutex = new Object();
    protected int numRows;
    protected SolidPaint pntFrame;
    protected SolidPaint pntBackground;
    protected int clrFrame;
    private LinkListener scriptListener;
    private LinkListener linkListener;
    ScriptOutputReader scriptOutputReader = null;
    private ConsoleScreen consoleScreen = null;
    private JobScreen jobScreen = null;
    private SlideShowScreen slideShowScreen = null;
    Bitmap bitmap = null;

    protected ScreenRenderer() {
        this.scriptListener = new LinkListener(){

            public void linkClicked(int n) {
                if (ScreenRenderer.this.scriptOutputReader == null || !ScreenRenderer.this.scriptOutputReader.isAlive()) {
                    try {
                        ScreenRenderer.this.enterConsoleScreen(true);
                    }
                    catch (Exception exception) {
                        exception.printStackTrace();
                    }
                } else {
                    try {
                        ScreenRenderer.this.enterConsoleScreen(false);
                    }
                    catch (Exception exception) {
                        exception.printStackTrace();
                    }
                }
            }
        };
        this.linkListener = new LinkListener(){

            public void linkClicked(int n) {
                try {
                    ScreenRenderer.this.enterScreen(n);
                }
                catch (Exception exception) {
                    exception.printStackTrace();
                }
            }
        };
        this.composites = new Composite[17];
        this.compositeDirty = new boolean[17];
    }

    public static synchronized ScreenRenderer getInstance() {
        if (screenRenderer == null) {
            screenRenderer = new ScreenRenderer();
        }
        return screenRenderer;
    }

    public void initialize() throws Exception {
        rendererConfig = RendererConfigFactory.getRendererConfig(ResMan.getInstance().getTerminal());
        if (this.pathFrame == null) {
            this.pathFrame = ResMan.getInstance().newPath(0, 10, 10, true);
            this.pathFrame.appendRoundedRectangle(rendererConfig.getMENU_FRAME_LEFT(), rendererConfig.getMENU_FRAME_TOP(), rendererConfig.getMENU_FRAME_WIDTH(), rendererConfig.getMENU_FRAME_HEIGHT(), 10.0f, 10.0f);
            this.pathFrame.appendLine(rendererConfig.getMENU_FRAME_LEFT(), rendererConfig.getMENU_FRAME_TITLE(), rendererConfig.getMENU_FRAME_LEFT() + rendererConfig.getMENU_FRAME_WIDTH(), rendererConfig.getMENU_FRAME_TITLE());
        }
        this.cursor = new CursorWidget(2, rendererConfig, 0);
        this.speller = new SpellerWidget(3, rendererConfig, 0);
        SolidPaint solidPaint = rendererConfig.getPntLightGreen();
        this.arrows = new PathWidget[2];
        if (this.pUp == null) {
            this.pUp = ResMan.getInstance().newPath(0, 6, 6, true);
            this.pUp.appendPolygon(new float[]{0.0f, rendererConfig.getSCROLL_ARROW_HEIGHT(), rendererConfig.getSCROLL_ARROW_WIDTH() / 2, 0.0f, rendererConfig.getSCROLL_ARROW_WIDTH(), rendererConfig.getSCROLL_ARROW_HEIGHT()}, true);
        }
        this.arrows[0] = new PathWidget(2, this.pUp, solidPaint, solidPaint, 1, rendererConfig, 0);
        this.arrows[0].setPos(rendererConfig.getSCROLL_ARROW_X(), rendererConfig.getSCROLL_ARROW_UP_Y());
        if (this.pDown == null) {
            this.pDown = ResMan.getInstance().newPath(0, 6, 6, true);
            this.pDown.appendPolygon(new float[]{0.0f, 0.0f, rendererConfig.getSCROLL_ARROW_WIDTH() / 2, rendererConfig.getSCROLL_ARROW_HEIGHT(), rendererConfig.getSCROLL_ARROW_WIDTH(), 0.0f}, true);
        }
        this.arrows[1] = new PathWidget(2, this.pDown, solidPaint, solidPaint, 1, rendererConfig, 0);
        this.arrows[1].setPos(rendererConfig.getSCROLL_ARROW_X(), rendererConfig.getSCROLL_ARROW_DOWN_Y());
        this.pntFrame = rendererConfig.getPntLightGreen();
        this.pntBackground = rendererConfig.getPntDarkGray();
        this.clrFrame = rendererConfig.getCOLOR_LIGHT_GREEN();
        this.rowLayerIdTable = new int[rendererConfig.getROWS_PER_SCREEN()];
        if (this.pathPopupFrame == null) {
            this.pathPopupFrame = ResMan.getInstance().newPath(0, 10, 10, true);
            this.pathPopupFrame.appendRoundedRectangle(rendererConfig.getPOPUP_FRAME_LEFT(), rendererConfig.getPOPUP_FRAME_TOP(), rendererConfig.getPOPUP_FRAME_WIDTH(), rendererConfig.getPOPUP_FRAME_HEIGHT(), 10.0f, 10.0f);
            this.pathPopupFrame.appendLine(rendererConfig.getPOPUP_FRAME_LEFT(), rendererConfig.getPOPUP_FRAME_TITLE(), rendererConfig.getPOPUP_FRAME_LEFT() + rendererConfig.getPOPUP_FRAME_WIDTH(), rendererConfig.getPOPUP_FRAME_TITLE());
        }
        this.numRows = 0;
        this.currentScreen = null;
        this.screenStack.clear();
        this.enterScreen(0);
    }

    private void changeScreen(ScreenModel screenModel) {
        int n2;
        if (this.scriptOutputReader != null) {
            this.scriptOutputReader.unregisterObserver(this.consoleScreen);
        }
        if (this.widgets != null) {
            for (n2 = 0; n2 < this.widgets.length; ++n2) {
                if (this.widgets[n2] != null) {
                    this.widgets[n2].cleanup(ResMan.getInstance().getTerminal());
                    this.widgets[n2] = null;
                }
            }
        }
        n2 = screenModel.getNumElements();
        ArrayList arrayList = new ArrayList(n2);
        int n3 = 4;
        int n;
        for (n = 0; n < n2; ++n) {
            ScreenElementModel screenElementModel = screenModel.getElement(n);
            switch (screenElementModel.getModelType()) {
                case 0: {
                    arrayList.add(new ButtonWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 7: {
                    arrayList.add(new ScriptWidget(screenElementModel, n3, this.scriptListener, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 1: {
                    arrayList.add(new ChoiceWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 3: {
                    arrayList.add(new KeyValueWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 2: {
                    arrayList.add(new SliderWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 4: {
                    arrayList.add(new LinkWidget(screenElementModel, n3, this.linkListener, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 5: {
                    arrayList.add(new LabelWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 8: {
                    arrayList.add(new BIOSCtrlWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 9: {
                    arrayList.add(new ExportWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 10: {
                    arrayList.add(new JobWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 12: {
                    arrayList.add(new SlideShowWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 11: {
                    arrayList.add(new RunnerWidget(screenElementModel, n3, rendererConfig, this.currentScreen.screenId));
                    break;
                }
                case 6: {
                    arrayList.add(new LabelWidget(screenElementModel, n3++, rendererConfig, this.currentScreen.screenId));
                    TableModel tableModel = (TableModel)screenElementModel;
                    if (tableModel.getOrientation() == 0) {
                        arrayList.add(new TableHeadingWidget(screenElementModel, n3++, rendererConfig, this.currentScreen.screenId));
                        for (int i = 0; i < tableModel.getMaxRows(); ++i) {
                            arrayList.add(new TableRowWidget(tableModel, i, n3 + i, rendererConfig, this.currentScreen.screenId));
                        }
                        n3 += tableModel.getMaxRows() - 1;
                        break;
                    }
                    TableColumnModel[] tableColumnModelArray = tableModel.getColumns();
                    int i;
                    TableRowWidget tableRowWidget;
                    for (i = 0; i < tableColumnModelArray.length; ++i) {
                        tableRowWidget = new TableRowWidget(tableModel, i, n3 + i, rendererConfig, this.currentScreen.screenId);
                        arrayList.add(tableRowWidget);
                    }
                    break;
                }
                default: {
                    LogMan.log("Model-Type unknown!");
                }
            }
            ++n3;
        }
        this.numRows = arrayList.size();
        this.widgets = (Widget[])(Object)arrayList.toArray(new Widget[this.numRows]);
        this.cursor.setPosition(this.currentScreen.cursorPos);
        this.highlightRow(this.currentScreen.currentRow);
        this.updateScrollArrows();
        this.setCompositeDirty(1);
        this.setCompositeDirty(2);
        for (n = 0; n < rendererConfig.getROWS_PER_SCREEN(); ++n) {
            int n4 = this.currentScreen.windowStart + n;
            if (n4 > this.numRows - 1) {
                n4 = -1;
            }
            this.rowLayerIdTable[n] = n4;
            this.setCompositeDirty(4 + n);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void enterConsoleScreen(boolean bl) throws Exception {
        this.consoleScreen = ConsoleScreen.getInstance(this);
        this.consoleScreen.initialize();
        synchronized (this.screenInfoMutex) {
            this.changeScreen(this.consoleScreen.getScreenModel());
        }
        File file = null;
        if (System.getProperty("os.name").indexOf("QNX") != -1) {
            file = new File("/scripts/script.fifo");
        }
        else {
            file = new File("C:/output.txt");
        }
        if (this.scriptOutputReader == null || !this.scriptOutputReader.isAlive()) {
            this.scriptOutputReader = ScriptOutputReader.getInstance(file, this.consoleScreen.getBufferSize());
            this.scriptOutputReader.registerObserver(this.consoleScreen);
            this.scriptOutputReader.start();
        } else {
            this.scriptOutputReader.registerObserver(this.consoleScreen);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void enterJobScreen(JobModel jobModel, RunnerModel[] runnerModelArray) throws Exception {
        this.jobScreen = JobScreen.getInstance(this);
        this.jobScreen.initialize(jobModel, runnerModelArray);
        synchronized (this.screenInfoMutex) {
            ScreenModel screenModel = this.jobScreen.getScreenModel();
            try {
                screenModel.enter();
            }
            catch (Exception exception) {
                this.createErrorScreen("on enterScreen", exception);
            }
            this.changeScreen(screenModel);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void enterSlideShowScreen(SlideShowModel slideShowModel) throws Exception {
        this.slideShowScreen = SlideShowScreen.getInstance(this);
        this.slideShowScreen.initialize();
        synchronized (this.screenInfoMutex) {
            ScreenModel screenModel = this.slideShowScreen.getScreenModel();
            try {
                screenModel.enter();
            }
            catch (EngineeringException engineeringException) {
                this.createErrorScreen("on enterScreen", engineeringException);
            }
            this.changeScreen(screenModel);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void createErrorScreen(final String label, final Throwable t) {
        String string = null;
        if (t != null) {
            t.printStackTrace();
            final StringWriter stringWriter = new StringWriter();
            final PrintWriter printWriter = new PrintWriter(stringWriter);
            t.printStackTrace(printWriter);
            printWriter.close();
            string = stringWriter.toString();
        }
        final ScreenModel screenModel = new ScreenModel(-1);
        screenModel.setScreenName("Error in ScreenRenderer");
        final LabelModel labelModel = new LabelModel();
        if (label != null) {
            labelModel.setLabel(label);
        }
        else {
            labelModel.setLabel("no message available");
        }
        screenModel.addElement(labelModel);
        if (string != null) {
            final StringTokenizer stringTokenizer = new StringTokenizer(string, "\n");
            for (int n = 0; stringTokenizer.hasMoreTokens() && n < 11; ++n) {
                final LabelModel labelModel2 = new LabelModel();
                final String trim = stringTokenizer.nextToken().trim();
                labelModel2.setLabel(trim);
                screenModel.addElement(labelModel2);
            }
        }
        final int n2 = (this.screenStack.size() == 0) ? 0 : ((ScreenInfo)this.screenStack.peek()).screenId;
        if (n2 == screenModel.getScreenId()) {
            return;
        }
        if (this.currentScreen != null) {
            try {
                this.currentScreen.model.leave();
            }
            catch (final Exception ex) {
                LogMan.log("cannot show error screen", ex);
                LogMan.log("error to be shown: " + label, t);
            }
            this.screenStack.push(this.currentScreen);
        }
        synchronized (this.screenInfoMutex) {
            try {
                screenModel.enter();
            }
            catch (final Exception ex2) {
                LogMan.log("cannot show error screen", ex2);
                LogMan.log("error to be shown: " + label, t);
            }
            this.currentScreen = new ScreenInfo(screenModel);
            this.changeScreen(screenModel);
        }
        this.setCompositesDirty(true);
        this.triggerRepaint();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void enterScreen(int n) throws Exception {
        ScreenModel screenModel = ScreenParser.getInstance().getScreen(n);
        if (screenModel != null) {
            if (this.currentScreen != null) {
                this.currentScreen.model.leave();
                this.screenStack.push(this.currentScreen);
            }
            synchronized (this.screenInfoMutex) {
                try {
                    screenModel.enter();
                    this.currentScreen = new ScreenInfo(screenModel);
                    this.changeScreen(screenModel);
                }
                catch (EngineeringException engineeringException) {
                    this.createErrorScreen("on enterScreen", engineeringException);
                }
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void leaveScreen() throws Exception {
        if (this.screenStack.isEmpty()) {
            return;
        }
        ScreenInfo screenInfo = (ScreenInfo)this.screenStack.pop();
        ScreenModel screenModel = ScreenParser.getInstance().getScreen(screenInfo.screenId);
        if (screenModel != null) {
            synchronized (this.screenInfoMutex) {
                this.currentScreen.model.leave();
                this.currentScreen = screenInfo;
                try {
                    screenModel.enter();
                    this.changeScreen(screenModel);
                }
                catch (EngineeringException engineeringException) {
                    this.createErrorScreen("on leaveScreen", engineeringException);
                }
            }
        }
    }

    protected String getScreenPath() {
        String string = "";
        Object[] objectArray = this.screenStack.toArray();
        for (int i = 0; i < objectArray.length; ++i) {
            string = string + ((ScreenInfo)objectArray[i]).screenName + "/";
        }
        string = string + this.currentScreen.screenName;
        return string;
    }

    private void updateScrollArrows() {
        this.arrows[0].setVisible(this.currentScreen.windowStart > 0);
        this.arrows[1].setVisible(this.currentScreen.windowStart + rendererConfig.getROWS_PER_SCREEN() < this.numRows);
    }

    private void highlightRow(int n) {
        int n2;
        if (this.widgets.length == 0) {
            return;
        }
        for (n2 = 0; n2 < n; ++n2) {
            this.widgets[n2].setSelected(false);
        }
        this.widgets[n].setSelected(true);
        for (n2 = n + 1; n2 < this.widgets.length; ++n2) {
            this.widgets[n2].setSelected(false);
        }
    }

    public void moveCursor(int n) {
        int n3 = this.currentScreen.currentRow;
        int n4 = this.currentScreen.windowStart;
        this.currentScreen.currentRow += n;
        this.currentScreen.currentRow = this.currentScreen.currentRow >= 0 ? (this.currentScreen.currentRow < this.numRows ? this.currentScreen.currentRow : this.numRows - 1) : 0;
        if (this.currentScreen.currentRow == n3) {
            return;
        }
        int n6 = this.currentScreen.currentRow / rendererConfig.getROWS_PER_SCREEN() * rendererConfig.getROWS_PER_SCREEN();
        if (n6 != this.currentScreen.windowStart) {
            for (int n2 = 0; n2 < rendererConfig.getROWS_PER_SCREEN(); ++n2) {
                int n7 = n6 + n2;
                if (n7 > this.numRows - 1) {
                    n7 = -1;
                }
                this.rowLayerIdTable[n2] = n7;
                this.setCompositeDirty(4 + n2);
            }
        }
        int n2 = this.currentScreen.currentRow - n6;
        this.currentScreen.windowStart = n6;
        this.currentScreen.cursorPos = n2;
        this.cursor.setPosition(this.currentScreen.cursorPos);
        this.updateScrollArrows();
        this.highlightRow(this.currentScreen.currentRow);
        this.setCompositeDirty(4 + n3 - n4);
        this.setCompositeDirty(4 + this.currentScreen.currentRow - this.currentScreen.windowStart);
        this.setCompositeDirty(2);
    }

    protected void renderMenu(HWGManager hWGManager, Graphics graphics, Graphics2D graphics2D) {
        if (this.bmpMenu == null) {
            ResMan resMan;
            if (rendererConfig == null) {
                LogMan.log("Something is gone wrong!");
            }
            if ((resMan = ResMan.getInstance()) != null) {
                if (this.currentScreen == null) {
                    ScreenModel screenModel = ScreenParser.getInstance().getScreen(0);
                    if (screenModel == null) {
                        LogMan.log("shit happens often");
                    }
                    this.currentScreen = new ScreenInfo(screenModel);
                }
                this.bmpMenu = resMan.newBitmap(this.currentScreen.screenId, rendererConfig.getLAYERDEF_MENU_WIDTH(), rendererConfig.getLAYERDEF_MENU_HEIGHT(), true);
            } else {
                LogMan.log("Resource Manager not available!");
            }
            graphics2D.bindTarget(this.bmpMenu);
            graphics2D.clear(rendererConfig.getCOLOR_TRANSPARENT());
            graphics2D.getTransform().setIdentity();
            graphics2D.setStroke(this.pntFrame);
            graphics2D.setFill(this.pntBackground);
            graphics2D.setStrokeWidth(2.0f);
            graphics2D.fillAndStrokePath(this.pathFrame);
            graphics2D.releaseTarget();
        }
        this.composites[0].clearDrawables();
        this.composites[0].addDrawable(this.bmpMenu, 10);
    }

    protected void renderTitle(HWGManager hWGManager, Graphics graphics, Graphics2D graphics2D) {
        String string = "EM";
        String string2 = this.getScreenPath();
        if (string2.length() > 0) {
            string = string + " (0.8k) - " + string2 + "(" + this.currentScreen.screenId + ">" + ResMan.getInstance().getSizeHWG() + ":" + ResMan.getInstance().getSizeA2DG() + ":" + ResMan.getInstance().getSizeComposites() + ")";
        }
        if (this.teTitle == null) {
            this.teTitle = ResMan.getInstance().newTextElement(this.currentScreen.screenId, rendererConfig.getFont(), string, true);
            this.teTitle.setColor(this.clrFrame);
            this.teTitle.setPosition(0, 23);
        } else {
            this.teTitle.setString(string);
        }
        this.composites[1].clearDrawables();
        this.composites[1].addDrawable(this.teTitle, 9);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        super.connected(hmiTerminalImpl, abstractScreenFactory, b);
        final ScreenParser instance = ScreenParser.getInstance();
        synchronized (instance) {
            try {
                instance.wait(2000L);
                synchronized (ScreenRenderer.screenRenderer) {
                    try {
                        this.initialize();
                    }
                    catch (final Exception ex) {
                        ex.printStackTrace();
                    }
                    this.setBounds(0, 0, ScreenRenderer.rendererConfig.getLAYERDEF_MENU_WIDTH(), ScreenRenderer.rendererConfig.getLAYERDEF_MENU_HEIGHT());
                    this.setCompositesDirty(true);
                    ScreenRenderer.screenRenderer.notifyAll();
                }
                instance.notifyAll();
            }
            catch (final InterruptedException ex2) {
                ex2.printStackTrace();
            }
        }
    }

    public void disconnecting() {
        LogMan.log("Disconnecting Engineering Menu -> SlideShowScreen.destroyBitmap()");
        SlideShowScreen.getInstance(this).destroyBitmap();
        this.cleanupFullScreen();
        if (this.widgets != null) {
            for (int i = 0; i < this.widgets.length; ++i) {
                if (this.widgets[i] != null) {
                    this.widgets[i].cleanup(ResMan.getInstance().getTerminal());
                    this.widgets[i] = null;
                }
            }
        }
        this.cursor.cleanup(ResMan.getInstance().getTerminal());
        this.speller.cleanup(ResMan.getInstance().getTerminal());
        this.freeComposites();
        ResMan.getInstance().finalCleanUp();
        this.bmpMenu = null;
        this.teTitle = null;
        this.pathFrame = null;
        this.pUp = null;
        this.pDown = null;
        EngineeringInfoService.getInstance().clearAllListeners();
    }

    protected void createFatalError(RedrawContext redrawContext, Throwable throwable) {
        throwable.printStackTrace();
        Logger.getInstance().hmi.log(1000, throwable.toString());
        try {
            Graphics graphics = ResMan.getInstance().getHWG();
            Graphics2D graphics2D = ResMan.getInstance().getG2D();
            graphics.clear(rendererConfig.getCOLOR_DARK_GRAY());
            Composite composite = graphics.createComposite(rendererConfig.getLAYERDEF_MENU_WIDTH(), rendererConfig.getLAYERDEF_MENU_HEIGHT());
            String string = "Fatal error in renderer: " + throwable.toString();
            String string2 = throwable.getMessage();
            int n = rendererConfig.getLAYERDEF_CONTENT_LEFT();
            int n2 = rendererConfig.getLAYERDEF_CONTENT_TOP();
            LabelWidget labelWidget = new LabelWidget(null, 0, rendererConfig, this.currentScreen.screenId);
            labelWidget.setLabel(string);
            labelWidget.setPos(n, n2);
            labelWidget.render(graphics, graphics2D, composite);
            n2 += rendererConfig.getLINE_HEIGHT();
            StringTokenizer stringTokenizer;
            if (string2 != null) {
                stringTokenizer = new StringTokenizer(string2, "\n");
                while (stringTokenizer.hasMoreTokens()) {
                    labelWidget = new LabelWidget(null, 0, rendererConfig, this.currentScreen.screenId);
                    labelWidget.setLabel(stringTokenizer.nextToken());
                    labelWidget.setPos(n, n2);
                    labelWidget.render(graphics, graphics2D, composite);
                    n2 += rendererConfig.getLINE_HEIGHT();
                }
            } else {
                labelWidget = new LabelWidget(null, 0, rendererConfig, this.currentScreen.screenId);
                labelWidget.setLabel("no message");
                labelWidget.setPos(n, n2);
                labelWidget.render(graphics, graphics2D, composite);
            }
            HWGManager.getInstance(ResMan.getInstance().getTerminal().getTerminalID()).addDrawable(composite, 0);
        }
        catch (Throwable throwable2) {
            Logger.getInstance().hmi.log(1000, "Failed to create fatal error screen!");
        }
    }

    public void showFullScreen(boolean bl) {
        if (bl) {
            this.composites[16].setOpacity(1.0f);
        } else {
            this.composites[16].setOpacity(0.0f);
        }
    }

    public Composite getFullScreen() {
        if (this.composites[16] == null) {
            HWGManager hWGManager = ResMan.getInstance().getHWGManager();
            Graphics2D graphics2D = ResMan.getInstance().getG2D();
            int n = rendererConfig.getLAYERDEF_MENU_WIDTH();
            int n2 = rendererConfig.getLAYERDEF_MENU_HEIGHT();
            int n3 = rendererConfig.getLAYERDEF_MENU_LEFT();
            int n4 = rendererConfig.getLAYERDEF_MENU_TOP();
            Composite composite = hWGManager.getComposite(n, n2);
            this.bitmap = hWGManager.getBitmap(1, n, n2);
            graphics2D.bindTarget(this.bitmap);
            graphics2D.clear(rendererConfig.getCOLOR_BLACK());
            graphics2D.releaseTarget();
            this.bitmap.setPosition(0, 0);
            composite.addDrawable(this.bitmap, 1);
            composite.setPosition(n3, n4);
            composite.setOpacity(0.0f);
            hWGManager.addDrawable(composite, 0);
            this.composites[16] = composite;
            this.setCompositeDirty(16);
        }
        return this.composites[16];
    }

    private void cleanupFullScreen() {
        if (this.composites[16] != null && this.bitmap != null) {
            this.composites[16].removeDrawable(this.bitmap);
            ResMan.getInstance().getHWG().destroyDrawable(this.bitmap);
            this.bitmap = null;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void render(RedrawContext redrawContext) {
        Graphics graphics = ResMan.getInstance().getHWG();
        HWGManager hWGManager = ResMan.getInstance().getHWGManager();
        Graphics2D graphics2D = ResMan.getInstance().getG2D();
        try {
            if (this.composites[0] == null) {
                this.composites[0] = hWGManager.getComposite(rendererConfig.getLAYERDEF_MENU_WIDTH(), rendererConfig.getLAYERDEF_MENU_HEIGHT());
                this.composites[0].setPosition(rendererConfig.getLAYERDEF_MENU_LEFT(), rendererConfig.getLAYERDEF_MENU_TOP());
                hWGManager.addDrawable(this.composites[0], 10);
                this.setCompositeDirty(0);
            }
            if (this.composites[1] == null) {
                this.composites[1] = hWGManager.getComposite(rendererConfig.getLAYERDEF_TITLE_WIDTH(), rendererConfig.getLAYERDEF_TITLE_HEIGHT());
                this.composites[1].setPosition(rendererConfig.getLAYERDEF_TITLE_LEFT(), rendererConfig.getLAYERDEF_TITLE_TOP());
                hWGManager.addDrawable(this.composites[1], 10);
                this.setCompositeDirty(1);
            }
            if (this.composites[2] == null) {
                this.composites[2] = hWGManager.getComposite(rendererConfig.getLAYERDEF_BORDER_WIDTH(), rendererConfig.getLAYERDEF_BORDER_HEIGHT());
                this.composites[2].setPosition(rendererConfig.getLAYERDEF_BORDER_LEFT(), rendererConfig.getLAYERDEF_BORDER_TOP());
                hWGManager.addDrawable(this.composites[2], 10);
                this.setCompositeDirty(2);
            }
            if (this.composites[16] == null) {
                this.composites[16] = this.getFullScreen();
            }
            synchronized (this.screenInfoMutex) {
                if (this.compositeDirty[0]) {
                    this.renderMenu(hWGManager, graphics, graphics2D);
                }
                if (this.compositeDirty[1]) {
                    this.renderTitle(hWGManager, graphics, graphics2D);
                }
                if (this.compositeDirty[2]) {
                    this.composites[2].clearDrawables();
                    this.cursor.render(graphics, graphics2D, this.composites[2]);
                    this.arrows[0].render(graphics, graphics2D, this.composites[2]);
                    this.arrows[1].render(graphics, graphics2D, this.composites[2]);
                }
                int n = 0;
                int n2 = rendererConfig.getROWS_PER_SCREEN();
                for (int i = 0; i < n2; ++i) {
                    int n3 = 4 + i;
                    int n4 = this.rowLayerIdTable[i];
                    if (this.composites[n3] == null) {
                        int n5 = rendererConfig.getLAYERDEF_CONTENT_WIDTH();
                        int n6 = rendererConfig.getLINE_HEIGHT();
                        int n7 = rendererConfig.getLAYERDEF_CONTENT_LEFT();
                        int n8 = rendererConfig.getLAYERDEF_CONTENT_TOP() + n;
                        this.composites[n3] = hWGManager.getComposite(n5, n6);
                        this.composites[n3].setPosition(n7, n8);
                        ResMan.getInstance().getHWGManager().addDrawable(this.composites[n3], 9);
                    }
                    if (this.compositeDirty[n3]) {
                        this.composites[n3].clearDrawables();
                        if (n4 != -1) {
                            Widget widget = this.widgets[n4];
                            widget.setPos(0, 0);
                            widget.render(graphics, graphics2D, this.composites[n3]);
                        }
                    }
                    n += rendererConfig.getLINE_HEIGHT();
                }
            }
        }
        catch (Throwable throwable) {
            this.createFatalError(redrawContext, throwable);
        }
    }

    public void keyPressed(final KeyEvent keyEvent) {
        LogMan.log(9, "KeyEvent in ScreenRenderer: " + keyEvent.getKeyCode());
        LogMan.log(9, "CurrentScreen: " + this.currentScreen.screenId);
        int n = 0;
        try {
            if (this.currentScreen.model.getScreenId() == 8999 && keyEvent.getKeyCode() != 15) {
                final SlideShowScreen instance = SlideShowScreen.getInstance(this);
                instance.keyPressed(keyEvent);
                n = 1;
            }
            Widget widget;
            if (this.widgets != null && this.currentScreen.currentRow < this.widgets.length && (widget = this.widgets[this.currentScreen.currentRow]).processKey(keyEvent.getKeyCode())) {
                this.setCompositeDirty(4 + this.currentScreen.currentRow - this.currentScreen.windowStart);
                n = 1;
            }
            if (n == 0) {
                switch (keyEvent.getKeyCode()) {
                    case 15: {
                        this.setCompositeDirty(2);
                        this.leaveScreen();
                        break;
                    }
                }
                n = 1;
            }
        }
        catch (final Throwable t) {
            this.createErrorScreen("on keyEvent", t);
            return;
        }
        if (n != 0) {
            keyEvent.consume();
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.currentScreen.model.getScreenId() == 8999 && wheelButtonEvent.getKeyCode() != 15) {
            SlideShowScreen slideShowScreen = SlideShowScreen.getInstance(this);
            slideShowScreen.keyTurned(wheelButtonEvent);
            return;
        }
        int n = wheelButtonEvent.getDirection();
        int n2 = wheelButtonEvent.getClickCount();
        if (n == 1) {
            n2 = -n2;
        }
        boolean bl = false;
        Widget widget;
        if (this.widgets != null && this.currentScreen.currentRow <= this.widgets.length && (widget = this.widgets[this.currentScreen.currentRow]).processEncoder(wheelButtonEvent.getKeyCode(), n2)) {
            this.setCompositeDirty(4 + this.currentScreen.currentRow - this.currentScreen.windowStart);
            bl = true;
        }
        if (!bl) {
            switch (wheelButtonEvent.getKeyCode()) {
                case 17: {
                    this.moveCursor(-n2);
                    bl = true;
                }
            }
        }
        if (bl) {
            wheelButtonEvent.consume();
        }
    }

    public void invalidateLayer(int n) {
        if (n == -1) {
            this.setCompositesDirty(true);
        } else {
            this.setCompositeDirty(n);
        }
    }

    public void triggerRepaint() {
        super.triggerRepaint();
    }

    public HMITerminalImpl getTerminal() {
        return ResMan.getInstance().getTerminal();
    }
}

