// Sprite.java
public class Sprite extends Entity {
    private int maxPositionX;

    public Sprite(String imgPath, int x, int y, int maxPositionX) {
        this(imgPath, x, y, maxPositionX, 35);
    }
    public Sprite(String imgPath, int x, int y, int maxPositionX, int width) {
        super(imgPath, x, y, width);
        this.maxPositionX = maxPositionX;
        setHitMargin(sizeX() / 5, sizeY() / 5);
    }

    public void moveRight() {
        if (getX() + sizeX() + 10 <= maxPositionX) move(10, 0);
    }

    public void moveLeft() {
        if (getX() - 10 >= 0) move(-10, 0);
    }
}

