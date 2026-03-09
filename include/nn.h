#pragma once
#include "main.h"

class Matrix{

    int rows, cols;
    vector<float> data;
public:
    Matrix();
    Matrix(int n);
    Matrix(int rows, int cols);
    
    int get_rows() const;
    int get_cols() const;
    float& operator()(int i, int j);
    const float& operator()(int i, int j) const;

    const float& operator()(int i)const;

    float& operator()(int i);
    Matrix operator+ (const Matrix& other) const;
    Matrix add(const Matrix& other) const;
    Matrix operator* (const Matrix& other) const;
    
    int size() const;
    void randomize();
    static Matrix sigmoid(const Matrix& matrix);
    static Matrix toMatrix(vector<float> v);
    vector<float> toVector() const;
};

class NeuralNetwork{

    int input_cnt, hidden_cnt, output_cnt;
    Matrix inputs, outputs, hidden;
    Matrix W1, B1; // input to hidden layer
    Matrix W2, B2; // hidden to output layer
public:

    NeuralNetwork();
    NeuralNetwork(int input_cnt, int output_cnt, int hidden_cnt);
    ~NeuralNetwork();

    vector<float> feedforward(vector<float> input_vec);

    NeuralNetwork crossover(const NeuralNetwork& other) const;
    void mutate(float mutation_rate);
    void save(const string& filename) const;
    void load(const string& filename);
};
