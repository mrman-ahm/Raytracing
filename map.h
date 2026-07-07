#pragma once
#include <SFML/Graphics.hpp>
#define W_HEIGHT 300
#define W_WIDTH 800

class Map {
public:
    char **boxes;
    int height;
    int width;
    float px;
    float py;
    float p_theta;

    Map();
    ~Map();

    void readmap();
    void displaymap(sf::RenderWindow& window, const int cellSize, sf::Vector2f offset);
    void raytrace(sf::RenderWindow& window, const int cellSize, float p_radians, sf::Vector2f offset);
};
