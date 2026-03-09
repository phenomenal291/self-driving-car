#include "../include/nn.h"
#include "../include/utils.h"
#include <random>
Matrix::Matrix(){
    rows = 5;
    cols = 5;
    this->data = vector<float>(this->rows * this->cols, 0);
}

Matrix::Matrix(int n){
    this->cols = n;
    this->rows = 1;
    this->data = vector<float>(n, 0);
}

Matrix::Matrix(int rows, int cols){
    this->rows = rows;
    this->cols = cols;
    this->data = vector<float>(this->rows * this->cols, 0);
}

int Matrix::get_rows() const{
    return this->rows;
}

int Matrix::get_cols() const{
    return this->cols;
}

float& Matrix::operator()(int i, int j){
    return this->data[i * cols + j];
}

const float& Matrix::operator()(int i, int j) const{
    return this->data[i * cols + j];
}


const float& Matrix::operator()(int i) const{
    return  this->data[i];
}

float& Matrix::operator()(int i){
    return  this->data[i];
}

Matrix Matrix::operator+ (const Matrix& other) const{

    if ( this->rows != other.rows || this->cols != other.cols)
        throw invalid_argument("Matrix must have the same size");

    Matrix res = Matrix(this->rows, this->cols);

    for ( int i = 0 ; i < rows; i++){
        for ( int j = 0; j < cols; j++){
            int index = i * cols + j;
            res(i,j) = this->data[index] + other.data[index];
        }
    }
    return res;
}

Matrix Matrix::add(const Matrix& other) const{
    if ( this->rows != other.rows || this->cols != other.cols)
        throw invalid_argument("Matrix must have the same size");

    Matrix res = Matrix(this->rows, this->cols);

    for ( int i = 0 ; i < rows; i++){
        for ( int j = 0; j < cols; j++){
            int index = i * cols + j;
            res(i,j) = this->data[index] + other.data[index];
        }
    }
    return res;
}

Matrix Matrix::operator* (const Matrix& other) const{

    if ( this->cols != other.rows ){
        cout << this->rows << "x" << this->cols << " * " << other.rows << "x" << other.cols << endl;
        throw invalid_argument("Can not implement Matrix Multiplication");
    }

    Matrix res = Matrix( this->rows, other.cols);

    for ( int i = 0; i < this->rows; i++){
        for ( int j = 0; j < other.cols; j++){
            
            for ( int k = 0; k < this->cols; k++){
                res(i,j) += this->data[i * this->cols + k] * other.data[k * other.cols + j];
            }
        }
    }
    return res;
}

int  Matrix::size() const{
    return this->data.size();
}

void Matrix::randomize(){
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<float> dist(-1.0f, 1.0f);
    
    for ( int i = 0 ; i < this->data.size(); i++){
        this->data[i] = dist(gen);
    }
}

Matrix Matrix::sigmoid(const Matrix& matrix){
    Matrix res = Matrix(matrix.rows, matrix.cols);
    for ( int i = 0; i < matrix.data.size(); i++){
        res.data[i] = ::sigmoid(matrix.data[i]);
    }
    return res;
}

static Matrix toMatrix(vector<float> v) {
    Matrix mat = Matrix(v.size(), 1);
    for ( int i = 0; i < v.size(); i++)
        mat(i,0) = v[i];
    return mat;
}

vector<float> Matrix::toVector() const{
    return this->data;
}

NeuralNetwork::NeuralNetwork(){
    this->input_cnt = 5;
    this->output_cnt = 4;
    this->hidden_cnt = 3;
    this->inputs =  Matrix(input_cnt);
    this->outputs = Matrix(output_cnt);
    this->hidden = Matrix(hidden_cnt);

    this->W1 = Matrix(hidden_cnt, input_cnt);
    this->B1 = Matrix(hidden_cnt,1);
    this->W2 = Matrix(output_cnt, hidden_cnt);
    this->B2 = Matrix(output_cnt,1);

    this->W1.randomize();
    this->B1.randomize();
    this->W2.randomize();
    this->B2.randomize();
}

