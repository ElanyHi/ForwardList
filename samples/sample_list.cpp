#include <iostream>
#include "forward_list.h"

int main() {
    ForwardList<int> list = {10, 20, 30, 40, 50};

    std::cout << "List: ";
    for (const auto& el : list) {
        std::cout << el << " ";
    }
    std::cout << "\n";

    list.push_front(5);
    auto it = list.find(30);
    if (it != list.end()) {
        list.insert_after(it, 35);
    }

    std::cout << "After push_front(5) and insert_after(30, 35): ";
    for (const auto& el : list) {
        std::cout << el << " ";
    }
    std::cout << "\n";

    std::cout << "Print in reverse order: ";
    list.printReverse();
    std::cout << "\n";

    std::cout << "Verification that the original order has not been disrupted: ";
    for (const auto& el : list) {
        std::cout << el << " ";
    }
    std::cout << "\n";

    std::cin.get();
    return 0;
}