#include "Rectangle.h"
#include <stdexcept>

bool Rectangle::check(Point2D* vertices){
    double d01 = Point2D::distance(vertices[0], vertices[1]);
    double d12 = Point2D::distance(vertices[1], vertices[2]);
    double d23 = Point2D::distance(vertices[2], vertices[3]);
    double d30 = Point2D::distance(vertices[3], vertices[0]);
    return d01 == d23 && d12 == d30;
};

//Constructors
Rectangle::Rectangle() : Shape(){
    this->vs = new Point2D[N_VERTICES];
    this->vs[0] = Point2D(-1, 0.5);
    this->vs[1] = Point2D(1, 0.5);
    this->vs[2] = Point2D(1, -0.5);
    this->vs[3] = Point2D(-1, -0.5);
};

Rectangle::Rectangle(std::string color, Point2D* vertices) : Shape(color){
    if (!check(vertices)){
        throw std::invalid_argument("Provided vertices do not build a valid rectangle!");
    }
    this->vs = new Point2D[N_VERTICES];
    for (int i = 0; i < N_VERTICES; i++){
        this->vs[i] = vertices[i];
    }
};

Rectangle::Rectangle(const Rectangle &r) : Shape(r.color){
    this->vs = new Point2D[N_VERTICES];
    for (int i = 0; i < N_VERTICES; i++){
        this->vs[i] = r.vs[i];
    }
};

//Destructor
Rectangle::~Rectangle(){
    delete[] this->vs;
};

Point2D Rectangle::get_vertex(int ind) const{
    if (ind < 0 || ind > N_VERTICES - 1){
        throw std::out_of_range("Invalid vertex index!");
    }
    return this->vs[ind];
};

Point2D Rectangle::operator[](int ind) const{
    return get_vertex(ind);
};

void Rectangle::set_vertices(Point2D* vertices){
    if (!check(vertices)){
        throw std::invalid_argument("Provided vertices do not build a valid rectangle!");
    }
    for (int i = 0; i < N_VERTICES; i++){
        this->vs[i] = vertices[i];
    }
};

Rectangle& Rectangle::operator=(const Rectangle &r){
    if (this != &r){
        this->color = r.color;
        for (int i = 0; i < N_VERTICES; i++){
            this->vs[i] = r.vs[i];
        }
    }
    return *this;
};

double Rectangle::area() const{
    return Point2D::distance(this->vs[0], this->vs[1]) * Point2D::distance(this->vs[1], this->vs[2]);
};

double Rectangle::perimeter() const{
    return 2 * (Point2D::distance(this->vs[0], this->vs[1]) + Point2D::distance(this->vs[1], this->vs[2]));
};

void Rectangle::translate(double incX, double incY){
    for (int i = 0; i < N_VERTICES; i++){
        this->vs[i].x += incX;
        this->vs[i].y += incY;
    }
};

void Rectangle::print(){
    std::cout << *this << std::endl;
};

std::ostream& operator<<(std::ostream &out, const Rectangle &r){
    out << "[Rectangle: color = " << r.color;
    for (int i = 0; i < Rectangle::N_VERTICES; i++){
        out << "; v" << i << " = " << r.vs[i];
    }
    out << "]";
    return out;
};