NeuralNetwork::NeuralNetwork(int input_cnt, int output_cnt, int hidden_cnt){
    this->input_cnt = input_cnt;
    this->output_cnt = output_cnt;
    this->hidden_cnt = hidden_cnt;
    this->inputs =  Matrix(input_cnt,1);
    this->outputs = Matrix(output_cnt);
    this->hidden = Matrix(hidden_cnt);

    this->W1 = Matrix(hidden_cnt, input_cnt);
    this->B1 = Matrix(hidden_cnt,1);
    this->W2 = Matrix(output_cnt, hidden_cnt);
    this->B2 = Matrix(output_cnt,1);

    this->W1.randomize();
    this->B1.randomize();
    this->W2.randomize();
    this->B2.randomize();
}

NeuralNetwork::~NeuralNetwork(){
    // nothing to do
    //
}
vector<float> NeuralNetwork::feedforward(vector<float> input_vec){

    this->inputs = toMatrix(input_vec);

    Matrix hidden_mat = this->W1 * this->inputs;
    hidden_mat = hidden_mat + this->B1;
    hidden_mat = Matrix::sigmoid(hidden_mat);
    
    Matrix outputs_mat = this->W2 * hidden_mat;
    outputs_mat = outputs_mat + this->B2;
    outputs_mat = Matrix::sigmoid(outputs_mat);

    return outputs_mat.toVector();
}

Matrix crossoverHelper(const Matrix& m1, const Matrix& m2){
    Matrix mat = Matrix(m1.get_rows(), m1.get_cols());
    for ( int i = 0 ; i < m1.size(); i++){
        mat(i) = (rand() % 2 == 0) ? m1(i) : m2(i);
    }
    return mat;
}
NeuralNetwork NeuralNetwork::crossover(const NeuralNetwork& other) const{

    NeuralNetwork child = NeuralNetwork(this->input_cnt, this->output_cnt, this->hidden_cnt);

    child.W1 = crossoverHelper(this->W1, other.W1);
    child.B1 = crossoverHelper(this->B1, other.B1);
    child.W2 = crossoverHelper(this->W2, other.W2);
    child.B2 = crossoverHelper(this->B2, other.B2);
    return child;
}

void mutateHelper( Matrix& mat, float mutation_rate){
    for ( int i = 0; i < mat.size(); i++){
        float r = (float)rand() / RAND_MAX;
        if ( r < mutation_rate){
            float mutation = ( (float)rand() / RAND_MAX) * 2 - 1;
            mat(i) = mat(i) + mutation;
        }
    }
}
void NeuralNetwork::mutate(float mutation_rate){
    mutateHelper(this->W1, mutation_rate);
    mutateHelper(this->B1, mutation_rate);
    mutateHelper(this->W2, mutation_rate);
    mutateHelper(this->B2, mutation_rate);
}

void saveHelper(const Matrix& mat, ofstream& file){
    for ( int i = 0; i < mat.size(); i++){
        file << mat(i) << " ";
    }
    file << endl;
}

void NeuralNetwork::save(const string& filename) const{

    ofstream file(filename);
    if ( !file.is_open()){
        cerr << "Could not open file for saving: " << filename << endl;
        return;
    }
    saveHelper(this->W1, file);
    saveHelper(this->B1, file);
    saveHelper(this->W2, file);
    saveHelper(this->B2, file);
}

void loadHelper(Matrix& mat, ifstream& file){
    for ( int i = 0; i < mat.size(); i++){
        file >> mat(i);
    }
}
void NeuralNetwork::load(const string& filename){

    ifstream file(filename);
    if ( !file.is_open()){
        cerr << "Could not open file for loading: " << filename << endl;
        return;
    }
    loadHelper(this->W1, file);
    loadHelper(this->B1, file);
    loadHelper(this->W2, file);
    loadHelper(this->B2, file);
}
