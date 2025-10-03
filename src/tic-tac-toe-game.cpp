#include <SFML/Graphics.hpp>
#include <vector>
#include "Animation.h"
#include "animations_global.h"
#include "tic_tac_logic.h"
void initGrid(sf::RenderWindow &window);
void drawO(sf::RenderWindow &window, int row, int col, float scale = 1.0f);
void drawX(sf::RenderWindow &window, int row, int col, float scale = 1.0f);
int menu(sf::RenderWindow &window);
bool handlePlayerClick(sf::RenderWindow &window, char grid[3][3], char player);
void gameLoop(sf::RenderWindow &window, int difficulty);
void drawBoard(sf::RenderWindow &window, char grid[3][3]);
void drawWinningLine(sf::RenderWindow &window, int type, int num);
void initializeGrid(char grid[3][3]);
void updateAnimations();
int endGame(sf::RenderWindow &window, int result);

char grid[3][3];
std::vector<Animation> animations;
sf::Clock moveTimer;
bool shouldMove = false;

int main() {
    sf::RenderWindow window(sf::VideoMode(600, 600), "Tic Tac Toe");
    while (window.isOpen()) {
        int difficulty = menu(window);
        if (difficulty == -1) return 1;

        gameLoop(window, difficulty);
    }
    return 0;
}


int menu(sf::RenderWindow &window) {
    sf::Font font;
    if (!font.loadFromFile("ariel.ttf")) {
        return -1;
    }

    // Title
    sf::Text title("Tic Tac Toe", font, 60);
    title.setFillColor(sf::Color::Black);
    title.setPosition(300 - title.getGlobalBounds().width / 2, 40);

    // Difficulty buttons
    sf::Text diff1("1. Easy", font, 28);
    sf::Text diff2("2. Medium", font, 28);
    sf::Text diff3("3. Impossible", font, 28);

    sf::Text* diffs[] = { &diff1, &diff2, &diff3 };

    for (int i = 0; i < 3; i++) {
        diffs[i]->setFillColor(sf::Color::Black);
        diffs[i]->setPosition(300 - diffs[i]->getGlobalBounds().width / 2, 180 + i * 60);
    }

    // Game description box
    sf::RectangleShape descBox(sf::Vector2f(500, 90));
    descBox.setFillColor(sf::Color(220, 220, 220));
    descBox.setOutlineColor(sf::Color::Black);
    descBox.setOutlineThickness(2);
    descBox.setPosition(50, 500);

    sf::Text description(
        "Tic Tac Toe is a classic duel of Xs and Os.\n"
        "Take turns marking spaces on a 3x3 grid.\n"
        "First to align three in a row wins!",
        font, 18
    );
    description.setFillColor(sf::Color::Black);
    description.setPosition(70, 510);

    // Difficulty info
    sf::Text diffInfo(
        "Easy: The computer plays random moves.\n" 
        "Medium: The computer makes smarter choices,\n"
        "but can still make mistakes.\n"
        "Impossible: The computer plays perfectly.\n"
        "You cannot beat it, but you are welcome to try :)",
        font, 16
    );
    diffInfo.setFillColor(sf::Color(80, 80, 80));
    diffInfo.setPosition(300 - diffInfo.getGlobalBounds().width / 2, 360);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // Keyboard input
            else if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Num1 || event.key.code == sf::Keyboard::Numpad1) return 1;
                else if (event.key.code == sf::Keyboard::Num2 || event.key.code == sf::Keyboard::Numpad2) return 2;
                else if (event.key.code == sf::Keyboard::Num3 || event.key.code == sf::Keyboard::Numpad3) return 3;
            }

            // Mouse clicks
            else if (event.type == sf::Event::MouseButtonPressed &&
                    event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f clickPos(event.mouseButton.x, event.mouseButton.y);
                for (int i = 0; i < 3; i++) {
                    if (diffs[i]->getGlobalBounds().contains(clickPos)) return i + 1;
                }
            }
        }

        // Hover effect
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        for (int i = 0; i < 3; i++) {
            if (diffs[i]->getGlobalBounds().contains(sf::Vector2f(mousePos))) {
                diffs[i]->setScale(1.2f, 1.2f);         
                diffs[i]->setFillColor(sf::Color::Black); 
            } else {
                diffs[i]->setScale(1.0f, 1.0f);         
                diffs[i]->setFillColor(sf::Color::Black);
            }
        }

        // Draw
        window.clear(sf::Color(245, 245, 245));
        window.draw(title);

        for (int i = 0; i < 3; i++) window.draw(*diffs[i]);

        window.draw(diffInfo);
        window.draw(descBox);
        window.draw(description);

        window.display();
    }
    return 0;
}


