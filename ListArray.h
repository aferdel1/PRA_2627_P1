#ifndef LISTARRAY_H
#define LISTARRAY_H

#include <ostream>
#include <stdexcept>
#include "List.h"

template <typename T>
class ListArray : public List<T> {

    private:
        T* arr;   //Pointer to the array
        int max;  //Current size of the array
        int n;    //Number of elements
        static const int MINSIZE = 2;

        void resize(int new_size){
            T* aux = new T[new_size];
            for (int i = 0; i < this->n; i++){
                aux[i] = this->arr[i];
            }
            delete[] this->arr;
            this->arr = aux;
            this->max = new_size;
        };

    public:

        //Constructor
        ListArray(){
            this->arr = new T[MINSIZE];
            this->max = MINSIZE;
            this->n = 0;
        };

        //Destructor
        ~ListArray() override{
            delete[] this->arr;
        };

        void insert(int pos, T e) override{
            if (pos < 0 || pos > this->n){
                throw std::out_of_range("Posición inválida!");
            }
            if (this->n == this->max){
                resize(this->max * 2);
            }
            for (int i = this->n; i > pos; i--){
                this->arr[i] = this->arr[i - 1];
            }
            this->arr[pos] = e;
            this->n++;
        };

        void append(T e) override{ insert(this->n, e);};

        void prepend(T e) override{ insert(0, e);};

        T remove(int pos) override{
            if (pos < 0 || pos > this->n - 1){
                throw std::out_of_range("Posición inválida!");
            }
            T e = this->arr[pos];
            for (int i = pos; i < this->n - 1; i++){
                this->arr[i] = this->arr[i + 1];
            }
            this->n--;
            if (this->max / 2 >= MINSIZE && this->n <= this->max / 4){
                resize(this->max / 2);
            }
            return e;
        };

        T get(int pos) override{
            if (pos < 0 || pos > this->n - 1){
                throw std::out_of_range("Posición inválida!");
            }
            return this->arr[pos];
        };

        int search(T e) override{
            for (int i = 0; i < this->n; i++){
                if (this->arr[i] == e){
                    return i;
                }
            }
            return -1;
        };

        bool empty() override{ return this->n == 0;};

        int size() override{ return this->n;};

        T operator[](int pos){
            return get(pos);
        };

        friend std::ostream& operator<<(std::ostream &out, ListArray<T> &list){
            out << "List => [";
            if (list.n > 0){
                out << "\n";
                for (int i = 0; i < list.n; i++){
                    out << "  " << list.arr[i] << "\n";
                }
            }
            out << "]";
            return out;
        };

};

#endif
