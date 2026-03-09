#include "../include/Sensor.h"
#include "../include/Car.h"
Sensor::Sensor(){
    this->ray_count = 5;
    this->ray_length = 150.0f;
    this->ray_spread = 180.0f;
    this->rays = vector<sf::Vector2f>(this->ray_count);
    this->rays_distances = vector<float>(this->ray_count);

}

Sensor::Sensor(int ray_count, float ray_length, float ray_spread ){
    this->ray_count = ray_count;
    this->ray_length = ray_length;
    this->ray_spread = ray_spread;
    this->rays = vector<sf::Vector2f>(this->ray_count);
    this->rays_distances = vector<float>(this->ray_count);
}

vector<float> Sensor::get_distances(){
    return this->rays_distances;
}

void Sensor::update(const sf::Vector2f& position, float angle, const sf::Image& mapImage){
    
    this->start = position;
    for ( int i = 0 ; i < this->ray_count; i++){

        float car_angle = angle;

        float ray_angle = car_angle - this->ray_spread / 2.0f +  this->ray_spread * i / (this->ray_count-1);

        float rad = ray_angle * M_PI / 180.0f;
        
        sf::Vector2f end = start + sf::Vector2f( sin(rad), -  cos(rad)) * this->ray_length;

        rays[i] = this->bresenhamRayIntersection(this->start, end, mapImage);
        rays_distances[i] = sqrt(pow(rays[i].x - this->start.x, 2) + pow(rays[i].y - this->start.y, 2));
    }
}

sf::Vector2f Sensor::bresenhamRayIntersection(const sf::Vector2f& start, const sf::Vector2f& end, const sf::Image& mapImage) {
    int x0 = int(start.x);
    int y0 = int(start.y);
    int x1 = int(end.x);
    int y1 = int(end.y);
    int dx = abs(x1 - x0), dy = abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx - dy;

    int x = x0, y = y0;
    while (true) {
        if (x >= 0 && y >= 0 && x < mapImage.getSize().x && y < mapImage.getSize().y &&
            mapImage.getPixel(x, y) == sf::Color::Black) {
            return sf::Vector2f(x, y);
        }
        if (x == x1 && y == y1)
            break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x += sx; }
        if (e2 < dx)  { err += dx; y += sy; }
    }
    return end;
}
void Sensor::draw(sf::RenderWindow & window){
    
    for (int i = 0 ; i < this->ray_count; i++){
        sf::Vertex line[] ={
            sf::Vertex(this->start, sf::Color::Green),
            sf::Vertex(this->rays[i], sf::Color::Green)
        }; 
        window.draw(line, 2, sf::Lines);
    }
}
