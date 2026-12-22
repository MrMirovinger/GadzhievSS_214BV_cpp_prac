#include "DynamicArray.h"
#include <utility>


void showArray(DynamicArray<int> array) {
    std::cout << "Внутри функции: " << array << '\n';
    std::cout << "Адрес данных в функции: " << array.begin() << '\n';
}

int main() {
    try {
        DynamicArray<int> a(3);
        a[0] = 10;
        a[1] = 20;
        a[2] = 30;

        DynamicArray<int> b(1);
        b = a;
        b[0] = 50;
        std::cout << "После копирующего присваивания и изменения b:\n";
        std::cout << "a: " << a << "\nb: " << b << '\n';

        DynamicArray<int>& same = a;
        a = same;
        std::cout << "Самоприсваивание a: " << a << '\n';

        DynamicArray<int> c(0);
        c = b = a;
        std::cout << "Цепочечное присваивание c = b = a: " << c << '\n';

        std::cout << "\nДо move-конструктора, адрес данных a: " << a.begin() << '\n';
        DynamicArray<int> moved(std::move(a));
        std::cout << "После move-конструктора, адрес данных moved: " << moved.begin() << '\n';
        std::cout << "a (пустой): [" << a << "]\n";
        std::cout << "moved: " << moved << '\n';

        b = std::move(moved);
        std::cout << "\nПосле move-присваивания b: " << b << '\n';
        std::cout << "moved (пустой): [" << moved << "]\n";
        std::cout << "Адрес данных b: " << b.begin() << '\n';

        DynamicArray<int>& sameB = b;
        b = std::move(sameB);
        std::cout << "После move-самоприсваивания b: " << b << '\n';

        std::cout << "\nПередача по значению без move:\n";
        std::cout << "Исходный адрес: " << b.begin() << '\n';
        showArray(b);
        std::cout << "b после вызова: " << b << '\n';

        std::cout << "\nПередача по значению с move:\n";
        std::cout << "Исходный адрес: " << b.begin() << '\n';
        showArray(std::move(b));
        std::cout << "b после вызова (пустой): [" << b << "]\n";

        b.addElement(77);
        std::cout << "Повторное использование b: " << b << '\n';
    } catch (const std::bad_alloc& error) {
        std::cerr << "Не удалось выделить память: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
