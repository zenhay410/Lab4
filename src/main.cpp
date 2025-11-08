#include <iostream>
#include <memory>
#include "pentagon.h"
#include "hexagon.h"
#include "octagon.h"
#include "array.h"

using Fig = Figure<double>;
using Pent = Pentagon<double>;
using Hex  = Hexagon<double>;
using Oct  = Octagon<double>;

int main() {
    // --- ДЕМО ---
    std::cout << "demo Создаю фигуры автоматически...\n";

    Pent p1({0, 0}, 1.0);
    Hex  h1({2, 1}, 1.5);
    Oct  o1({-1, 0.5}, 2.0);

    Array<std::shared_ptr<Fig>> arr;
    arr.PushBack(std::make_shared<Pent>(p1));
    arr.PushBack(std::make_shared<Hex>(h1));
    arr.PushBack(std::make_shared<Oct>(o1));

    for (size_t i = 0; i < arr.Size(); ++i) {
        arr[i]->Print(std::cout);
        std::cout << " | S=" << static_cast<double>(*arr[i]) << "\n";
    }

    std::cout << "\n>>> Общая площадь (демо): " << SumAreasPtrs(arr) << "\n";

    std::cout << "\n=============================\n";
    std::cout << "пользовательский ввод\n";
    std::cout << "=============================\n";

    Array<std::shared_ptr<Fig>> user;
    int count;
    std::cout << "Сколько фигур хотите создать? ";
    std::cin >> count;

    for (int i = 0; i < count; ++i) {
        int type;
        std::cout << "\nФигура #" << i + 1 << " — выбери тип (5,6,8): ";
        std::cin >> type;

        if (type == 5) user.PushBack(std::make_shared<Pent>(std::cin));
        else if (type == 6) user.PushBack(std::make_shared<Hex>(std::cin));
        else if (type == 8) user.PushBack(std::make_shared<Oct>(std::cin));
        else std::cout << "Такой нет, пропускаю...\n";
    }

    std::cout << "\n=== Вы создали " << user.Size() << " фигур ===\n";
    for (size_t i = 0; i < user.Size(); ++i) {
        std::cout << "#" << i << ": ";
        user[i]->Print(std::cout);
        std::cout << " | S=" << static_cast<double>(*user[i]) << "\n";
    }

    std::cout << "\n>>> Общая площадь введённых фигур: " << SumAreasPtrs(user) << "\n";
    std::cout << "\n--- Конец программы ---\n";
    return 0;
}
