#pragma once
#include "config.h"
#include "entity.h"

enum class GameType : uint8_t { Pong, SpaceInvaders, Frogger };
enum class Result   : uint8_t { None, Lost };

// Remplace les Thread.sleep() : combien de pas sont dus à ce tick pour une période donnée ?
struct Periodic {
    int acc = 0;
    int due(int periodMs) {
        acc += cfg::TICK_MS;
        int n = acc / periodMs;
        acc -= n * periodMs;
        return n;
    }
};

// Classe de base des jeux (équivalent de Game.java). Plus de threads : le jeu avance
// d'un pas à chaque appel de tick(), appelé à cadence fixe par la boucle principale.
class Game {
public:
    virtual void init() = 0;               // (ré)initialise une partie
    void tick();                           // un pas de simulation (TICK_MS)

    // commandes du joueur : par défaut, rien
    virtual void moveLeft()  {}
    virtual void moveRight() {}
    virtual void moveUp()    {}
    virtual void moveDown()  {}
    virtual void fire()      {}

    bool isAlive()  const { return alive_; }
    bool isPaused() const { return paused_; }
    void togglePause()    { if (alive_) paused_ = !paused_; }
    void stop()           { alive_ = false; }

    GameType type()  const { return type_; }
    int  level()     const { return level_; }
    int  score()     const { return score_; }
    int  lives()     const { return (nEnts_ > 0 && ents_[0].alive) ? ents_[0].lives : 0; }
    Result result()  const { return result_; }
    int  flashTicks() const { return flash_; }

    // accès en lecture pour la vue (remplace le patron Observer)
    int     entityCount() const { return nEnts_; }
    Entity& entity(int i)       { return ents_[i]; }

protected:
    explicit Game(GameType t) : level_(1), score_(0), type_(t) {}
    ~Game() {}
    virtual void onTick() = 0;

    void setEntities(Entity* e, int n) { ents_ = e; nEnts_ = n; }
    void resetState();                     // vies/niveau/score/état remis à zéro
    int  delay(int baseMs) const;          // accélération par niveau (cf. Game.delay Java)
    void nextLevel();
    void end(Result r);
    void slide(Entity& e, int dir);        // déplacement latéral de 10 px borné
    uint32_t rnd(uint32_t n);              // entier pseudo-aléatoire dans [0, n[

    int level_;
    int score_;

private:
    GameType type_;
    Entity*  ents_ = nullptr;
    int      nEnts_ = 0;
    bool     alive_ = true;
    bool     paused_ = false;
    Result   result_ = Result::None;
    int      flash_ = 0;
    uint32_t rng_ = 2463534242u;
};
