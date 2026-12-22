#pragma once
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <new>


template <typename T>
class DynamicArray {
private:
    int arraySize;
    T* arrayData; // тип данных
    void freeMemory();
    void checkValue(const T& value) const;

public:
    explicit DynamicArray(int count);
    DynamicArray(const DynamicArray& otherArray);
    DynamicArray& operator=(const DynamicArray&) = delete;
    ~DynamicArray();

    void printArray() const;
    void setElement(int index, T value);
    T getElement(int index) const;
    void addElement(T value);
    void addArrays(const DynamicArray& otherArray);
    void subtractArrays(const DynamicArray& otherArray);

    double distanceTo(const DynamicArray& otherArray) const;

    friend std::ostream& operator<<(std::ostream& output, const DynamicArray& array) { 
        for (int i = 0; i < array.arraySize; i++) {
            if (i > 0) output << " ";
            output << array.arrayData[i];
        }
        return output;
    }
};

#include "DynamicArray.tpp"