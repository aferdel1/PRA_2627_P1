#include "Circle.h"
#include <cmath>
#include <stdexcept>

const double PI = 3.141592;

//Constructors
Circle::Circle() : Shape(){
    this->center = Point2D(0, 0);
    this->radius = 1;
};

Circle::Circle(std::string color, Point2D center, double radius) : Shape(color){
    this->center = center;
    set_radius(radius);
};

Point2D Circle::get_center() const{ return this->center;};

void Circle::set_center(Point2D p){
    this->center = p;
};

double Circle::get_radius() const{ return this->radius;};

void Circle::set_radius(double r){
    if (r < 0){
        throw std::invalid_argument("Radius can not be negative!");
    }
    this->radius = r;
};

double Circle::area() const{
    return PI * pow(this->radius, 2);
};

double Circle::perimeter() const{
    return 2 * PI * this->radius;
};

void Circle::translate(double incX, double incY){
    this->center.x += incX;
    this->center.y += incY;
};

void Circle::print(){
    std::cout << *this << std::endl;
};

std::ostream& operator<<(std::ostream &out, const Circle &c){
    out << "[Circle: color = " << c.color << "; center = " << c.center << "; radius = " << c.radius << "]";
    return out;
};
