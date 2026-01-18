#include <iostream>
#include <string>

class Employee {
private:
    std::string organization;
    std::string position;
    double experience;
    std::string name;
    char gender;
    int age;
    double salary;
    
    static int count;

public:
    Employee(std::string org, std::string pos, double exp, std::string n, char g, int a, double sal)
        : organization(org), position(pos), experience(exp), name(n), gender(g), age(a), salary(sal) {
        count++;
    }
    
    ~Employee() {
        count--;
    }
    
    std::string getOrganization() const { return organization; }
    std::string getPosition() const { return position; }
    double getExperience() const { return experience; }
    double getSalary() const { return salary; }
    
    void setPosition(const std::string& newPos) { position = newPos; }
    void addSalary(double amount) { salary += amount; }
    
    void displayPersonalData() const {
        std::cout << "ФИО: " << name << ", Пол: " << gender << ", Возраст: " << age << std::endl;
    }
    
    bool operator==(const Employee& other) const {
        return name == other.name && age == other.age;
    }
    
    Employee& operator=(const Employee& other) {
        if(this != &other) {
            organization = other.organization;
            position = other.position;
            experience = other.experience;
            name = other.name;
            gender = other.gender;
            age = other.age;
            salary = other.salary;
        }
        return *this;
    }
    
    static int getCount() { return count; }
};

int Employee::count = 0;

int main() {
    Employee employees[] = {
        Employee("Google", "Разработчик", 5.0, "Иванов Иван", 'М', 30, 100000),
        Employee("Microsoft", "Менеджер", 3.5, "Петрова Анна", 'Ж', 28, 95000),
        Employee("Apple", "Дизайнер", 7.2, "Сидоров Алексей", 'М', 35, 110000),
        Employee("Amazon", "Аналитик", 2.1, "Кузнецова Мария", 'Ж', 26, 85000)
    };
    
    std::cout << "Количество сотрудников: " << Employee::getCount() << std::endl;
    
    for(int i = 0; i < 4; i++) {
        std::cout << "\nСотрудник " << (i + 1) << ":" << std::endl;
        std::cout << "Место работы: " << employees[i].getOrganization() << std::endl;
        std::cout << "Должность: " << employees[i].getPosition() << std::endl;
        std::cout << "Стаж: " << employees[i].getExperience() << std::endl;
        std::cout << "Зарплата: " << employees[i].getSalary() << std::endl;
        employees[i].displayPersonalData();
    }
    
    return 0;
}