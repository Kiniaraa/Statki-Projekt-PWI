#include "Player.hpp"

//==============================IMPLEMENTACJA PLAYER==============================
// definicje konstruktora, resetowania stanu między partiami oraz komunikacji z klasą Bot

Player::Player(const std::string& name, bool isBot)
    : name(name), isBotPlayer(isBot), bot(), board(GameConfig::BOARD_SIZE, GameConfig::BOARD_SIZE) {} //Konstruktor ustawia początkową nazwe, bot czy nie oraz tworzy domyślny obiekt bot

void Player::reset(const std::string& newName, bool isBot) {
    name = newName; //ustwia nazwe
    isBotPlayer = isBot; //ustawia czy bot czy nie
    bot = Bot(); // Resetuje stan i pamięć strzałów bota na nową partię
	board = Board(GameConfig::BOARD_SIZE, GameConfig::BOARD_SIZE); //Resetuje plansze
}

std::string Player::getName() const {
    return name;
} //zwraca aktualną wartość pola prywatnego name

bool Player::isBot() const {
    return isBotPlayer;
} //zwraca aktualną wartość pola prywatnego isBotPlayer

Board& Player::getBoard() {
    return board;
} //wersja do odczytu i zapisu, zwraca referencje do oryginalnej planszy

const Board& Player::getBoard() const {
    return board;
} //wersja do odczytu, można podejrzeć zawartość planszy, ale nie można jej zmieniać

GameConfig::Coordinates Player::getBotShot() {
    return bot.chooseShot();
} //przekazuje zapytanie o ruch bota i zwraca współrzędne na planszy

void Player::notifyBotResult(GameConfig::Coordinates where, GameConfig::ShotResult result) {
    if (isBotPlayer) {
        bot.recordResult(where, result);
    }
} //Sprawdza czy gracz jest botem, jeśli tak przekazuje wynik strzału bota
