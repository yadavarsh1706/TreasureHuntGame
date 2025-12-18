#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

enum CellType { EMPTY, TREASURE, BOMB };

struct Cell {
    CellType type;
    bool revealed = false;
};

const int ROWS = 8;
const int COLS = 8;
const int CELL_SIZE = 60;

int main() {
    srand(time(0));

    sf::RenderWindow window(
        sf::VideoMode(COLS * CELL_SIZE, ROWS * CELL_SIZE + 50),
        "Treasure Hunt - SFML"
    );

    vector<vector<Cell>> grid(ROWS, vector<Cell>(COLS));

    // Generate grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int r = rand() % 100;
            if (r < 25) grid[i][j].type = TREASURE;
            else if (r < 45) grid[i][j].type = BOMB;
            else grid[i][j].type = EMPTY;
        }
    }

    int playerScore = 0;

    sf::Font font;
    font.loadFromFile("arial.ttf");

    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10, ROWS * CELL_SIZE + 10);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left) {

                int c = event.mouseButton.x / CELL_SIZE;
                int r = event.mouseButton.y / CELL_SIZE;

                if (r >= 0 && r < ROWS && c >= 0 && c < COLS) {
                    if (!grid[r][c].revealed) {
                        grid[r][c].revealed = true;

                        if (grid[r][c].type == TREASURE)
                            playerScore++;
                        else if (grid[r][c].type == BOMB && playerScore > 0)
                            playerScore--;
                    }
                }
            }
        }

        window.clear();

        // Draw grid
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));
                cell.setPosition(j * CELL_SIZE, i * CELL_SIZE);

                if (!grid[i][j].revealed)
                    cell.setFillColor(sf::Color(100, 100, 100));
                else if (grid[i][j].type == TREASURE)
                    cell.setFillColor(sf::Color::Yellow);
                else if (grid[i][j].type == BOMB)
                    cell.setFillColor(sf::Color::Red);
                else
                    cell.setFillColor(sf::Color(50, 150, 50));

                window.draw(cell);
            }
        }

        scoreText.setString("Score: " + to_string(playerScore));
        window.draw(scoreText);

        window.display();
    }

    return 0;
}
