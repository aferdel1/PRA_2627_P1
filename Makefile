all : bin/testNode bin/testListArray bin/testListLinked bin/testPoint2D bin/testCircle bin/testRectangle bin/testSquare bin/testDrawing

# --- Parte 1: lista genérica (solo cabeceras) ---
bin/testNode : testNode.cpp Node.h
	mkdir -p bin
	g++ -o bin/testNode testNode.cpp

bin/testListArray : testListArray.cpp ListArray.h List.h
	mkdir -p bin
	g++ -o bin/testListArray testListArray.cpp

bin/testListLinked : testListLinked.cpp ListLinked.h List.h Node.h
	mkdir -p bin
	g++ -o bin/testListLinked testListLinked.cpp

# --- Parte 2: figuras ---
Point2D.o : Point2D.cpp Point2D.h
	g++ -c Point2D.cpp

Shape.o : Shape.cpp Shape.h Point2D.h
	g++ -c Shape.cpp

Circle.o : Circle.cpp Circle.h Shape.h Point2D.h
	g++ -c Circle.cpp

Rectangle.o : Rectangle.cpp Rectangle.h Shape.h Point2D.h
	g++ -c Rectangle.cpp

Square.o : Square.cpp Square.h Rectangle.h Shape.h Point2D.h
	g++ -c Square.cpp

Drawing.o : Drawing.cpp Drawing.h List.h ListArray.h Shape.h Circle.h Square.h Rectangle.h Point2D.h
	g++ -c Drawing.cpp

testPoint2D.o : testPoint2D.cpp Point2D.h
	g++ -c testPoint2D.cpp

testCircle.o : testCircle.cpp Circle.h Shape.h Point2D.h
	g++ -c testCircle.cpp

testRectangle.o : testRectangle.cpp Rectangle.h Shape.h Point2D.h
	g++ -c testRectangle.cpp

testSquare.o : testSquare.cpp Square.h Rectangle.h Shape.h Point2D.h
	g++ -c testSquare.cpp

testDrawing.o : testDrawing.cpp Drawing.h List.h ListArray.h Circle.h Rectangle.h Square.h Shape.h Point2D.h
	g++ -c testDrawing.cpp

bin/testPoint2D : testPoint2D.o Point2D.o
	mkdir -p bin
	g++ -o bin/testPoint2D testPoint2D.o Point2D.o

bin/testCircle : testCircle.o Circle.o Shape.o Point2D.o
	mkdir -p bin
	g++ -o bin/testCircle testCircle.o Circle.o Shape.o Point2D.o

bin/testRectangle : testRectangle.o Rectangle.o Shape.o Point2D.o
	mkdir -p bin
	g++ -o bin/testRectangle testRectangle.o Rectangle.o Shape.o Point2D.o

bin/testSquare : testSquare.o Square.o Rectangle.o Shape.o Point2D.o
	mkdir -p bin
	g++ -o bin/testSquare testSquare.o Square.o Rectangle.o Shape.o Point2D.o

bin/testDrawing : testDrawing.o Drawing.o Square.o Rectangle.o Circle.o Shape.o Point2D.o
	mkdir -p bin
	g++ -o bin/testDrawing testDrawing.o Drawing.o Square.o Rectangle.o Circle.o Shape.o Point2D.o

clean:
	rm -rf *.o *.gch *.pch bin

test: all
	./bin/testNode
	./bin/testListArray
	./bin/testListLinked
	./bin/testPoint2D
	./bin/testCircle
	./bin/testRectangle
	./bin/testSquare
	./bin/testDrawing
