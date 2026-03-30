#include <iostream>
#include <vector>
using namespace std;

class FoodItem {
protected:
    string name;
    double price;
public:
    FoodItem(string n, double p) {
        name = n;
        price = p;
    }
    virtual double getPrice() {
        return price;
    }
    virtual string getName() {
        return name;
    }
    virtual ~FoodItem() {}
};

class VegItem : public FoodItem {
private:
double discount;
public:
    VegItem(string n, double p, double d = 0.1) : FoodItem(n, p) {
        discount = d;
    }

    double getPrice() override {
        return price *(1 - discount);
    }
};

class NonVegItem : public FoodItem {
private:
    double service;
public:
    NonVegItem(string n, double p, double s = 20) : FoodItem(n, p) {
        service = s;
    }

    double getPrice() override {
        return price + service;
    }
};

class DrinkItem : public FoodItem{

public:
    DrinkItem(string n, double p) : FoodItem(n, p) {}
};

class Resturant{
private:
    vector<FoodItem*> vegitems;
    vector<FoodItem*> nonvegitems;
    vector<FoodItem*> drinkitems;

void AddVegItem(string n, double p){
    vegitems.push_back(new VegItem(n,p));
}

void AddNonVegItem(string n, double p){
    nonvegitems.push_back(new NonVegItem(n,p));
}

void AddDrinkItem(string n, double p){
    drinkitems.push_back(new DrinkItem(n,p));
}
public:
    Resturant(void){
        AddVegItem("Paneer Pizza", 200);
        AddVegItem("Veg Burger", 120);
        AddVegItem("Margherita Pizza", 180);
        AddVegItem("French Fries", 100);
        AddVegItem("Veg Sandwich", 90);

        AddNonVegItem("Chicken Burger", 150);
        AddNonVegItem("Chicken Pizza", 250);
        AddNonVegItem("Grilled Chicken", 300);
        AddNonVegItem("Chicken Roll", 130);
        AddNonVegItem("Egg Sandwich", 110);

        AddDrinkItem("Coca Cola", 50);
        AddDrinkItem("Orange Juice", 60);
        AddDrinkItem("Cold Coffee", 80);
        AddDrinkItem("Lemon Soda", 40);
        AddDrinkItem("Mineral Water", 20);
    }

    FoodItem* ShowItems(int c){
        int choice;
        int i = 1;

        switch (c){

            case 1:
                for (auto item : vegitems) {
                    cout << i << ". " << item->getName() << " - Rs. " << item->getPrice() << endl;
                    i++;
                }
                cout<<"Enter Choice: ";
                cin >> choice;

                if (choice < 1 || choice > vegitems.size()) {
                    cout << "Invalid choice!\n";
                    return nullptr;
                }

                return vegitems[choice-1];

            case 2:
                for (auto item : nonvegitems) {
                    cout << i << ". " << item->getName() << " - Rs. " << item->getPrice() << endl;
                    i++;
                }
                cout<<"Enter Choice: ";
                cin >> choice;

                if (choice < 1 || choice > nonvegitems.size()) {
                    cout << "Invalid choice!\n";
                    return nullptr;
                }

                return nonvegitems[choice-1];

            case 3:
                for (auto item : drinkitems) {
                    cout << i << ". " << item->getName() << " - Rs. " << item->getPrice() << endl;
                    i++;
                }
                cout<<"Enter Choice: ";
                cin >> choice;

                if (choice < 1 || choice > drinkitems.size()) {
                    cout << "Invalid choice!\n";
                    return nullptr;
                }

                return drinkitems[choice-1];

            default:
                throw "nooo";
        }

    }
    ~Resturant() {
        for (auto item : vegitems) delete item;
        for (auto item : nonvegitems) delete item;
        for (auto item : drinkitems) delete item;
    }
};

class Cart {
private:
    vector<FoodItem> items;

public:
    void addItem(FoodItem* item) {
        items.push_back(*item);
    }

    void showBill() {
        double total = 0;
        
        cout << "\n----- BILL -----\n";
        for (auto item : items) {
            cout << item.getName() << " - Rs. " << item.getPrice() << endl;
            total += item.getPrice();
        }
        cout << "----------------\n";
        cout << "Total: Rs. " << total << endl;
    }
};

void MainMenu(){
    cout<<"\n1. Veg Food\n";
    cout<<"2. Non-Veg Food\n";
    cout<<"3. Drink\n";
    cout<<"4. Show Bill & Exit\n";
}

int main() {
    Resturant res;
    Cart cart;
    FoodItem* selected;

    int choice;

    do {
        MainMenu();
        cout<<"Enter Choice: ";
        cin >> choice;
        cout<<endl;
        switch (choice) {
            case 1:
            case 2:
            case 3:
                selected = res.ShowItems(choice);
                if (selected != nullptr) {
                    cart.addItem(selected);
                }
                break;
            case 4:
                cart.showBill();
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}