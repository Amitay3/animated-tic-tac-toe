#include "Animation.h"
#include <algorithm>

Animation::Animation(int row, int col, char symbol) 
    : row(row), col(col), symbol(symbol), progress(0.0f), duration(0.3f) {
    // clock starts automatically
}

void Animation::update() {
    float elapsed = clock.getElapsedTime().asSeconds();
    progress = std::min(elapsed / duration, 1.0f);
}

bool Animation::isComplete() const {
    return progress >= 1.0f;
}

float Animation::getProgress() const {
    // Apply easing function for smooth animation
    float t = progress;
    return t * t * (3.0f - 2.0f * t);
}