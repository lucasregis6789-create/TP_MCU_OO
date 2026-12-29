import java.awt.Image;
import java.util.concurrent.ConcurrentHashMap;
import javax.swing.ImageIcon;

class Entity extends Observable {
    private static final ConcurrentHashMap<String, Image> ORIGINALS = new ConcurrentHashMap<String, Image>();
    private static final ConcurrentHashMap<String, ImageIcon> ICONS = new ConcurrentHashMap<String, ImageIcon>();

    int x, y;
    ImageIcon image;
    Image originalImage;
    volatile boolean alive = true;
    private int hitMarginX = 0;
    private int hitMarginY = 0;
    private volatile int lives = 1;

    public Entity(String imgPath, int x, int y, int width) {
        this.x = x;
        this.y = y;
        alive = true;
        originalImage = ORIGINALS.computeIfAbsent(imgPath,
                p -> new ImageIcon(Entity.class.getResource(p)).getImage());
        image = ICONS.computeIfAbsent(imgPath + "@" + width,
                k -> new ImageIcon(originalImage.getScaledInstance(width, -1, Image.SCALE_SMOOTH)));
    }

    public ImageIcon getimage() { return image; }
    public Image getOriginalImage() { return originalImage; }
    public int getX() { return x; }
    public int getY() { return y; }
    public void setX(int x) { this.x = x; }
    public void setY(int y) { this.y = y; }
    public int sizeX() { return image.getIconWidth(); }
    public int sizeY() { return image.getIconHeight(); }
    public boolean isalive() { return alive; }

    public int getLives() { return lives; }
    public void setLives(int lives) { this.lives = lives; }

    public void hit() {
        lives--;
        if (lives <= 0) kill();
        else notifyObserver();
    }

    public void setHitMargin(int marginX, int marginY) {
        this.hitMarginX = marginX;
        this.hitMarginY = marginY;
    }

    public void kill() {
        alive = false;
        notifyObserver();
    }

    public void move(int shiftX, int shiftY) {
        x += shiftX;
        y += shiftY;
        notifyObserver();
    }

    public boolean collides(final Entity e) {
        int xm1 = getX() + hitMarginX;
        int ym1 = getY() + hitMarginY;
        int xp1 = getX() + sizeX() - hitMarginX;
        int yp1 = getY() + sizeY() - hitMarginY;

        int xm2 = e.getX() + e.hitMarginX;
        int ym2 = e.getY() + e.hitMarginY;
        int xp2 = e.getX() + e.sizeX() - e.hitMarginX;
        int yp2 = e.getY() + e.sizeY() - e.hitMarginY;

        return !(xm2 >= xp1 || xm1 >= xp2 || ym2 >= yp1 || ym1 >= yp2);
    }
}