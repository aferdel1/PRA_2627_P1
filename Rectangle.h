#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <iostream>
#include "Shape.h"
#include "Point2D.h"

class Rectangle : public Shape{

  private:
    static bool check(Point2D* vertices);

  protected:
    Point2D* vs;  //Vertices v0, v1, v2, v3

  public:
    static int const N_VERTICES = 4;

    //Constructors
    Rectangle();
    Rectangle(std::string color, Point2D* vertices);
    Rectangle(const Rectangle &r);

    //Destructor
    ~Rectangle();

    //Getters and setters
    Point2D get_vertex(int ind) const;
    Point2D operator[](int ind) const;
    virtual void set_vertices(Point2D* vertices);

    Rectangle& operator=(const Rectangle &r);

    double area() const override;
    double perimeter() const override;
    void translate(double incX, double incY) override;
    void print() override;

    friend std::ostream& operator<<(std::ostream &out, const Rectangle &r);
};
#endif
