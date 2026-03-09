#pragma once
#include "main.h"

class Car;

class Sensor{
    
    int ray_count;
    float ray_length;
    float ray_spread;
    vector<sf::Vector2f> rays;
    sf::Vector2f start;
    vector<float> rays_distances;
public: 
    Sensor();
    Sensor(int ray_count, float ray_length, float ray_spread);
    vector<float> get_distances();
    void update(const sf::Vector2f& position, float angle,const  sf::Image& mapImage);
    void draw(sf::RenderWindow &window);
    sf::Vector2f bresenhamRayIntersection(const sf::Vector2f& start, const sf::Vector2f& end, const sf::Image& mapImage);
};
