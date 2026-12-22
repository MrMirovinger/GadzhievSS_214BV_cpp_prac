template <typename T>
DynamicArray<T>::DynamicArray(int count) { 
    if (count < 0) {
        throw std::invalid_argument("Размер массива не может быть отрицательным.");
    }
    arraySize = count;
    arrayData = new T[arraySize]{};
}


template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& otherArray) {
    arraySize = otherArray.arraySize;
    arrayData = new T[arraySize];
    try {
        for (int i = 0; i < arraySize; i++) {
            arrayData[i] = otherArray.arrayData[i];
        }
    } catch (...) { 
        delete[] arrayData;
        throw;
    }
}

template <typename T>
void DynamicArray<T>::freeMemory() {
    delete[] arrayData;
    arrayData = nullptr;
    arraySize = 0;
}

template <typename T>
DynamicArray<T>::~DynamicArray() {
    freeMemory();
}

template <typename T>
void DynamicArray<T>::printArray() const {
    for (int i = 0; i < arraySize; i++) {
        std::cout << arrayData[i] << " ";
    }
    std::cout << std::endl;
}

template <typename T>
void DynamicArray<T>::checkValue(const T& value) const {
    if constexpr (std::is_integral_v<T>) {
        double numericValue = value;
        if (numericValue < -100 || numericValue > 100) {
            throw std::invalid_argument("Значение должно быть от -100 до 100.");
        }
    }
}

template <typename T>
void DynamicArray<T>::setElement(int index, T value) {
    if (index < 0 || index >= arraySize) {
        throw std::out_of_range("Индекс вне массива.");
    }
    checkValue(value);
    arrayData[index] = value;
}

template <typename T>
T DynamicArray<T>::getElement(int index) const {
    if (index < 0 || index >= arraySize) {
        throw std::out_of_range("Индекс вне массива.");
    }
    return arrayData[index];
}

template <typename T>
void DynamicArray<T>::addElement(T value) {
    checkValue(value);
    int newSize = arraySize + 1;
    T* newArray = new T[newSize];
    try {
        for (int i = 0; i < arraySize; i++) {
            newArray[i] = arrayData[i];
        }
        newArray[arraySize] = value;
    } catch (...) {
        delete[] newArray;
        throw;
    }
    freeMemory();
    arrayData = newArray;
    arraySize = newSize;
}

template <typename T>
void DynamicArray<T>::addArrays(const DynamicArray& otherArray) {
    for (int i = 0; i < arraySize && i < otherArray.arraySize; i++) {
        arrayData[i] += otherArray.arrayData[i];
    }
}

template <typename T>
void DynamicArray<T>::subtractArrays(const DynamicArray& otherArray) {
    for (int i = 0; i < arraySize && i < otherArray.arraySize; i++) {
        arrayData[i] -= otherArray.arrayData[i];
    }
}

template <typename T>
double DynamicArray<T>::distanceTo(const DynamicArray& otherArray) const {
    if constexpr (std::is_arithmetic_v<T>) { 
        if (arraySize != otherArray.arraySize) {
            throw std::invalid_argument("Размеры массивов должны совпадать.");
        }
        double sumOfSquares = 0;
        for (int i = 0; i < arraySize; i++) {
            double firstValue = arrayData[i];
            double secondValue = otherArray.arrayData[i];
            double difference = firstValue - secondValue;
            sumOfSquares += difference * difference;
        }
        return std::sqrt(sumOfSquares);
    } else {
        throw std::bad_typeid();
    }
}
