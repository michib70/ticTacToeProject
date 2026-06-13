#include "..\include\functions.h"

 int maxDepth = 2; //ustawianie rozmiaru i glebi (da sie wygrać od 3)
 int boardSize = 5;
 int rozmiarPola = 100;
 int wygranaDlugosc = boardSize;


int main() {
    sf::RenderWindow okno(sf::VideoMode(boardSize * rozmiarPola, boardSize * rozmiarPola + 60), "TicTacToe++");
    resetBoard();
    startNewGameLog();
    bool zakonczona = false;
    Player wygrany = NONE;

    while (okno.isOpen()) {
        sf::Event zdarzenie;
        while (okno.pollEvent(zdarzenie)) {
            if (zdarzenie.type == sf::Event::Closed)
                okno.close();

            if (zdarzenie.type == sf::Event::KeyPressed && zdarzenie.key.code == sf::Keyboard::R) {
                resetBoard();
                wygrany = NONE;
                zakonczona = false;
                startNewGameLog();
            }

            if (!zakonczona && zdarzenie.type == sf::Event::MouseButtonPressed && zdarzenie.mouseButton.button == sf::Mouse::Left) {
                int klikY = zdarzenie.mouseButton.y;
                if (klikY < boardSize * rozmiarPola) {
                    int i = klikY / rozmiarPola;
                    int j = zdarzenie.mouseButton.x / rozmiarPola;
                    if (i >= 0 && i < boardSize && j >= 0 && j < boardSize && board[i][j] == NONE) {
                        board[i][j] = HUMAN;
                        wygrany = znajdzZwyciezce();
                        if (wygrany == NONE && hasEmptyCell()) {
                            move ai = decideMove();
                            if (ai.x != -1 && ai.y != -1)
                                board[ai.x][ai.y] = AI;
                            wygrany = znajdzZwyciezce();
                        }
                        if (wygrany != NONE || !hasEmptyCell())
                            zakonczona = true;
                    }
                }
            }
        }

        std::string komunikat = "";
        if (zakonczona) {
            if (wygrany == HUMAN) komunikat = "Zwyciestwo!";
            else if (wygrany == AI) komunikat = "AI wygralo!";
            else komunikat = "Remis.";
        }
        renderBoard(okno, komunikat);
    }
    plik.close();
    return 0;
}
