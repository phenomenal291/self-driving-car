#include "../include/Controller.h"

Controller::Controller() {
    this->forward = true;
    this->backward = false;
    this->left = false;
    this->right = false;
}

void Controller::update(bool forward, bool backward, bool left, bool right) {
    this->forward = forward;
    this->backward = backward;
    this->left = left;
    this->right = right;
}
