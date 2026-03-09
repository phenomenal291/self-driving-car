#include "main.h"

class Controller{

    bool forward, backward, left, right;
public:
    Controller();
    
    void update(bool forward, bool backward, bool left, bool right);

};

