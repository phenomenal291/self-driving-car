#include "../include/main.h"
#include "../include/Car.h"
#include "../include/nn.h"
void main_car_test(){

    int X_start = 100;
    int Y_start = 30;
    float angle_start = 180.0f;
    Car car = Car( X_start, Y_start, 0.0f, 180.0f, 0.0f);
    NeuralNetwork nn = NeuralNetwork(5,4,3);
    sf::RenderWindow window(sf::VideoMode({1280, 720}), "SFML window");
    sf::Image image;
    if ( !image.loadFromFile("../maps/map1.png")){
        cout << "Error: loading image" << endl;
        return;
    }

    sf::Texture bgTexture;
    bgTexture.loadFromImage(image);
    sf::Sprite bgSprite(bgTexture);

    window.setFramerateLimit(60);

    while( window.isOpen()){

        window.clear();
        sf::Event event;

        while(window.pollEvent(event)){

            if ( event.type == sf::Event::EventType::Closed){
                window.close();
            }
            if ( event.type == sf::Event::KeyPressed){
                if ( event.key.code == sf::Keyboard::Key::Escape){
                    window.close();
                }
            }
        }

         bool forward = false, backward = false, left = false, right = false;
        if ( sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)){
            forward = true;
        }

        if ( sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)){
            backward = true;
        }

        if ( sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)){
            left = true;
        }

        if ( sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)){
            right = true;
        }
        

        vector<float> rays_distances =  car.sense(image);      
        
        vector<float> outputs = nn.feedforward(rays_distances);

        // display outputs to SFML window
        sf::Text text;
        sf::Font font;

        if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
            cout << "Error: loading font" << endl;
            return;
        }
        text.setFont(font);
        text.setCharacterSize(16);
        text.setFillColor(sf::Color::Black);
        text.setPosition(100, 100);
        string output_str = "Outputs: ";
        for ( float output : outputs){
            output_str += to_string(output) + " ";
        }
        text.setString(output_str);
        text.setPosition(10, 10);

        window.draw(bgSprite);
        window.draw(text);
        car.draw(window);
        if (!car.checkCollision(image, window)) 
            car.update(forward, backward, left, right, image);
        window.display();
    }

}

struct MapConfig{
    string name;
    
    int X_start;
    int Y_start;
    float angle_start;
    string map_image_path;
    
    MapConfig(string name, int X_start, int Y_start, float angle_start, string map_image_path):
        name(name), X_start(X_start), Y_start(Y_start), angle_start(angle_start), map_image_path(map_image_path) {}
};

