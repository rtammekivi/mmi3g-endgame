package de.audi.tghu.hmi.view;

import java.util.Random;

public class SnakeGame {
    public static final int COLUMNS = 22;
    public static final int ROWS = 11;
    private static final int CELLS = COLUMNS * ROWS;
    private static final int START_LENGTH = 4;
    private static final int MAX_TURNS = 2;
    private static final int SLOWEST = 250;
    private static final int FASTEST = 130;
    private static final int[] STEP_X = new int[]{0, 1, 0, -1};
    private static final int[] STEP_Y = new int[]{-1, 0, 1, 0};
    private final int[] body = new int[CELLS];
    private final boolean[] occupied = new boolean[CELLS];
    private final int[] turns = new int[MAX_TURNS];
    private final Random random;
    private int tail;
    private int length;
    private int direction;
    private int turnCount;
    private int food;

    public SnakeGame(Random random) {
        this.random = random;
        this.reset();
    }

    public void reset() {
        for (int i = 0; i < CELLS; ++i) {
            this.occupied[i] = false;
        }
        this.tail = 0;
        this.length = 0;
        this.direction = 1;
        this.turnCount = 0;
        for (int i = 0; i < START_LENGTH; ++i) {
            this.push(ROWS * 3 / 4 * COLUMNS + COLUMNS / 4 + i);
        }
        this.placeFood();
    }

    public void turn(boolean clockwise, int clicks) {
        for (int i = 0; i < clicks && this.turnCount < MAX_TURNS; ++i) {
            this.turns[this.turnCount++] = clockwise ? 1 : 3;
        }
    }

    public boolean step() {
        if (this.turnCount > 0) {
            this.direction = (this.direction + this.turns[0]) % 4;
            --this.turnCount;
            System.arraycopy(this.turns, 1, this.turns, 0, this.turnCount);
        }
        int head = this.getCell(0);
        int x = (head % COLUMNS + STEP_X[this.direction] + COLUMNS) % COLUMNS;
        int y = (head / COLUMNS + STEP_Y[this.direction] + ROWS) % ROWS;
        int next = y * COLUMNS + x;
        boolean eats = next == this.food;
        if (!eats) {
            this.occupied[this.body[this.tail]] = false;
            if (this.occupied[next]) {
                this.occupied[this.body[this.tail]] = true;
                return false;
            }
            this.tail = (this.tail + 1) % CELLS;
            --this.length;
        }
        this.push(next);
        if (eats) {
            this.placeFood();
        }
        return this.food >= 0;
    }

    public int getLength() {
        return this.length;
    }

    public int getCell(int fromHead) {
        return this.body[(this.tail + this.length - 1 - fromHead) % CELLS];
    }

    public int getFood() {
        return this.food;
    }

    public int getScore() {
        return this.length - START_LENGTH;
    }

    public int getDelay() {
        return Math.max(FASTEST, SLOWEST - 5 * this.getScore());
    }

    private void push(int cell) {
        this.body[(this.tail + this.length) % CELLS] = cell;
        ++this.length;
        this.occupied[cell] = true;
    }

    private void placeFood() {
        this.food = -1;
        if (this.length == CELLS) {
            return;
        }
        int free = this.random.nextInt(CELLS - this.length);
        for (int i = 0; i < CELLS; ++i) {
            if (!this.occupied[i] && free-- == 0) {
                this.food = i;
                return;
            }
        }
    }
}
