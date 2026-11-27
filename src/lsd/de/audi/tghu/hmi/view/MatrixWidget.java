/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.RedrawContext;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Drawable;

public class MatrixWidget
extends AbstractWidget {
    public static final int FORMAT_FULL = 0;
    public static final int FORMAT_SUB = 1;
    private static final int CHARACTER_GAP_SMALL_X = 40;
    private static final int CHARACTER_GAP_SMALL_Y = 50;
    private static final int COMPOSITE_STANDARD = 0;
    private static final int COMPOSITE_ARROW_UP = 1;
    private static final int COMPOSITE_ARROW_DOWN = 2;
    public static final int BITMAP_ARROW_UP = 0;
    public static final int BITMAP_ARROW_DOWN = 1;
    private int focusedRow = 0;
    private int focusedCol = 0;
    private int focusedPosition = 0;
    private int rows = 1;
    private int cols = 1;
    private int format = 1;
    private char[][] matrixContent = null;
    private int matrixFirstChar = 0;
    private int matrixLastChar = 0;
    private char[] content = null;
    private int contentLength = 0;
    private TextElement[][] textElement = null;
    private boolean hasFocus = false;
    private int currentCharacterGapX = 40;
    private int currentCharacterGapY = 50;
    protected boolean arrowDown;
    protected boolean arrowUp;
    private int[] renderParameters = new int[]{420, 170, 100, 100, 4, 7, 150, 130, 300, 300, 5, 8, 0, 5, 0, 260};

    public MatrixWidget() {
    }

    public MatrixWidget(int n, int n2, int n3, int n4) {
        this();
        this.setBounds(n, n2, n3, n4);
    }

    protected int getCompositeCount() {
        return 3;
    }

    public void setRenderParameters(int[] nArray) {
    }

    public void setFormat(int n, int n2, int n3) {
        if (n > 0 && n2 > 0) {
            this.rows = n;
            this.cols = n2;
            if (this.matrixContent == null || this.matrixContent.length < n || this.matrixContent[0].length < n2) {
                this.matrixContent = new char[n][n2];
                this.textElement = new TextElement[n][n2];
            }
            this.format = n3;
            switch (n3) {
                case 1: {
                    this.currentCharacterGapX = 40;
                    this.currentCharacterGapY = 50;
                    this.x = this.renderParameters[0];
                    this.y = this.renderParameters[1];
                    break;
                }
                case 0: {
                    this.currentCharacterGapX = 40;
                    this.currentCharacterGapY = 50;
                    this.x = this.renderParameters[6];
                    this.y = this.renderParameters[7];
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "MatrixWidget#setFormat unsupported format: %1", (long)n3);
                }
            }
            this.setCompositeDirty(0);
            this.updateScrollArrows();
        } else {
            AbstractWidget.logChannel.log(10000, "MatrixWidget#setFormat values out of range rows: %1 columns: %2", (long)n, (long)n2);
        }
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        if (this.matrixContent == null || this.rows != this.matrixContent.length || this.cols != this.matrixContent[0].length) {
            this.matrixContent = new char[this.rows][this.cols];
            this.textElement = new TextElement[this.rows][this.cols];
        }
        this.setCompositesDirty(true);
    }

    public void disconnecting() {
        this.propagateDisconnecting();
        this.freeComposites();
    }

    public void setContent(String string) {
        this.setContent(string.toCharArray(), string.length());
    }

    public void setContent(char[] cArray, int n) {
        this.content = cArray;
        this.contentLength = n;
        this.fillMatrix(0);
        this.recalculateFocusedRowCol();
    }

    private void fillMatrix(int n) {
        this.matrixFirstChar = this.matrixLastChar = n;
        for (int i = 0; i < this.rows; ++i) {
            for (int j = 0; j < this.cols && this.matrixLastChar < this.contentLength; ++j) {
                this.matrixContent[i][j] = this.content[this.matrixLastChar++];
            }
            if (this.matrixLastChar >= this.contentLength) break;
        }
        this.updateScrollArrows();
        this.setInvalid(true);
    }

    private void recalculateFocusedRowCol() {
        int n = this.focusedPosition - this.matrixFirstChar;
        this.focusedRow = n / this.cols;
        this.focusedCol = n % this.cols;
    }

    public void resetFocus() {
        if (this.hasFocus) {
            this.focusedRow = this.focusedCol = this.focusedPosition = 0;
            this.hasFocus = false;
            this.setInvalid(true);
        }
    }

    public void render(RedrawContext redrawContext) {
        if (this.matrixContent == null || this.matrixContent.length == 0) {
            AbstractWidget.logChannel.log(10000, "MatrixWidget#render there's no content to render content null or length of content is 0 - content: %1", (Object)this.matrixContent);
            return;
        }
        HWGManager hWGManager = this.terminal.getHWGManager();
        if (this.composites[0] == null) {
            this.composites[0] = hWGManager.getComposite(this.width, this.height);
            hWGManager.addDrawable(this.composites[0], 60);
            this.composites[0].setOpacity(this.opacity);
        }
        this.composites[0].clearDrawables();
        this.composites[0].setPosition(this.x, this.y);
        int n = 0;
        int n2 = this.currentCharacterGapY;
        int n3 = this.matrixFirstChar;
        for (int i = 0; i < this.rows; ++i) {
            for (int j = 0; j < this.cols; ++j) {
                if (!(n3++ >= this.matrixLastChar)) {
                    if (this.textElement[i][j] == null) {
                        this.textElement[i][j] = hWGManager.getTextElement(redrawContext.getCurrentFont(), "", redrawContext.getColor(this.getCurrentVisState(i, j)));
                    }
                    TextElement textElement = this.textElement[i][j];
                    textElement.setColor(redrawContext.getColor(this.getCurrentVisState(i, j)));
                    textElement.setString(this.matrixContent[i], j, 1);
                    textElement.setPosition(n, n2);
                    this.composites[0].addDrawable(textElement, 10);
                    n += this.currentCharacterGapX;
                }
            }
            n = 0;
            n2 += this.currentCharacterGapY;
        }
        this.renderArrowUp();
        this.renderArrowDown();
    }

    private void renderArrowUp() {
        if (this.composites[1] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[1] = hWGManager.getComposite(50, 50);
            this.composites[1].addDrawable(this.getBitmap(0), 0);
        }
        if (this.arrowUp) {
            this.composites[0].addDrawable(this.composites[1], 58);
            this.composites[1].setOpacity(this.opacity);
            this.composites[1].setPosition(this.renderParameters[12], this.renderParameters[13]);
        }
    }

    private void renderArrowDown() {
        if (this.composites[2] == null) {
            HWGManager hWGManager = this.terminal.getHWGManager();
            this.composites[2] = hWGManager.getComposite(50, 50);
            this.composites[2].addDrawable(this.getBitmap(1), 0);
        }
        if (this.arrowDown) {
            this.composites[0].addDrawable(this.composites[2], 58);
            this.composites[2].setOpacity(this.opacity);
            this.composites[2].setPosition(this.renderParameters[14], this.renderParameters[15]);
        }
    }

    private int getCurrentVisState(final int n, final int n2) {
        int n3 = 2;
        if ((super.widgetState & 0x4) != 0x0 && (super.widgetState & 0x20) != 0x0) {
            if (this.hasFocus && this.focusedCol == n2 && this.focusedRow == n) {
                n3 = 3;
            }
            else {
                n3 = 1;
            }
        }
        return n3;
    }

    public char getCurrentCharacter() {
        return this.matrixContent[this.focusedRow][this.focusedCol];
    }

    public char getCharacter(int n, int n2) {
        return this.matrixContent[n][n2];
    }

    public void keyPressed(KeyEvent keyEvent) {
    }

    public void keyReleased(KeyEvent keyEvent, int n) {
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.format == 0) {
            int n = wheelButtonEvent.getDirection();
            int n2 = wheelButtonEvent.getClickCount();
            switch (n) {
                case 0: {
                    wheelButtonEvent.consume();
                    this.setFocusedPosition(this.focusedPosition + n2);
                    break;
                }
                case 1: {
                    wheelButtonEvent.consume();
                    this.setFocusedPosition(this.focusedPosition - n2);
                    break;
                }
                default: {
                    AbstractWidget.logChannel.log(10000, "MatrixWidget#keyTurned unknown direction in wheel button event: %1 ", (long)wheelButtonEvent.getDirection());
                }
            }
            this.setInvalid(true);
        } else {
            super.keyTurned(wheelButtonEvent);
        }
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        AbstractWidget.logChannelEvent.log(10000000, "MatrixWidget#keyMoved joystick event received - evt: %1 direction: %2", (Object)joystickEvent, (long)joystickEvent.getDirection());
        super.keyMoved(joystickEvent);
        if (!joystickEvent.isConsumed()) {
            switch (joystickEvent.getDirection()) {
                case 2: {
                    if (this.focusedRow > 0) {
                        joystickEvent.consume();
                        this.setFocusedPosition(this.focusedPosition - this.cols);
                        break;
                    }
                    if (!(this.format != 0 || !this.pageFlipUp())) {
                        joystickEvent.consume();
                        this.setFocusedPosition(this.focusedPosition - this.cols);
                    }
                    break;
                }
                case 4: {
                    if (!(this.format == 1 && this.focusedRow == this.rows - 1 && this.focusedCol == this.cols - 1)) {
                        joystickEvent.consume();
                        this.setFocusedPosition(this.getFocusedContentIndex() + 1);
                    }
                    break;
                }
                case 6: {
                    if (this.format == 0) {
                        joystickEvent.consume();
                        if (this.matrixLastChar < this.contentLength) {
                            this.setFocusedPosition(this.getFocusedContentIndex() + this.cols);
                            break;
                        }
                        if (this.getFocusedContentIndex() + this.cols >= this.contentLength) {
                            joystickEvent.consume();
                            break;
                        }
                        this.setFocusedPosition(this.getFocusedContentIndex() + this.cols);
                        break;
                    }
                    if (this.matrixLastChar < this.contentLength) {
                        if (this.getFocusedContentIndex() + this.cols < this.contentLength - 1) {
                            joystickEvent.consume();
                            this.setFocusedPosition(this.getFocusedContentIndex() + this.cols);
                        }
                        break;
                    }
                    joystickEvent.consume();
                    if (!(this.getFocusedContentIndex() + this.cols >= this.contentLength)) {
                        this.setFocusedPosition(this.getFocusedContentIndex() + this.cols);
                    }
                    break;
                }
                case 8: {
                    joystickEvent.consume();
                    this.setFocusedPosition(this.getFocusedContentIndex() - 1);
                    break;
                }
                case 0: {
                    AbstractWidget.logChannelEvent.log(10000000, "MatrixWidget#keyMoved key joystick idle ignored");
                    break;
                }
                default: {
                    AbstractWidget.logChannelEvent.log(10000000, "MatrixWidget#keyMoved key event in direction: %1 is not supported", (long)joystickEvent.getDirection());
                }
            }
            this.setInvalid(true);
        }
    }

    private int getFocusedContentIndex() {
        return this.matrixFirstChar + this.focusedRow * this.cols + this.focusedCol;
    }

    private void setFocusedPosition(int n) {
        this.focusedPosition = this.keepPositionToFocusValid(n);
        if (this.focusedPosition < this.matrixFirstChar) {
            this.pageFlipUp();
        } else if (this.arrowDown && this.focusedPosition > this.matrixLastChar - 1) {
            this.pageFlipDown();
        }
        this.recalculateFocusedRowCol();
    }

    private int keepPositionToFocusValid(int n) {
        if (n < 0) {
            n = 0;
        } else if (n > this.contentLength - 1) {
            n = this.contentLength - 1;
        }
        return n;
    }

    private boolean pageFlipUp() {
        if (this.matrixFirstChar > 0) {
            int n = this.matrixFirstChar - this.rows * this.cols;
            if (n < 0) {
                n = 0;
            }
            this.fillMatrix(n);
            return true;
        }
        return false;
    }

    private boolean pageFlipDown() {
        if (this.matrixLastChar < this.contentLength) {
            int n = this.matrixFirstChar + this.rows * this.cols;
            if (n > this.contentLength) {
                n = this.matrixFirstChar;
                return false;
            }
            this.fillMatrix(n);
            return true;
        }
        return false;
    }

    public void setFocused(boolean bl) {
        this.hasFocus = bl;
        this.setInvalid(true);
    }

    public void setVisible(boolean bl) {
        if (this.isVisible() != bl) {
            super.setVisible(bl);
            if (this.parent != null) {
                if (this.parent.isInstance(2)) {
                } else if (this.composites[0] != null) {
                    this.composites[0].clearDrawables();
                }
            }
        }
    }

    private void updateScrollArrows() {
        if (this.format == 0) {
            if (this.matrixFirstChar > 0) {
                this.arrowUp = true;
                this.setCompositeDirty(1);
            } else {
                this.arrowUp = false;
                if (this.composites[1] != null) {
                    this.composites[0].removeDrawable(this.composites[1]);
                }
            }
            if (this.matrixLastChar < this.contentLength - 1) {
                this.arrowDown = true;
                this.setCompositeDirty(2);
            } else {
                this.arrowDown = false;
                if (this.composites[2] != null) {
                    this.composites[0].removeDrawable(this.composites[2]);
                }
            }
        } else {
            if (this.arrowUp && this.composites[1] != null) {
                this.composites[0].removeDrawable(this.composites[1]);
                this.arrowUp = false;
            }
            if (this.arrowDown && this.composites[2] != null) {
                this.composites[0].removeDrawable(this.composites[2]);
                this.arrowDown = false;
            }
        }
    }
}

