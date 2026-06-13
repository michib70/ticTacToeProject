#include <SFML/graphics.hpp>
#include <vector>
#include <iostream>
#include <limits>
#include <algorithm>
#include <chrono>
#include <fstream>
#ifndef UNTITLED_FUNCTIONS_H
#define UNTITLED_FUNCTIONS_H

extern int maxDepth;
extern int boardSize ;
extern int rozmiarPola;
extern int wygranaDlugosc ;
enum Player { NONE = 0, HUMAN = 1, AI = 2 };

// struct do reprezentacji ruchu
struct move {
    int x, y;
};

std::vector<std::vector<Player>> board;
std::ofstream plik("czasy_ruchow.txt", std::ios::app);

void startNewGameLog() {
    plik << "\nNowa gra: Rozmiar planszy: "<< boardSize <<" glebia: " << maxDepth << std::endl;
}

void resetBoard() {
    board = std::vector<std::vector<Player>>(boardSize, std::vector<Player>(boardSize, NONE));
}

// Sprawdzenie czy są jeszcze puste pola
bool hasEmptyCell() {
    for (int i = 0; i < boardSize; ++i)
        for (int j = 0; j < boardSize; ++j)
            if (board[i][j] == NONE) return true;
    return false;
}

Player znajdzZwyciezce() {
    for (int i = 0; i < boardSize; ++i) {
        for (int j = 0; j < boardSize; ++j) {
            Player p = board[i][j];
            if (p == NONE) continue;

            // Poziomo
            if (j + wygranaDlugosc <= boardSize) {
                bool wygrana = true;
                for (int k = 1; k < wygranaDlugosc; ++k)
                    if (board[i][j + k] != p) { wygrana = false; break; }
                if (wygrana) return p;
            }
            // Pionowo
            if (i + wygranaDlugosc <= boardSize) {
                bool wygrana = true;
                for (int k = 1; k < wygranaDlugosc; ++k)
                    if (board[i + k][j] != p) { wygrana = false; break; }
                if (wygrana) return p;
            }
            // Przekątna 1
            if (i + wygranaDlugosc <= boardSize && j + wygranaDlugosc <= boardSize) {
                bool wygrana = true;
                for (int k = 1; k < wygranaDlugosc; ++k)
                    if (board[i + k][j + k] != p) { wygrana = false; break; }
                if (wygrana) return p;
            }
            //Przekątna 2
            if (i + wygranaDlugosc <= boardSize && j - wygranaDlugosc + 1 >= 0) {
                bool wygrana = true;
                for (int k = 1; k < wygranaDlugosc; ++k)
                    if (board[i + k][j - k] != p) { wygrana = false; break; }
                if (wygrana) return p;
            }
        }
    }
    return NONE;
}

int evaluateMoves(bool maximizing, int depth = 0) {
    Player status = znajdzZwyciezce();
    if (status == AI) return 10 - depth; // AI wygrało
    if (status == HUMAN) return depth - 10; // gracz wygrał
    if (!hasEmptyCell() || depth >= maxDepth) return 0;

    int optimal = maximizing ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();  //jesli ai szukamy najlepszego ruchu, jesli gracz najgorszego
    //sprawdzamy kazdy dostepny ruch
    for (int i = 0; i < boardSize; ++i) {
        for (int j = 0; j < boardSize; ++j) {
            if (board[i][j] == NONE) {
                board[i][j] = maximizing ? AI : HUMAN;
                int value = evaluateMoves(!maximizing, depth + 1);
                board[i][j] = NONE;
                optimal = maximizing ? std::max(optimal, value) : std::min(optimal, value);
            }
        }
    }
    return optimal;
}

move decideMove() {
    std::vector<move> ruchySI
;
    for (int i = 0; i < boardSize; ++i)
        for (int j = 0; j < boardSize; ++j)
            if (board[i][j] == NONE)
                ruchySI
.push_back({i, j});
    //losowanie ruchow
    std::random_shuffle(ruchySI
.begin(), ruchySI
.end());

    int highest = std::numeric_limits<int>::min();
    move best = {-1, -1};
    for (const auto& step : ruchySI
) {
        board[step.x][step.y] = AI;
        auto begin = std::chrono::high_resolution_clock::now();
        int eval = evaluateMoves(false);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> delta = end - begin;
        plik << "Ruch AI: " << step.x << "," << step.y << " | czas: " << delta.count() << "s" << std::endl;
        board[step.x][step.y] = NONE;

        // Szukanie najlepszego ruchu
        if (eval > highest) {
            highest = eval;
            best = step;
        }
    }

    return best;
}

void renderBoard(sf::RenderWindow &window, const std::string& komunikat = "") {
    window.clear(sf::Color::Black);

    sf::RectangleShape kreska(sf::Vector2f(boardSize * rozmiarPola, 5));
    kreska.setFillColor(sf::Color::White);
    // Rysowanie linii siatki
    for (int i = 1; i < boardSize; ++i) {
        kreska.setPosition(0, i * rozmiarPola);
        window.draw(kreska);
        kreska.setSize(sf::Vector2f(5, boardSize * rozmiarPola));
        kreska.setPosition(i * rozmiarPola, 0);
        window.draw(kreska);
        kreska.setSize(sf::Vector2f(boardSize * rozmiarPola, 5));
    }
    // Rysowanie kolek i x
    for (int i = 0; i < boardSize; ++i) {
        for (int j = 0; j < boardSize; ++j) {
            if (board[i][j] == HUMAN) {
                sf::CircleShape kolko(rozmiarPola / 2 - 10);
                kolko.setPosition(j * rozmiarPola + 10, i * rozmiarPola + 10);
                kolko.setFillColor(sf::Color::Transparent);
                kolko.setOutlineThickness(5);
                kolko.setOutlineColor(sf::Color::Green);
                window.draw(kolko);
            } else if (board[i][j] == AI) {
                float dlugosc
 = rozmiarPola * 0.7f;
                float thick = 6.f;
                sf::RectangleShape l1(sf::Vector2f(dlugosc
, thick));
                sf::RectangleShape l2(sf::Vector2f(dlugosc
, thick));
                l1.setOrigin(dlugosc
 / 2, thick / 2);
                l2.setOrigin(dlugosc
 / 2, thick / 2);
                l1.setFillColor(sf::Color::Red);
                l2.setFillColor(sf::Color::Red);
                float centerX = j * rozmiarPola + rozmiarPola / 2;
                float centerY = i * rozmiarPola + rozmiarPola / 2;
                l1.setPosition(centerX, centerY);
                l2.setPosition(centerX, centerY);
                l1.setRotation(45);
                l2.setRotation(-45);
                window.draw(l1);
                window.draw(l2);
            }
        }
    }

    if (!komunikat.empty()) {
        sf::Font font;
        font.loadFromFile("include/arial.ttf");
        sf::Text tekst(komunikat + " - R", font, 30);
        tekst.setFillColor(sf::Color::Yellow);
        tekst.setPosition(10, boardSize * rozmiarPola + 10);
        window.draw(tekst);
    }
    window.display();
}

#endif //UNTITLED_FUNCTIONS_H
