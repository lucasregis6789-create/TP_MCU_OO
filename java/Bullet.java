public class Bullet extends Entity implements Runnable {
    private int maxPositionY;
    private int speed;
    private Game game;

    public Bullet(int speed, String imgPath, int x, int y, int maxPositionY, Game game) {
        super(imgPath, x, y, 35);
        this.speed = speed;
        this.maxPositionY = maxPositionY;
        this.game = game;
        setHitMargin(sizeX() / 4, sizeY() / 4);
    }

    public int getSpeed() { return speed; }

    @Override
    public void move(int shiftX, int shiftY) {
        int newY = getY() + shiftY;
        if (newY < 0 || newY > maxPositionY) {
            kill();                       // le missile sort de la zone
        } else {
            super.move(shiftX, shiftY);
        }
    }

    @Override
    public void run() {
        while (isalive() && game.isAlive()) {
            try {
                Thread.sleep(game.delay(10));
                if (!game.isPause()) move(0, speed);
            } catch (InterruptedException e) {}
        }
    }
}