void gameLoop(sf::RenderWindow &window, int difficulty) {
    char grid[3][3];
    initializeGrid(grid);
    bool playerTurn = true;

    while (window.isOpen()) {
        // Check if AI should move after delay
        if (shouldMove && moveTimer.getElapsedTime().asSeconds() > 0.5f) {  // 0.5 second delay
            if (difficulty == 1) easy_Diff('O', grid);
            else if (difficulty == 2) medium_Diff(grid);
            else if (difficulty == 3) impossible_Diff(grid);
            playerTurn = true;
            shouldMove = false;
        }

        updateAnimations();
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            if (playerTurn && !shouldMove && event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left) {
                if (handlePlayerClick(window, grid, 'X')) {
                    playerTurn = false;
                    // Schedule AI move
                    shouldMove = true;
                    // Start timer  
                    moveTimer.restart();
                }
            }
        }

        updateAnimations();
        // Clear to light gray
        sf::Color color(80, 80, 80); // light gray
        window.clear(sf::Color(color));

        // Highlight hovered cell
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        int hoverRow = mousePos.y / 200;
        int hoverCol = mousePos.x / 200;

        if (hoverRow >= 0 && hoverRow < 3 && hoverCol >= 0 && hoverCol < 3 && grid[hoverRow][hoverCol] == '.') {
            sf::RectangleShape highlight(sf::Vector2f(200, 200));
            highlight.setPosition(hoverCol * 200, hoverRow * 200);
            highlight.setFillColor(sf::Color(200, 200, 200, 100)); // semi-transparent
            window.draw(highlight);
        }
        drawBoard(window, grid);
        window.display();

        int type, num;
        int result = check_Win(grid);
        if (result != -1) {
            while (!animations.empty()) {
                updateAnimations();
                window.clear(sf::Color(color));
                drawBoard(window, grid);
                window.display();
            }
            window.clear(sf::Color(color));
            drawBoard(window, grid);
            checkWinningLine(grid, &type, &num);
            drawWinningLine(window, type, num);
            window.display();
            sf::sleep(sf::seconds(1));

            if (endGame(window, result)) {
                return;
            } else {
                exit(EXIT_SUCCESS);
            }
            return;
        }
    }
}

int endGame(sf::RenderWindow &window, int result) {
    sf::Font font;
    if (!font.loadFromFile("ariel.ttf")) {
        return -1; // handle error
    }

    sf::Text winner, playAgain;
    winner.setFont(font); 
    if (result == 0) {
        winner.setString("It's a draw!");
    } else {
        winner.setString((result == 1) ? "You won!" : "You lost...");
    }
    winner.setCharacterSize(50);    
    winner.setFillColor(sf::Color::Black); 
    winner.setPosition(150, 50);

    playAgain.setFont(font);
    playAgain.setString("Play Again? (Y/N)");
    playAgain.setCharacterSize(40);
    playAgain.setFillColor(sf::Color::Black);  
    playAgain.setPosition(150, 120);

    sf::RectangleShape overlay(sf::Vector2f(window.getSize().x, window.getSize().y));
    overlay.setFillColor(sf::Color(255, 255, 255, 200));

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Y) return 1; // yes
                if (event.key.code == sf::Keyboard::N) return 0; // no
            }
        }

        window.draw(overlay);
        window.draw(winner); 
        window.draw(playAgain);
        window.display();
    }
    return 0;
}


void initializeGrid(char grid[3][3]) {
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            grid[i][j] = '.';
        }
    }
}

void initGrid(sf::RenderWindow &window) {
    sf::Color lineColor(50, 50, 50); // dark gray
    for (int i = 1; i < 3; i++) {
        // vertical lines
        sf::RectangleShape vLine(sf::Vector2f(6, 600));
        vLine.setPosition(i * 200 - 3, 0); // center the line
        vLine.setFillColor(lineColor);
        window.draw(vLine);

        // horizontal lines
        sf::RectangleShape hLine(sf::Vector2f(600, 6));
        hLine.setPosition(0, i * 200 - 3);
        hLine.setFillColor(lineColor);
        window.draw(hLine);
    }
}


