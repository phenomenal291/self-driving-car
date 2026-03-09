#include "../include/Car.h"
Car::Car(){
    this->x = 0.0f;
    this->y = 0.0f;
    this->angle = 0.0f;
    this->sensor = Sensor();
    this->nn = NeuralNetwork(5,4,3);
}                               
Car::Car(float x, float y, int a, float v, float s){
    this->x = x;
    this->y = y;
    this->angle = a;
    this->steer = s;
    this->sensor = Sensor();
    this->nn = NeuralNetwork(5,4,3);
}

sf::Vector2f Car::get_position(){
    return sf::Vector2f(this->x, this->y);
}

float Car::get_x() const{
    return this->x;
}

float Car::get_y() const{
    return this->y;
}

bool Car::isCrash() const{
    return this->crash;
}

float Car::get_fitness() const {
    return this->fitness;
}
bool Car::checkCollision(const sf::Image& image, sf::RenderWindow &window){ 
    if (this->crash) return true;
    sf::Vector2f corners[4];
    sf::Transform transform;
    transform.rotate(angle);
    
    float halfWidth = width / 2.0f;
    float halfHeight = height / 2.0f;
    
    sf::Vector2f localCorners[4] = {
        sf::Vector2f(-halfWidth, -halfHeight),  
        sf::Vector2f(halfWidth, -halfHeight),   
        sf::Vector2f(halfWidth, halfHeight),    
        sf::Vector2f(-halfWidth, halfHeight)    
    };
    
    for (int i = 0; i < 4; i++) {
        corners[i] = transform.transformPoint(localCorners[i]);
        corners[i].x += x;
        corners[i].y += y;
    }
    
    for (int i = 0; i < 4; i++) {
        int px = int(corners[i].x);
        int py = int(corners[i].y);
        
        if (px < 0 || py < 0 || 
            px >= int(image.getSize().x) || 
            py >= int(image.getSize().y)) {
            this->crash = true;
            return true;
        }
        
        sf::Color pixel = image.getPixel(px, py);
        
        if (pixel == sf::Color::Black) {
            this->crash = true;
            return true; 
        }
    }
     for (int i = 0; i < 4; i++) {
        sf::CircleShape corner(5);
        corner.setFillColor(sf::Color::Red);
        corner.setPosition(corners[i].x - 5, corners[i].y - 5);
        window.draw(corner); // You need to pass the window reference to this function to draw
    }
    return false; 
}

void Car::restart(float x, float y, int a){
    this->x = x;
    this->y = y;
    this->angle = a;
    this->speed = 0.0f;
    this->fitness = 0.0f;
    this->frames_rotating = 0.0f;
    this->frames_standstill = 0.0f;
    this->crash = false;
}

vector<float> Car::sense(const sf::Image& mapImage){
    this->sensor.update(this->get_position(), this->get_angle(), mapImage);
    return this->sensor.get_distances();
}

float Car::get_angle(){
    return this->angle;
}

void Car::draw(sf::RenderWindow &window, sf::Color color){
        sf::RectangleShape car(sf::Vector2f(this->width, this->height));
        car.setFillColor(color);
        sf::Vector2f center(car.getSize().x / 2.0, car.getSize().y / 2.0f);
        car.setOrigin(center);
        car.setRotation(angle);
        car.setPosition(this->x, this->y);
        window.draw(car);

        this->sensor.draw(window);
    }
void Car::update(bool forward, bool backward, bool left, bool right,const sf::Image& mapImage){
    if ( this->crash) return;
    if  ( forward ) {
        this->speed += this->accelerate;
    }
    if ( backward ) {
        this->speed -= this->accelerate;
    }

    if ( this->speed > this->max_speed)
        this->speed = this->max_speed;

    if ( this->speed < -this->max_speed/2)
        speed = -this->max_speed/2;
    
    if ( this->speed > 0 )
        this->speed -= this->fiction;
    if ( this->speed < 0)
        this->speed += this->fiction;
    
    if ( abs(this->speed) < this->fiction)
        this->speed = 0.0f;
    

    float flip = ( this->speed >= 0) ? 1.0f : -1.0f;
    if ( left ){
        this->angle -= this->steer * flip;
    }
    if ( right){
        this->angle += this->steer * flip;
    }

    this->x += sin(this->angle* M_PI / 180.0f) * this->speed;
    this->y -= cos(this->angle * M_PI / 180.0f) * this->speed;


}

void Car::update_ai(const sf::Image& mapImage){
    if ( this->crash) return;
    vector<float> rays_distances =  this->sense(mapImage);      
    vector<float> outputs = nn.feedforward(rays_distances);
    // interpret outputs as actions
    bool forward = outputs[0] > 0.5f;
    bool backward = outputs[1] > 0.5f;
    bool left = outputs[2] > 0.5f;
    bool right = outputs[3] > 0.5f;
    
    if ( forward && backward){
        forward = false;
        backward = false;
    }
    if ( left && right){
        left = false;
        right = false;
    }
    this->update(forward, backward, left, right, mapImage);
        
    this->fitness += this->speed;
        
    if ( abs(this->speed) <= 0.4f){
        this->frames_standstill++;
        if ( this->frames_standstill > 180){
            this->crash = true;
        }
    }
    else{
        this->frames_standstill = 0.0f;
    }

    if ( (left || right) && this->speed < 0.3f){
        this->frames_rotating ++;
        if ( this->frames_rotating > 240){
            this->crash = true;
        }
    }
    else{
        this->frames_rotating = 0.0f;
    }
}

void Car::crossover(const Car& other){
    this->nn = this->nn.crossover(other.nn);
}

void Car::mutate(float mutation_rate){
    this->nn.mutate(mutation_rate);
}

void Car::save(const string& filename) const{
    this->nn.save(filename);
}

void Car::load(const string& filename){
    this->nn.load(filename);
}
