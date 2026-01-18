#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Animal {
protected:
    string name;
    int age;

public:
    Animal(const string& n, int a) : name(n), age(a) {}
    virtual ~Animal() {}

    string getName() const { return name; }
    int getAge() const { return age; }

    void setName(const string& n) { name = n; }
    void setAge(int a) { age = a; }

    virtual void makeSound() const = 0;
    virtual void displayInfo() const = 0;
};

class Dog : public Animal {
private:
    string breed;

public:
    Dog(const string& n, int a, const string& b) : Animal(n, a), breed(b) {}

    string getBreed() const { return breed; }
    void setBreed(const string& b) { breed = b; }

    void makeSound() const override {
        cout << "Гав-гав!" << endl;
    }

    void displayInfo() const override {
        cout << "Собака: " << name << ", Возраст: " << age << ", Порода: " << breed << endl;
    }
};

class Cat : public Animal {
private:
    bool isIndoor;

public:
    Cat(const string& n, int a, bool indoor) : Animal(n, a), isIndoor(indoor) {}

    bool getIsIndoor() const { return isIndoor; }
    void setIsIndoor(bool indoor) { isIndoor = indoor; }

    void makeSound() const override {
        cout << "Мяу!" << endl;
    }

    void displayInfo() const override {
        cout << "Кошка: " << name << ", Возраст: " << age << ", Домашняя: " << (isIndoor ? "да" : "нет") << endl;
    }
};

class Bird : public Animal {
private:
    double wingspan;

public:
    Bird(const string& n, int a, double ws) : Animal(n, a), wingspan(ws) {}

    double getWingspan() const { return wingspan; }
    void setWingspan(double ws) { wingspan = ws; }

    void makeSound() const override {
        cout << "Чирик-чирик!" << endl;
    }

    void displayInfo() const override {
        cout << "Птица: " << name << ", Возраст: " << age << ", Размах крыльев: " << wingspan << endl;
    }
};

int main() {
    vector<Animal*> pets;
    int choice;

    while (true) {
        cout << "\n=== МЕНЮ УПРАВЛЕНИЯ ПИТОМЦАМИ ===" << endl;
        cout << "1. Добавить собаку" << endl;
        cout << "2. Добавить кошку" << endl;
        cout << "3. Добавить птицу" << endl;
        cout << "4. Отобразить всех питомцев" << endl;
        cout << "5. Заставить питомцев говорить" << endl;
        cout << "6. Найти питомца по имени" << endl;
        cout << "7. Статистика по типам питомцев" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string name, breed;
                int age;
                cout << "Введите имя собаки: ";
                cin >> name;
                cout << "Введите возраст: ";
                cin >> age;
                cout << "Введите породу: ";
                cin >> breed;
                pets.push_back(new Dog(name, age, breed));
                cout << "Собака добавлена!" << endl;
                break;
            }
            
            case 2: {
                string name;
                int age;
                bool isIndoor;
                cout << "Введите имя кошки: ";
                cin >> name;
                cout << "Введите возраст: ";
                cin >> age;
                cout << "Домашняя? (1 - да, 0 - нет): ";
                cin >> isIndoor;
                pets.push_back(new Cat(name, age, isIndoor));
                cout << "Кошка добавлена!" << endl;
                break;
            }
            
            case 3: {
                string name;
                int age;
                double wingspan;
                cout << "Введите имя птицы: ";
                cin >> name;
                cout << "Введите возраст: ";
                cin >> age;
                cout << "Введите размах крыльев: ";
                cin >> wingspan;
                pets.push_back(new Bird(name, age, wingspan));
                cout << "Птица добавлена!" << endl;
                break;
            }
            
            case 4: {
                if (pets.empty()) {
                    cout << "Нет питомцев в системе." << endl;
                } else {
                    cout << "Список всех питомцев:" << endl;
                    for (const auto& pet : pets) {
                        pet->displayInfo();
                    }
                }
                break;
            }
            
            case 5: {
                if (pets.empty()) {
                    cout << "Нет питомцев в системе." << endl;
                } else {
                    cout << "Питомцы говорят:" << endl;
                    for (const auto& pet : pets) {
                        cout << pet->getName() << ": ";
                        pet->makeSound();
                    }
                }
                break;
            }
            
            case 6: {
                string searchName;
                cout << "Введите имя питомца для поиска: ";
                cin >> searchName;
                
                bool found = false;
                for (const auto& pet : pets) {
                    if (pet->getName() == searchName) {
                        cout << "Найден питомец:" << endl;
                        pet->displayInfo();
                        found = true;
                        break;
                    }
                }
                
                if (!found) {
                    cout << "Питомец с именем " << searchName << " не найден." << endl;
                }
                break;
            }
            
            case 7: {
                int dogCount = 0, catCount = 0, birdCount = 0;
                
                for (const auto& pet : pets) {
                    if (dynamic_cast<Dog*>(pet)) dogCount++;
                    else if (dynamic_cast<Cat*>(pet)) catCount++;
                    else if (dynamic_cast<Bird*>(pet)) birdCount++;
                }
                
                cout << "Статистика по типам питомцев:" << endl;
                cout << "Собак: " << dogCount << endl;
                cout << "Кошек: " << catCount << endl;
                cout << "Птиц: " << birdCount << endl;
                break;
            }
            
            case 0:
                cout << "Программа завершена." << endl;
                for (auto pet : pets) {
                    delete pet;
                }
                return 0;
                
            default:
                cout << "Неверный выбор! Попробуйте снова." << endl;
                break;
        }
    }
    
    return 0;
}