void drawO(sf::RenderWindow &window, int row, int col, float scale) {
    sf::CircleShape circle(60 * scale);     
    circle.setOutlineThickness(10 * scale);    
    circle.setOutlineColor(sf::Color::Black);
    circle.setFillColor(sf::Color::Transparent);
    
    // Center the circle based on scale
    float offset = 35 + 60 * (1 - scale);
    circle.setPosition(col * 200 + offset, row * 200 + offset); 
    window.draw(circle);
}

void drawX(sf::RenderWindow &window, int row, int col, float scale) {
    float length = 170 * scale;
    float thickness = 10 * scale;
    
    sf::RectangleShape line1(sf::Vector2f(length, thickness));
    line1.setFillColor(sf::Color::Black);
    line1.setRotation(45);
    // Adjust position to keep X centered
    line1.setPosition(col * 200 + 100 - (length * 0.707f) / 2, 
                      row * 200 + 100 - (length * 0.707f) / 2);
    window.draw(line1);

    sf::RectangleShape line2(sf::Vector2f(length, thickness));
    line2.setFillColor(sf::Color::Black);
    line2.setRotation(-45);
    line2.setPosition(col * 200 + 100 - (length * 0.707f) / 2, 
                      row * 200 + 100 + (length * 0.707f) / 2);
    window.draw(line2);
}

void drawBoard(sf::RenderWindow &window, char grid[3][3]) {
    initGrid(window);
    
    // Draw non-animating symbols
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            // Check if this cell is currently animating
            bool isAnimating = false;
            for (const auto& anim : animations) {
                if (anim.getRow() == i && anim.getCol() == j) {
                    isAnimating = true;
                    break;
                }
            }
            
            // Only draw if not animating
            if (!isAnimating) {
                if (grid[i][j] == 'X') drawX(window, i, j);
                else if (grid[i][j] == 'O') drawO(window, i, j);
            }
        }
    }
    
    // Draw animating symbols with scale
    for (const auto& anim : animations) {
        float progress = anim.getProgress();
        if (anim.getSymbol() == 'X') {
            drawX(window, anim.getRow(), anim.getCol(), progress);
        }
        else if (anim.getSymbol() == 'O') {
            drawO(window, anim.getRow(), anim.getCol(), progress);
        }
    }
}

void updateAnimations() {
    for (auto it = animations.begin(); it != animations.end();) {
        it->update();
        if (it->isComplete()) {
            it = animations.erase(it);
        } else {
            ++it;
        }
    }
}

bool handlePlayerClick(sf::RenderWindow &window, char grid[3][3], char player) {
    sf::Vector2i pos = sf::Mouse::getPosition(window);
    int col = pos.x / 200;
    int row = pos.y / 200;

    if (row >= 0 && row < 3 && col >= 0 && col < 3 && grid[row][col] == '.') {
        grid[row][col] = player;
        animations.push_back(Animation(row, col, player));
        return true;
    }
    return false;
}

/*
Win type: 
1 - Row win
2 - Column win
3 - Diagonal win
*/
void drawWinningLine(sf::RenderWindow &window, int type, int num) {
    if (type != 3) {
        sf::RectangleShape line(sf::Vector2f(580,10));
        if (type == 1) {
            line.setPosition(10, num * 200 + 100); 
            line.setFillColor(sf::Color(30,30,30));
            window.draw(line);
            return;
        } else if (type == 2) {
            line.setPosition(num * 200 + 100, 10);
            line.setRotation(90);
            line.setFillColor(sf::Color(30,30,30));
            window.draw(line);
            return;
        }    
    } else {
        sf::RectangleShape line(sf::Vector2f(810,10));
        if (num == 1) {
            line.setPosition(10,6);
            line.setRotation(45);
            line.setFillColor(sf::Color(30,30,30));
            window.draw(line);
            return;
        } else if (num == 2) {
            line.setPosition(10,594);
            line.setRotation(-45);
            line.setFillColor(sf::Color(30,30,30));
            window.draw(line);
            return;
        }
    }
}

