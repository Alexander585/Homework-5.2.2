// homework 5.2.2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <stdexcept>

class smart_array {
private:
    int* data;
    size_t size;
    size_t capacity;

public:
  
    smart_array(size_t initial_capacity) : size(0), capacity(initial_capacity) {
        data = new int[capacity];
    }

    smart_array(const smart_array& other)
        : size(other.size), capacity(other.capacity) {
        data = new int[capacity];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

 
    smart_array& operator=(const smart_array& other) {
       
        if (this == &other) {
            return *this;
        }

        delete[] data;

        size = other.size;
        capacity = other.capacity;

        data = new int[capacity];

        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }

        return *this;
    }

    ~smart_array() {
        delete[] data;
    }

    void add_element(int value) {
        if (size >= capacity) {
            size_t new_capacity = capacity * 2;
            int* new_data = new int[new_capacity];

            for (size_t i = 0; i < size; ++i) {
                new_data[i] = data[i];
            }

            delete[] data;
            data = new_data;
            capacity = new_capacity;
        }

        data[size] = value;
        ++size;
    }

    int get_element(size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Индекс выходит за границы массива");
        }
        return data[index];
    }

    void print() const {
        std::cout << "[";
        for (size_t i = 0; i < size; ++i) {
            std::cout << data[i];
            if (i < size - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }
};
int main() {
    setlocale(LC_ALL, "RUS");

    std::cout << "Конструктор копирования" << std::endl;
    smart_array arr1(3);
    arr1.add_element(10);
    arr1.add_element(20);
    arr1.add_element(30);

    smart_array arr2 = arr1;  
    std::cout << "arr1: "; arr1.print();
    std::cout << "arr2 (копия arr1): "; arr2.print();

    arr2.add_element(40);
    std::cout << "\nПосле добавления 40 в arr2:" << std::endl;
    std::cout << "arr1: "; arr1.print();
    std::cout << "arr2: "; arr2.print();

    std::cout << "\nОператор присваивания" << std::endl;
    smart_array arr3(2);
    arr3.add_element(100);
    arr3.add_element(200);
    std::cout << "arr3: "; arr3.print();

    arr3 = arr1;  
    std::cout << "После arr3 = arr1:" << std::endl;
    std::cout << "arr1: "; arr1.print();
    std::cout << "arr3: "; arr3.print();

    std::cout << "\nСамоприсваивание" << std::endl;
    arr3 = arr3;  
    std::cout << "arr3 после arr3 = arr3: "; arr3.print();

    return 0;
}