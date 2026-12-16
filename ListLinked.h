#ifndef LIST_LINKED_H
#define LIST_LINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {

    private:
        Node<T>* first;  //First node of the list
        int n;           //Number of elements

    public:

        //Constructor
        ListLinked(){
            this->first = nullptr;
            this->n = 0;
        };

        //Destructor
        ~ListLinked() override{
            while (this->first != nullptr){
                Node<T>* aux = this->first->next;
                delete this->first;
                this->first = aux;
            }
        };

        void insert(int pos, T e) override{
            if (pos < 0 || pos > this->n){
                throw std::out_of_range("Posición inválida!");
            }
            if (pos == 0){
                this->first = new Node<T>(e, this->first);
            }
            else{
                Node<T>* prev = this->first;
                for (int i = 0; i < pos - 1; i++){
                    prev = prev->next;
                }
                prev->next = new Node<T>(e, prev->next);
            }
            this->n++;
        };

        void append(T e) override{ insert(this->n, e);};

        void prepend(T e) override{ insert(0, e);};

        T remove(int pos) override{
            if (pos < 0 || pos > this->n - 1){
                throw std::out_of_range("Posición inválida!");
            }
            Node<T>* aux;
            if (pos == 0){
                aux = this->first;
                this->first = aux->next;
            }
            else{
                Node<T>* prev = this->first;
                for (int i = 0; i < pos - 1; i++){
                    prev = prev->next;
                }
                aux = prev->next;
                prev->next = aux->next;
            }
            T e = aux->data;
            delete aux;
            this->n--;
            return e;
        };

        T get(int pos) override{
            if (pos < 0 || pos > this->n - 1){
                throw std::out_of_range("Posición inválida!");
            }
            Node<T>* aux = this->first;
            for (int i = 0; i < pos; i++){
                aux = aux->next;
            }
            return aux->data;
        };

        int search(T e) override{
            Node<T>* aux = this->first;
            int pos = 0;
            while (aux != nullptr){
                if (aux->data == e){
                    return pos;
                }
                aux = aux->next;
                pos++;
            }
            return -1;
        };

        bool empty() override{ return this->n == 0;};

        int size() override{ return this->n;};

        T operator[](int pos){
            return get(pos);
        };

        friend std::ostream& operator<<(std::ostream &out, ListLinked<T> &list){
            out << "List => [";
            if (list.n > 0){
                out << "\n";
                Node<T>* aux = list.first;
                while (aux != nullptr){
                    out << "  " << aux->data << "\n";
                    aux = aux->next;
                }
            }
            out << "]";
            return out;
        };

};

#endif
