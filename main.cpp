#include "DynamicArray.h"

int main() {
    try {
        DynamicArray<int> a(3);
        a[0] = 10;
        a[1] = 20;
        a[2] = 30;
        std::cout << "Массив a: " << a << '\n';
        std::cout << "Элемент a[1]: " << a[1] << '\n';

        DynamicArray<int> b(2);
        b[0] = 1;
        b[1] = 2;

        DynamicArray<int> copy(a);
        std::cout << std::boolalpha;
        std::cout << "a == copy: " << (a == copy) << '\n';
        std::cout << "a != b: " << (a != b) << '\n';

        a += b;
        std::cout << "a += b: " << a << '\n';
        a -= b;
        std::cout << "a -= b: " << a << '\n';

        a += 5;
        std::cout << "a += 5: " << a << '\n';
        a -= 5;
        std::cout << "a -= 5: " << a << '\n';



        const DynamicArray<int>& constArray = a;
        std::cout << "Чтение через const-итераторы: ";
        for (const auto& x : constArray) {
            std::cout << x << " ";
        }
        std::cout << '\n';

        for (auto& x : a) {
            x += 1;
        }
        std::cout << "После изменения через итераторы: " << a << '\n';

        try {
            a[3] = 10;
        } catch (const std::out_of_range& error) {
            std::cout << "out_of_range: " << error.what() << '\n';
        }

        try {
            a[0] = 150;
        } catch (const std::invalid_argument& error) {
            std::cout << "invalid_argument: " << error.what() << '\n';
        }

        std::cout << "Массив после проверок: " << a << '\n';
    } catch (const std::bad_alloc& error) {
        std::cerr << "Не удалось выделить память: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
