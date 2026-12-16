#include "Drawing.h"

//Constructor
Drawing::Drawing(){
    this->shapes = new ListArray<Shape*>();
};

//Destructor
Drawing::~Drawing(){
    delete this->shapes;
};

void Drawing::add_front(Shape* shape){
    this->shapes->prepend(shape);
};

void Drawing::add_back(Shape* shape){
    this->shapes->append(shape);
};

void Drawing::print_all(){
    for (int i = 0; i < this->shapes->size(); i++){
        this->shapes->get(i)->print();
    }
};

double Drawing::get_area_all_circles(){
    double total = 0;
    for (int i = 0; i < this->shapes->size(); i++){
        Circle* c = dynamic_cast<Circle*>(this->shapes->get(i));
        if (c != nullptr){
            total += c->area();
        }
    }
    return total;
};

void Drawing::move_squares(double incX, double incY){
    for (int i = 0; i < this->shapes->size(); i++){
        Square* s = dynamic_cast<Square*>(this->shapes->get(i));
        if (s != nullptr){
            s->translate(incX, incY);
        }
    }
};
