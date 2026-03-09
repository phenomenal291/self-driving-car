#pragma once
#include "main.h"
#include "Controller.h"
#include "Sensor.h"
#include "nn.h"
class Car{

    float x, y, angle;
    float steer = 1.0f;
    float speed = 0.0f, max_speed = 3.0f;
    float accelerate = 0.2f;
    float fiction = 0.05f;
    int width = 20, height = 40;
    float fitness = 0.0f;
    float frames_standstill = 0.0f;
    float frames_rotating = 0.0f;
    Sensor sensor;
    bool crash = false;
    NeuralNetwork nn;
public:
    Car();
    Car(float x, float y, int a, float v = 0.0f, float s = 1.0f);
    sf::Vector2f get_position();
    float get_x() const;
    float get_y() const;
    float get_fitness() const;
    bool isCrash() const;
    bool checkCollision(const sf::Image& mapImage, sf::RenderWindow &window);
    float get_angle();
    void restart(float x, float y, int a);
    vector<float> sense(const sf::Image& mapImage);
    void draw(sf::RenderWindow &window, sf::Color color = sf::Color::Blue);
    void update(bool forward, bool backward, bool left, bool right,const sf::Image& mapImage);
    void update_ai(const sf::Image& mapImage);
    void crossover(const Car& other);
    void mutate(float mutation_rate);
    void save(const string& filename) const;
    void load(const string& filename);
};
