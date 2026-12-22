#include "DynamicArray.h"
#include <string>
using namespace std;

int main() {
    try {
        DynamicArray<int> firstArray(2);
        DynamicArray<int> secondArray(2);
        firstArray.setElement(0, 1);
        firstArray.setElement(1, 2);
        secondArray.setElement(0, 4);
        secondArray.setElement(1, 6);

        std::cout << "Массив firstArray: " << firstArray << '\n';
        std::cout << "Массив secondArray: " << secondArray << '\n';
        double distance = firstArray.distanceTo(secondArray); 
        std::cout << "Расстояние: " << distance << '\n';

        DynamicArray<double> fractions(1);
        fractions.setElement(0, 150.5);
        std::cout << "Для double ограничение не действует: " << fractions << '\n'; 
        
        DynamicArray<string> words(1);
        words.setElement(0, "Текст 1");
        words.addElement("Текст 2");
        std::cout << "Строки: " << words << '\n';

        try {
            firstArray.setElement(0, 150);
        } catch (const std::invalid_argument& error) {
            std::cout << "invalid_argument: " << error.what() << '\n';
        }

        DynamicArray<int> copy(firstArray);
        copy.addElement(77);
        std::cout << "Копия: " << copy << ", исходный массив: " << firstArray << '\n';
        try {
            firstArray.distanceTo(copy);
        } catch (const std::invalid_argument& error) {
            std::cout << "invalid_argument: " << error.what() << '\n';
        }

        DynamicArray<std::string> otherWords(words);
        try {
            words.distanceTo(otherWords);
        } catch (const std::bad_typeid&) {
            std::cout << "bad_typeid: расстояние можно вычислить только для чисел.\n";
        }
    } catch (const std::bad_alloc& error) {
        std::cerr << "Не удалось выделить память: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
