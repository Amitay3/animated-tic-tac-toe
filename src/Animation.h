#ifndef ANIMATION_H
#define ANIMATION_H

#include <SFML/Graphics.hpp>

class Animation {
public:
    Animation(int row, int col, char symbol);
    std::vector<Animation> animations;

    void update();
    bool isComplete() const;
    float getProgress() const;
    
    int getRow() const { return row; }
    int getCol() const { return col; }
    char getSymbol() const { return symbol; }

private:
    int row;
    int col;
    char symbol;
    float progress;
    sf::Clock clock;
    float duration; // animation duration in seconds
};

#endif