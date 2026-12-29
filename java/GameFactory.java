// GameFactory.java
public class GameFactory {

    public Game createGame(TypeGame type, View view) {
        Game game = null;
        switch (type) {
            case PONG:
                game = new Pong(view);     // à activer à la question 14
                break;
            case SPACEINVADERS:
                game = new SpaceInvaders(view);
                break;
            case FROGGER:
                game = new Frogger(view);
                break;
        }
        return game;
    }

    public static Game createGame() { return new Game(); }
}