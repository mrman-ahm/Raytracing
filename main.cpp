#include "map.h"
#include <cmath>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>

const int cellSize = 10;
const int SCREEN_WIDTH = 1600;
const int SCREEN_HEIGHT = 1000;

int main(){



    Map map;

    map.readmap();

    map.px = W_WIDTH / 2.0f;
    map.py = W_HEIGHT / 2.0f;



    //SFML part

    sf::RenderWindow window(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGHT}), "Game");
    window.setFramerateLimit(60);

    sf::Vector2f mapOffset = {
        float(SCREEN_WIDTH - W_WIDTH),
        0.0f
    };

    sf::Vertex triangle[3];
    sf::Vector2f localTriangle[3] = {
            {10.0f, 0.0f},
            {-10.0f, 10.0f},
            {-10.0f, -10.0f}
        };
        
    while(window.isOpen()){
        while(const std::optional event = window.pollEvent()){
            if(event->is<sf::Event::Closed>()){
                window.close();
            }
        }
        float moveSpeed = 2.0f;
        float rotateSpeed = 2.0f;
        float dx=0; float dy = 0;
        float p_radians = -map.p_theta * 3.14159f / 180.0f;
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)){
            window.close();
            break;
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)){
            dy += moveSpeed*sin(p_radians); dx += moveSpeed*cos(p_radians);

        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)){
            dy-= moveSpeed*sin(p_radians); dx -= moveSpeed*cos(p_radians);
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)){
            dx += moveSpeed*sin(p_radians); dy-= moveSpeed*cos(p_radians); 
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
            dx -= moveSpeed*sin(p_radians); dy+= moveSpeed*cos(p_radians); 
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L)){
            map.p_theta -= rotateSpeed;
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::K)){
            map.p_theta += rotateSpeed;
        }
        if(map.p_theta < 0){
            map.p_theta = 359;
        }
        if(map.p_theta > 359){
            map.p_theta = 0;
        }

        //UPDATE COORDINATES
        if(map.boxes[int(map.py)/cellSize][int(map.px+dx)/cellSize] == '#')
            dx = 0;
        if(map.boxes[int(map.py+dy)/cellSize][int(map.px)/cellSize] == '#')
            dy = 0;    
        map.px += dx; map.py += dy;
        // cout << "\033[2J\033[H";
        // map.displaymap();
        // cout<<"frame: "<<i++<<endl;
        // std::cout<<"player--- x: "<<map.px<<" y:"<<map.py<<" angle:"<<map.p_theta<<std::endl;

        

        for(int j = 0; j < 3; j++){
            float x = localTriangle[j].x;
            float y = localTriangle[j].y;

            float rotatedX = x * cos(p_radians) - y * sin(p_radians);
            float rotatedY = x * sin(p_radians) + y * cos(p_radians);

            triangle[j].position = {
                mapOffset.x + map.px + rotatedX,
                mapOffset.y + map.py + rotatedY
            };

        }
        triangle[0].color = sf::Color::Green;
        triangle[1].color = sf::Color::White;
        triangle[2].color = sf::Color::White;


        

        
        
        window.clear();
        map.raytrace(window,cellSize,p_radians,mapOffset);
        window.draw(triangle, 3, sf::PrimitiveType::Triangles);
        map.displaymap(window, cellSize,mapOffset);
        window.display();
    }
}