void main_self_driving_car(){

    const int POPULATION_SIZE = 100;
    const int NUM_BEST_CARS = 2;
    const float MUTATION_RATE = 0.1f;
    MapConfig map1("Map 1", 100, 30, 180.0f, "../maps/map1.png");
    MapConfig map2("Map 2", 50, 50, 180.0f, "../maps/map2.png");
    vector<MapConfig> maps = {map1, map2};
    int map_index = 0;
    string filename = "best_car.txt";
    int generation_cnt = 0;

    sf::RenderWindow window(sf::VideoMode({1280, 720}), "SFML window");
    sf::Image image;
    if ( !image.loadFromFile(maps[map_index].map_image_path)){
        cout << "Error: loading image" << endl;
        return;
    }
    sf::Texture bgTexture;
    bgTexture.loadFromImage(image);
    sf::Sprite bgSprite(bgTexture);
    sf::Text info, key_info;
    sf::Font font;
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        cout << "Error: loading font" << endl;
        return;
    }
    info.setFont(font); key_info.setFont(font);
    info.setCharacterSize(16); key_info.setCharacterSize(16);
    info.setPosition(700, 700); key_info.setPosition(1100, 600);
    info.setFillColor(sf::Color::Black); key_info.setFillColor(sf::Color::Black);
    string info_str = "";
    string key_info_str = "ESC: Exit \nR: Restart \nS: Save best car \nL: Load best car \n1-" + to_string(maps.size()) + ": Change map";
    info.setString(info_str); key_info.setString(key_info_str);
    window.setFramerateLimit(60);

    vector<Car> cars(POPULATION_SIZE);
    for ( int i = 0; i < POPULATION_SIZE; i++){
        cars[i] = Car(maps[map_index].X_start, maps[map_index].Y_start, maps[map_index].angle_start);
    }
    vector<Car> best_cars(NUM_BEST_CARS);
    while( window.isOpen()){

        window.clear();
        window.draw(bgSprite);
        window.draw(info); window.draw(key_info);
        sf::Event event;

        while(window.pollEvent(event)){
            if ( event.type == sf::Event::EventType::Closed){
                window.close();
            }
            
            if ( event.type == sf::Event::KeyPressed){
                if ( event.key.code == sf::Keyboard::Key::Escape){
                    window.close();
                }
            }
            if ( event.type == sf::Event::KeyPressed){
                if ( event.key.code == sf::Keyboard::Key::S){

                    if ( best_cars[0].get_fitness() > 0){
                        best_cars[0].save(filename);
                    }
                }
            }
            if ( event.type == sf::Event::KeyPressed){
                if ( event.key.code == sf::Keyboard::Key::L){

                    best_cars[0].load(filename);
                }
            }
            if ( event.type == sf::Event::KeyPressed){
                if ( event.key.code == sf::Keyboard::Key::Num1){
                    map_index = 0;
                    if ( !image.loadFromFile(maps[map_index].map_image_path)){
                        cout << "Error: loading image" << endl;
                        return;
                    }
                    bgTexture.loadFromImage(image);
                    bgSprite.setTexture(bgTexture);
                    for ( int i = 0; i < POPULATION_SIZE; i++){
                        cars[i].restart(maps[map_index].X_start, maps[map_index].Y_start, maps[map_index].angle_start);
                    }
                }
            }
            if ( event.type == sf::Event::KeyPressed){
                if ( event.key.code == sf::Keyboard::Key::Num2){
                    map_index = 1;
                    if ( !image.loadFromFile(maps[map_index].map_image_path)){
                        cout << "Error: loading image" << endl;
                        return;
                    }
                    bgTexture.loadFromImage(image);
                    bgSprite.setTexture(bgTexture);
                    for ( int i = 0; i < POPULATION_SIZE; i++){
                        cars[i].restart(maps[map_index].X_start, maps[map_index].Y_start, maps[map_index].angle_start);
                    }
                }
            }
        }

        int crashed_count = 0;
        for ( int i = 0; i < POPULATION_SIZE; i++){
            if ( !cars[i].checkCollision(image, window)){
                cars[i].update_ai(image);
            }
            if ( i < NUM_BEST_CARS){
                cars[i].draw(window, sf::Color::Red);
            }
            else{
                cars[i].draw(window);
            }
            if ( cars[i].isCrash()){
                crashed_count++;
            }
        }
        bool all_crashed = true;
        for ( int i = 0; i < POPULATION_SIZE; i++){
            if ( !cars[i].isCrash()){
                all_crashed = false;
                break;
            }
        }
        if ( all_crashed || (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R) && crashed_count > 10) ){ 

            sort(cars.begin(), cars.end(), [](const Car& a, Car& b){
                return a.get_fitness() > b.get_fitness();
            });


            for ( int i = 0; i < POPULATION_SIZE; i++){
                if ( i < NUM_BEST_CARS){
                    best_cars[i] = cars[i];
                }
                else{
                    cars[i].crossover(cars[i % NUM_BEST_CARS]);
                    cars[i].mutate(MUTATION_RATE);
                }
                cars[i].restart(maps[map_index].X_start, maps[map_index].Y_start, maps[map_index].angle_start);
            }
                generation_cnt++;
        }

        info_str =  " Generation: " + to_string(generation_cnt) + " Best fitness: " + to_string(cars[0].get_fitness());
        info.setString(info_str);
        window.display();
    }
}
int main(){
    // main_car_test();
    main_self_driving_car();
    return 0;
}

