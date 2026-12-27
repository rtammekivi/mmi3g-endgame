package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.a2dg.Path;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import java.util.ArrayList;
import java.util.Random;

public class SnakeWidget
extends AbstractWidget
implements TimerListener,
SpeedThresholdListener {
    private static final int PAGE = 0;
    private static final int READY = 1;
    private static final int RUNNING = 2;
    private static final int PAUSED = 3;
    private static final int DYING = 4;
    private static final int OVER = 5;
    private static final int FIELD = 0;
    private static final int FOOD = 1;
    private static final int CURSOR = 2;
    private static final int KEY_BACK = 15;
    private static final int KEY_PUSH = 17;
    private static final int PUSHES = 5;
    private static final long PUSH_TIME = 3000L;
    private static final long IDLE_TIME = 250L;
    private static final long FADE_TIME = 120L;
    private static final int FADE_STEPS = 4;
    private static final int HEAD_COLOR = 255;
    private static final int BODY_COLOR = 200;
    private static final int DEAD_COLOR = 96;
    private static int best;
    private final SnakeGame game = new SnakeGame(new Random());
    private final int cell;
    private final AbstractWidget[] page;
    private final LabelWidget title;
    private final String pageTitle;
    private final LabelWidget score;
    private final LabelWidget record;
    private final LabelWidget message;
    private final LabelWidget[] menu;
    private final ArrayList cells = new ArrayList();
    private final TimerSyncer syncer = new TimerSyncer(this);
    private Bitmap food;
    private Bitmap cursorOuter;
    private Bitmap cursorInner;
    private Timer timer;
    private volatile boolean moving;
    private int state = PAGE;
    private int pushes;
    private int fade;
    private int foodFade;
    private int selected;

    public SnakeWidget(int x, int y, int cell, int row, AbstractWidget[] page, LabelWidget title, LabelWidget score, LabelWidget record) {
        this.setBounds(x, y, SnakeGame.COLUMNS * cell, SnakeGame.ROWS * cell);
        this.depth = 100;
        this.cell = cell;
        this.page = page;
        this.title = title;
        this.pageTitle = title.text;
        this.score = score;
        this.record = record;
        int middle = y + this.height / 2;
        this.message = new LabelWidget(x, middle - row / 2, this.width, row);
        this.message.setAlignment(2, 5);
        this.message.setHighlighted(true);
        this.menu = new LabelWidget[]{new LabelWidget(x + this.width * 2 / 5, middle - row, this.width / 2, row), new LabelWidget(x + this.width * 2 / 5, middle, this.width / 2, row)};
        this.menu[0].setText("New game");
        this.menu[1].setText("Back");
        for (int i = 0; i < this.menu.length; ++i) {
            this.menu[i].setAlignment(1, 5);
            this.add(this.menu[i]);
        }
        this.record.setEnabled(false);
        this.score.setHighlighted(true);
        this.add(this.message);
        this.add(this.score);
        this.add(this.record);
        this.message.setText("");
        this.score.setText("");
        this.record.setText("");
        this.updateLabels();
    }

    protected int getCompositeCount() {
        return 3;
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        this.initConnect(hMITerminalImpl, abstractScreenFactory);
        this.propagateConnected(hMITerminalImpl, abstractScreenFactory, bl);
        this.pushes = 0;
        this.moving = false;
        SysApp.getInstance().registerCallback(this, 1);
        this.setState(this.state);
    }

    public void disconnecting() {
        SysApp.getInstance().unregisterCallback(this);
        this.stopTimer();
        if (this.state == RUNNING) {
            this.state = PAUSED;
        } else if (this.state == DYING) {
            this.state = OVER;
        }
        this.propagateDisconnecting();
        this.freeComposites();
        this.freeBitmaps();
    }

    public void exceedsUpperThreshold() {
        this.moving = true;
    }

    public void belowLowerThreshold() {
        this.moving = false;
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (keyEvent.isConsumed()) {
            return;
        }
        int code = keyEvent.getKeyCode();
        if (code == KEY_PUSH) {
            keyEvent.consume();
            this.pushed();
        } else if (code == KEY_BACK && this.state != PAGE) {
            keyEvent.consume();
            this.setState(PAGE);
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (wheelButtonEvent.isConsumed() || this.state == PAGE) {
            return;
        }
        wheelButtonEvent.consume();
        boolean clockwise = wheelButtonEvent.getDirection() == WheelButtonEvent.RIGHTTURN;
        if (this.state == RUNNING) {
            this.game.turn(clockwise, wheelButtonEvent.getClickCount());
        } else if (this.state == OVER) {
            this.selected = clockwise ? 0 : 1;
            this.updateLabels();
            this.setCompositeDirty(CURSOR);
        }
    }

    public void fireTimer(Timer timer) {
        if (timer != this.timer) {
            return;
        }
        switch (this.state) {
            case PAGE: {
                this.pushes = 0;
                this.stopTimer();
                this.dimPage();
                break;
            }
            case RUNNING: {
                if (this.moving) {
                    this.setState(PAUSED);
                    break;
                }
                this.advance();
                break;
            }
            case DYING: {
                if (++this.fade >= FADE_STEPS) {
                    this.setState(OVER);
                    break;
                }
                this.startTimer(FADE_TIME);
                this.setCompositeDirty(FIELD);
                break;
            }
            default: {
                this.startTimer(IDLE_TIME);
                if (!this.updateMessage()) {
                    return;
                }
            }
        }
        if (!this.terminal.getAnimationController().isAnimationRunning()) {
            this.triggerRepaint();
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void render(RedrawContext redrawContext) {
        if (this.compositeDirty[FIELD]) {
            this.renderField(redrawContext);
        }
        if (this.compositeDirty[FOOD]) {
            this.renderFood(redrawContext);
        }
        if (this.compositeDirty[CURSOR]) {
            this.renderCursor(redrawContext);
        }
    }

    private void pushed() {
        switch (this.state) {
            case PAGE: {
                if (++this.pushes == 1) {
                    this.startTimer(PUSH_TIME);
                }
                if (this.pushes < PUSHES) {
                    this.dimPage();
                    break;
                }
                this.game.reset();
                this.setState(READY);
                break;
            }
            case READY: 
            case PAUSED: {
                if (!this.moving) {
                    this.setState(RUNNING);
                }
                break;
            }
            case RUNNING: {
                this.setState(PAUSED);
                break;
            }
            case OVER: {
                if (this.selected != 0) {
                    this.setState(PAGE);
                    break;
                }
                this.game.reset();
                this.setState(this.moving ? READY : RUNNING);
            }
        }
    }

    private void advance() {
        int food = this.game.getFood();
        if (!this.game.step()) {
            best = Math.max(best, this.game.getScore());
            this.setState(DYING);
            return;
        }
        if (this.game.getFood() != food) {
            this.foodFade = 0;
            best = Math.max(best, this.game.getScore());
            this.updateLabels();
        }
        if (this.foodFade < FADE_STEPS) {
            ++this.foodFade;
            this.setCompositeDirty(FOOD);
        }
        this.setCompositeDirty(FIELD);
        this.startTimer(this.game.getDelay());
    }

    private void setState(int state) {
        this.state = state;
        this.stopTimer();
        this.fade = 0;
        this.selected = 0;
        this.foodFade = FADE_STEPS;
        if (state == PAGE) {
            this.pushes = 0;
        } else if (state != OVER) {
            this.startTimer(state == RUNNING ? (long)this.game.getDelay() : state == DYING ? FADE_TIME : IDLE_TIME);
        }
        for (int i = 0; i < this.page.length; ++i) {
            this.page[i].setVisible(state == PAGE);
        }
        this.dimPage();
        this.title.setText(state == PAGE ? this.pageTitle : "Snake");
        this.title.setCompositeDirty(0);
        this.updateLabels();
        this.updateMessage();
        this.setCompositesDirty(true);
    }

    private void dimPage() {
        this.page[0].setOpacity(this.pushes < 3 ? 1.0f : this.pushes == 3 ? 0.7f : 0.4f);
    }

    private void updateLabels() {
        boolean playing = this.state != PAGE;
        this.score.setText(Integer.toString(this.game.getScore()));
        this.score.setVisible(playing);
        this.record.setText("Best " + best);
        this.record.setVisible(playing);
        for (int i = 0; i < this.menu.length; ++i) {
            this.menu[i].setHighlighted(i == this.selected);
            this.menu[i].setVisible(this.state == OVER);
        }
    }

    private boolean updateMessage() {
        String string = "";
        if (this.state == READY || this.state == PAUSED) {
            string = this.moving ? "Only available when stationary" : this.state == READY ? "Press the knob to start" : "Paused";
        }
        if (string.equals(this.message.text)) {
            return false;
        }
        this.message.setText(string);
        this.message.setCompositeDirty(0);
        return true;
    }

    private void startTimer(long delay) {
        this.stopTimer();
        this.timer = new Timer(delay, true, this.syncer);
        this.timer.start();
    }

    private void stopTimer() {
        if (this.timer != null) {
            Timer timer = this.timer;
            this.timer = null;
            timer.cancel();
        }
    }

    private Composite getComposite(RedrawContext redrawContext, int n, int depth) {
        if (this.composites[n] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[n] = hWGManager.getComposite(this.width, this.height);
            hWGManager.addDrawable(this.composites[n], depth, redrawContext.getCompositeID());
        }
        this.composites[n].setPosition(this.x, this.y);
        this.composites[n].clearDrawables();
        return this.composites[n];
    }

    private void renderField(RedrawContext redrawContext) {
        Composite composite = this.getComposite(redrawContext, FIELD, this.depth);
        if (this.state == PAGE) {
            return;
        }
        int fade = this.state == OVER ? FADE_STEPS : this.fade;
        for (int i = 0; i < this.game.getLength(); ++i) {
            if (i == this.cells.size()) {
                this.cells.add(this.createCell());
            }
            int color = i == 0 ? HEAD_COLOR : BODY_COLOR;
            color += (DEAD_COLOR - color) * fade / FADE_STEPS;
            Bitmap bitmap = (Bitmap)this.cells.get(i);
            bitmap.setModulateColor(this.dim(color << 16 | color << 8 | color));
            this.place(bitmap, this.game.getCell(i));
            composite.addDrawable(bitmap, 0);
        }
    }

    private void renderFood(RedrawContext redrawContext) {
        Composite composite = this.getComposite(redrawContext, FOOD, this.depth - 1);
        if (this.state != RUNNING && this.state != PAUSED && this.state != READY) {
            return;
        }
        if (this.food == null) {
            this.food = this.createDisc(this.cell, (float)this.cell * 0.75f);
        }
        composite.setOpacity((float)this.foodFade / (float)FADE_STEPS);
        this.food.setModulateColor(this.dim(redrawContext.getColor(1)));
        this.place(this.food, this.game.getFood());
        composite.addDrawable(this.food, 0);
    }

    private void renderCursor(RedrawContext redrawContext) {
        Composite composite = this.getComposite(redrawContext, CURSOR, 50);
        if (this.state != OVER) {
            return;
        }
        if (this.cursorOuter == null) {
            this.cursorOuter = this.createDisc(this.cell, (float)this.cell * 0.85f);
            this.cursorInner = this.createDisc(this.cell, (float)this.cell * 0.5f);
        }
        LabelWidget labelWidget = this.menu[this.selected];
        int x = labelWidget.x - this.x - this.cell * 3 / 2;
        int y = labelWidget.y - this.y + (labelWidget.height - this.cell) / 2;
        this.cursorOuter.setModulateColor(redrawContext.getColor(1));
        this.cursorOuter.setPosition(x, y);
        this.cursorInner.setPosition(x, y);
        composite.addDrawable(this.cursorOuter, 1);
        composite.addDrawable(this.cursorInner, 0);
    }

    private int dim(int color) {
        int level = this.state == RUNNING || this.state == DYING ? 100 : this.state == OVER ? 50 : 40;
        int red = (color >> 16 & 0xFF) * level / 100;
        int green = (color >> 8 & 0xFF) * level / 100;
        int blue = (color & 0xFF) * level / 100;
        return 0xFF000000 | red << 16 | green << 8 | blue;
    }

    private void place(Bitmap bitmap, int n) {
        bitmap.setPosition(n % SnakeGame.COLUMNS * this.cell, n / SnakeGame.COLUMNS * this.cell);
    }

    private Bitmap createCell() {
        float inset = (float)this.cell / 16.0f;
        float size = (float)this.cell - 2.0f * inset;
        Path path = new Path(16, 64);
        path.appendRoundedRectangle(inset, inset, size, size, (float)this.cell / 5.0f, (float)this.cell / 5.0f);
        return this.draw(path, this.cell);
    }

    private Bitmap createDisc(int size, float diameter) {
        Path path = new Path(16, 64);
        path.appendEllipse((float)size / 2.0f, (float)size / 2.0f, diameter, diameter);
        return this.draw(path, size);
    }

    private Bitmap draw(Path path, int size) {
        Bitmap bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(Bitmap.ALPHA, size, size);
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(0);
        graphics2D.setFill(RedrawContext.whitePaint);
        graphics2D.fillPath(path);
        graphics2D.releaseTarget();
        path.dispose();
        return bitmap;
    }

    private void freeBitmaps() {
        for (int i = 0; i < this.cells.size(); ++i) {
            this.free((Bitmap)this.cells.get(i));
        }
        this.cells.clear();
        this.free(this.food);
        this.free(this.cursorOuter);
        this.free(this.cursorInner);
        this.food = null;
        this.cursorOuter = null;
        this.cursorInner = null;
    }

    private void free(Bitmap bitmap) {
        if (bitmap != null) {
            this.terminal.getHWGManager().getGraphicsHWG().destroyDrawable(bitmap);
        }
    }
}
