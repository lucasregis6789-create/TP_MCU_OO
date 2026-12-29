public class Car extends Entity {
    int speed;

    public Car(String imgPath, int x, int y, int width, int speed) {
        super(imgPath, x, y, width);
        this.speed = speed;
    }
}