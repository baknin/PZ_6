#include <iostream>
#include <windows.h>
#include <exception>

class DynamicArray {
private:
    int* data;
    int size;

public:
    // конструктор
    DynamicArray(int arrSize) {
        if (arrSize < 0) {
            std::cout << "Ошибка: размер не может быть отрицательным" << std::endl;
            size = 0;
            data = nullptr;
            return;
        }
        size = arrSize;
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = 0;
        }
    }

    // конструктор копирования
    DynamicArray(const DynamicArray& other) {
        size = other.size;
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    ~DynamicArray() {
        delete[] data;
    }

    // сеттер
    void setValue(int index, int value) {
    if (index < 0 || index >= size) {
        throw std::out_of_range("Индекс выходит за границы массива");
    }
    if (value < -100 || value > 100) {
        throw std::invalid_argument("Значение выходит за диапазон [-100, 100]");
    }
    data[index] = value;
}

    // геттер
    int getValue(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Индекс выходит за границы массива");
        }
        return data[index];
    }

    // вывод в консоль
    void print() {
        for (int i = 0; i < size; i++) {
            std::cout << getValue(i) << " ";
        }
        std::cout << std::endl;
    }

    // добавление значения в конец
    void addValue(int value) {
        if (value < -100 || value > 100) {
            throw std::invalid_argument("Значение выходит за диапазон [-100, 100]");
        }
        else {
            int* newData = new int[size + 1];
            for (int i = 0; i < size; i++) newData[i] = data[i];
            newData[size] = value;
            delete[] data;
            data = newData;
            size++;
        }

    }

    // сложение массивов
    DynamicArray add(const DynamicArray& other) const {
        int maxSize = (size > other.size) ? size : other.size;
        DynamicArray result(maxSize);
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? getValue(i) : 0;
            int val2 = (i < other.size) ? other.getValue(i) : 0;
            result.setValue(i, val1 + val2);
        }
        return result;
    }

    // вычитание массивов
    DynamicArray subtract(const DynamicArray& other) const {
        int maxSize = (size > other.size) ? size : other.size;
        DynamicArray result(maxSize);
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? getValue(i) : 0;
            int val2 = (i < other.size) ? other.getValue(i) : 0;
            result.setValue(i, val1 - val2);
        }
        return result;
    }

    // геттер для размера
    int getSize() const {
        return size;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    try {
        DynamicArray arr(5);
        arr.setValue(10, 150);  // исключение
    }
    catch (const std::out_of_range& e) {
        std::cerr << "Ошибка диапазона: " << e.what() << std::endl;
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Неверный аргумент: " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "Неизвестная ошибка" << std::endl;
    }
    
    return 0;
}
