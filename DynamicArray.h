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
    T* arrayData;
    void freeMemory();
    void checkValue(const T& value) const;

public:

    class ElementReference {
    private:
        DynamicArray& array;
        int index;

    public:
        ElementReference(DynamicArray& array, int index) : array(array), index(index) {}

        operator T() const {
            return array.getElement(index);
        }

        ElementReference& operator=(T value) {
            array.setElement(index, value);
            return *this;
        }

        ElementReference& operator=(const ElementReference& other) {
            return *this = static_cast<T>(other);
        }

        friend std::ostream& operator<<(std::ostream& output, const ElementReference& element) {
            return output << static_cast<T>(element);
        }
    };

    explicit DynamicArray(int count);
    DynamicArray(const DynamicArray& otherArray);
    DynamicArray& operator=(const DynamicArray& otherArray);
    DynamicArray(DynamicArray&& otherArray) noexcept;
    DynamicArray& operator=(DynamicArray&& otherArray) noexcept;
    ~DynamicArray();

    void printArray() const;
    void setElement(int index, T value);
    T getElement(int index) const;
    void addElement(T value);
    void addArrays(const DynamicArray& otherArray);
    void subtractArrays(const DynamicArray& otherArray);

    ElementReference operator[](int index);
    const T& operator[](int index) const;

    bool operator==(const DynamicArray& otherArray) const;
    bool operator!=(const DynamicArray& otherArray) const;

    DynamicArray& operator+=(const DynamicArray& otherArray);
    DynamicArray& operator-=(const DynamicArray& otherArray);
    DynamicArray& operator+=(T value);
    DynamicArray& operator-=(T value);

    T* begin();
    T* end();
    const T* begin() const;
    const T* end() const;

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
