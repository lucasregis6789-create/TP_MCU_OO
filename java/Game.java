public class Game {
    public enum Result { NONE, LOST, WIN }

    volatile boolean alive = true;
    private volatile boolean pause = false;
    private volatile Result result = Result.NONE;
    protected volatile int level = 1;
    protected volatile int score = 0;
    protected View view;
    protected volatile Sprite sprite;

    public boolean isAlive() { return alive; }
    public boolean isPause() { return pause; }
    public void stop() { alive = false; }
    public void togglePlayPause() { pause = !pause; }
    public Result getResult() { return result; }
    public int getLevel() { return level; }

    public Sprite getSprite() { return sprite; }
    public void moveLeft()  { if (sprite != null) sprite.moveLeft(); }
    public void moveRight() { if (sprite != null) sprite.moveRight(); }
    public void moveUp() { }
    public void moveDown() { }
    public void launchPlayerBullet() { }

    // délai d'un thread selon le niveau : plus le niveau monte, plus il est court
    public int delay(int baseMs) {
        double factor = 1 + 0.2 * (level - 1);
        return Math.max(3, (int) (baseMs / factor));
    }

    protected void nextLevel() {
        level++;
        updateInfo();
        if (view != null) view.flashMessage("Niveau " + level + " !", 1200);
    }

    protected void updateInfo() {
        Sprite s = sprite;
        if (view != null) {
            view.setInfo("Niveau " + level + "   Vies : " + (s != null ? s.getLives() : 0)
                    + "   Score : " + score);
        }
    }

    protected void end(Result r) {
        if (!alive) return;       // jeu déjà arrêté : pas de message « Perdu ! » parasite
        result = r;
        alive = false;
        if (view != null) {
            view.showMessage((r == Result.WIN ? "Gagné !" : "Perdu !")
                    + "\nNiveau " + level + " - Score : " + score);
            view.setButtonText("Play");
        }
    }
}