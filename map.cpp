#include "map.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <cstdint>
#include <cmath>
#include <SFML/Graphics.hpp>
using namespace std;

const int cellSize = 10;
const int SCREEN_WIDTH = 1600;
const int SCREEN_HEIGHT = 1000;
const int BlockHeight = 10000;

Map::Map(){
    boxes = nullptr;
    height = 0;
    width = 0;
    px = 5;
    py = 5;
    p_theta = 0;
}

Map::~Map(){
    for(int i = 0; i < height; i++){
        delete[] boxes[i];
    }
    delete[] boxes;
}

void Map::readmap(){
    // first two integers are height and width, then the map rows
    ifstream file("map1.txt", ios::binary);
    file >> height;
    file >> width;
    file.ignore(numeric_limits<streamsize>::max(), '\n');

    boxes = new char*[height];
    for(int i = 0; i < height; i++){
        boxes[i] = new char[width];

        string row;
        getline(file, row);

        for(int j = 0; j < width; j++){
            boxes[i][j] = j < row.size() ? row[j] : ' ';
        }
    }
}

void Map::displaymap(sf::RenderWindow& window, const int cellSize, sf::Vector2f offset){
    
    sf::RectangleShape block;
    block.setSize({cellSize,cellSize});
    for(int i = 0; i < height; i++){
        for(int j = 0; j < width; j++){
            if(boxes[i][j]=='#'){
               block.setPosition({offset.x + float(j*cellSize), offset.y + float(i*cellSize)});
               block.setFillColor(sf::Color::Red);
               window.draw(block);
            }
        }
    }
}

void Map::raytrace(sf::RenderWindow& window, const int cellSize, float p_radians, sf::Vector2f offset){
    const float fov = 3.14159f / 4; 
    const int t_rays = 100;
    const float maxRayDistance = 550;
    float endx[t_rays] = {}; float endy[t_rays] = {};
    float distance[t_rays];
    float startx = px; float starty=py;
    float d_angle = fov;
    float d_angle_dec = fov/(t_rays/2);
    for(int i=0; i<t_rays; i++){
        distance[i] = 0;
        while(boxes[int(starty+distance[i]*sin(p_radians+ d_angle))/cellSize][int(startx+distance[i]*cos(p_radians+ d_angle))/cellSize] != '#' && distance[i] < maxRayDistance){
            distance[i]++;
        }

        endx[i] = startx + distance[i]*cos(p_radians + d_angle);
        endy[i] = starty + distance[i]*sin(p_radians+ d_angle);
        
        //DRAW RAY
        sf::Vertex ray[2];
        ray[0].position = {offset.x + startx, offset.y + starty};
        ray[1].position = {offset.x + endx[i], offset.y + endy[i]};
        ray[0].color = sf::Color::Yellow;
        ray[1].color = sf::Color::Yellow;
        window.draw(ray, 2, sf::PrimitiveType::Lines);
        
        //Draw boxes
        float height = BlockHeight / distance[i]; float width = SCREEN_WIDTH / t_rays;
        float x_coord = width * (t_rays - i);
        int shadeSector = int(distance[i] / 15);
        if(shadeSector > 9){
            shadeSector = 9;
        }
        std::uint8_t shade = 230 - shadeSector * 20;

        sf::RectangleShape wall;
        wall.setSize({width, height});
        wall.setPosition({
            x_coord, SCREEN_HEIGHT / 2.f - height / 2.f});
        

        wall.setFillColor(sf::Color(shade / 7,shade  , shade/7));
        window.draw(wall);


        d_angle-=d_angle_dec;
    }







    
}
