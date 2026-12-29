#include "controller.h"
#include "game_factory.h"

uint16_t Controller::readButtons(const platform::Input& in) const {
    uint16_t m = 0;
    for (int i = 0; i < in.nTouch && i < 2; ++i) {         // 2 doigts : déplacer + tirer
        int x = in.tx[i], y = in.ty[i];
        if (layout::BTN_LEFT.contains(x, y))  m |= B_LEFT;
        if (layout::BTN_RIGHT.contains(x, y)) m |= B_RIGHT;
        if (layout::BTN_UP.contains(x, y))    m |= B_UP;
        if (layout::BTN_DOWN.contains(x, y))  m |= B_DOWN;
        if (layout::BTN_FIRE.contains(x, y))  m |= B_FIRE;
        if (layout::BTN_PLAY.contains(x, y))  m |= B_PLAY;
        if (layout::BTN_PONG.contains(x, y))  m |= B_SEL_PONG;
        if (layout::BTN_SI.contains(x, y))    m |= B_SEL_SI;
        if (layout::BTN_FROG.contains(x, y))  m |= B_SEL_FROG;
    }
    if (in.joyLeft)  m |= B_LEFT;
    if (in.joyRight) m |= B_RIGHT;
    if (in.joyUp)    m |= B_UP;
    if (in.joyDown)  m |= B_DOWN;
    if (in.joySel)   m |= B_FIRE;
    return m;
}

void Controller::startGame(GameType t) {
    game_ = GameFactory::create(t);          // renvoie le jeu initialisé
    view_.startGame(t);
    moveCd_ = upCd_ = downCd_ = fireCd_ = 0;
}

UiState Controller::ui() const {
    UiState s;
    s.selected = selected_;
    s.active   = game_ && game_->isAlive();
    s.paused   = game_ && game_->isPaused();
    s.held     = held_;
    return s;
}

void Controller::update(const platform::Input& in) {
    held_ = readButtons(in);
    uint16_t pressed = held_ & ~prev_;       // fronts montants
    prev_ = held_;

    // choix du jeu : si une partie est en cours, on ferme l'ancienne et on lance la nouvelle
    GameType want = selected_;
    if (pressed & B_SEL_PONG) want = GameType::Pong;
    if (pressed & B_SEL_SI)   want = GameType::SpaceInvaders;
    if (pressed & B_SEL_FROG) want = GameType::Frogger;
    if (want != selected_) {
        selected_ = want;
        if (game_ && game_->isAlive()) startGame(selected_);
    }

    // Play <-> Pause, ou nouvelle partie si aucune n'est en cours
    if (pressed & B_PLAY) {
        if (game_ && game_->isAlive()) game_->togglePause();
        else                           startGame(selected_);
    }

    if (!game_ || !game_->isAlive() || game_->isPaused()) return;

    // déplacements latéraux continus : un pas toutes les 3 ticks (comme la répétition clavier)
    if (held_ & (B_LEFT | B_RIGHT)) {
        if (moveCd_ == 0) {
            if (held_ & B_LEFT)  game_->moveLeft();
            if (held_ & B_RIGHT) game_->moveRight();
            moveCd_ = 3;
        } else --moveCd_;
    } else moveCd_ = 0;

    // haut / bas : un pas par appui, puis répétition si on maintient
    if (pressed & B_UP)        { game_->moveUp();   upCd_ = 25; }
    else if (held_ & B_UP)     { if (--upCd_ <= 0)   { game_->moveUp();   upCd_ = 12; } }
    if (pressed & B_DOWN)      { game_->moveDown(); downCd_ = 25; }
    else if (held_ & B_DOWN)   { if (--downCd_ <= 0) { game_->moveDown(); downCd_ = 12; } }

    // tir : un tir par appui, tir automatique toutes les 250 ms si on maintient
    if (pressed & B_FIRE)      { game_->fire(); fireCd_ = 25; }
    else if (held_ & B_FIRE)   { if (--fireCd_ <= 0) { game_->fire(); fireCd_ = 25; } }
}
