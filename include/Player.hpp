#pragma once
#include <string>
#include "Bot.hpp"
#include "GameConfig.hpp"
#include "Board.hpp"

/*
UWAGA! Korzystaj z metod klasy Player w silniku gry (Game), zamiast bezpośrednio odwoływać się do Bota!

Player p("Gracz 1", false); // Tworzy gracza (nazwa, czyBot)
p.reset("Komputer", true); // Resetuje stan gracza i bota przed kolejną partią
auto shot = p.getBotShot(); // Zwraca strzał bota jako GameConfig::Coordinates
p.notifyBotResult(where, result); // Przekazuje wynik strzału [Miss/Hit/Sunk] do bota
*/

//==============================KLASA GRACZA======================================
// przechowuje dane uczestnika rozgrywki (człowieka lub bota) oraz jego własną planszę


class Player {
private:
    std::string name; //Nazwa wyświetlana w grze
    bool isBotPlayer; //Czy steruje komputer?
    Bot bot; //Wykorzystywany jeśli linijka wyżej to true
    Board board; //plansza należąca do gracza

public:
    Player(const std::string& name = "Player", bool isBot = false);
    void reset(const std::string& newName, bool isBot); // Przygotowuje gracza do nowej lub kolejnej rozgrywki

    std::string getName() const; //odczytanie nazwy gracza
    bool isBot() const; //odczytanie typu gracza

    //Dostęp do planszy gracza
	Board& getBoard();
    const Board& getBoard() const;
    
    // Obsługa ruchów komputera (używane, gdy isBotPlayer == true)
    GameConfig::Coordinates getBotShot();
    void notifyBotResult(GameConfig::Coordinates where, GameConfig::ShotResult result);
};
