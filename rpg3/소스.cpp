#include <iostream>
#include <string>
#include "Inventory.h"
using namespace std;

struct Item {
    string name; int price;
    void PrintInfo() const { cout << "[이름:" << name << ", 가격:" << price << "G]\n"; }
    int GetPrice() const { return price; }
};

int main() {
    Inventory<Item> inv(2);
    inv.AddItem({ "포션", 50 });
    inv.AddItem({ "에테르", 120 });
    inv.AddItem({ "하이포션", 200 }); 

    cout << "== 추가 후 (" << inv.GetSize() << "/" << inv.GetCapacity() << ")\n";
    inv.PrintAllItems();

    inv.SortItems();
    cout << "\n== 정렬 후\n";
    inv.PrintAllItems();

    Inventory<Item> copy = inv; 
    Inventory<Item> other(1);
    other.Assign(inv);          

    cout << "\n== copy\n";  copy.PrintAllItems();
    cout << "\n== other\n"; other.PrintAllItems();
}