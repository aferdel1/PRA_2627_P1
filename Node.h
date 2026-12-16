#ifndef NODE_H
#define NODE_H

#include <ostream>

template <typename T>
class Node {
    public:
        T data;         //Element stored in the node
        Node<T>* next;  //Next node (nullptr if it is the last one)

        //Constructor
        Node(T data, Node<T>* next = nullptr){
            this->data = data;
            this->next = next;
        };

        friend std::ostream& operator<<(std::ostream &out, const Node<T> &node){
            out << node.data;
            return out;
        };

};

#endif
