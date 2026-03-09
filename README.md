# Self-Driving Car with Neural Networks and Genetic Algorithm

A simple self-driving car simulation built from scratch in C++ using SFML. Cars learn to drive themselves using neural networks and genetic algorithms.

## How It Works

Cars start with random "brains" (neural networks). The ones that drive the furthest without crashing get to pass their genes to the next generation. Over time, they get better at driving!

### The Car
- Has sensors to detect walls
- Neural network decides steering and speed
- Crashes if it hits a wall

### The Evolution
- **Fitness**: How far the car travels
- **Selection**: Best cars become parents
- **Crossover**: Parents make baby cars
- **Mutation**: Random changes to keep things interesting

## Map Setup

- Window: 1280 x 720 pixels
- Black pixels = walls
- Use any image with the same size

## Running the Project

```bash
git clone https://github.com/phenomenal291/self-driving-car
cd self_driving_car/build
cmake .. && make && ./main
```

## What You Need

- C++ compiler (C++11 or newer)
- CMake
- SFML library

## Future Ideas

- Add more complex tracks
- Visualize the neural network
- Save/load the best cars
- Add speed indicators

