#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>

using namespace std;

struct Reader {
    string name;
    string date;
};

class Book {
protected:
    string title;
    vector<string> authors;
    unsigned int year;
    string publisher;
    unsigned int pages;

public:
    Book() : title(""), year(0), publisher(""), pages(0) {}

    Book(const string& t, const vector<string>& a, unsigned int y, const string& p, unsigned int pg)
        : title(t), authors(a), year(y), publisher(p), pages(pg) {}

    string getTitle() const { return title; }
    vector<string> getAuthors() const { return authors; }
    unsigned int getYear() const { return year; }
    string getPublisher() const { return publisher; }
    unsigned int getPages() const { return pages; }

    void setTitle(const string& t) { title = t; }
    void setAuthors(const vector<string>& a) { authors = a; }
    void setYear(unsigned int y) { year = y; }
    void setPublisher(const string& p) { publisher = p; }
    void setPages(unsigned int pg) { pages = pg; }

    virtual void printInfo() const {
        cout << "Название: " << title << endl;
        cout << "Авторы: ";
        for (size_t i = 0; i < authors.size(); ++i) {
            cout << authors[i];
            if (i != authors.size() - 1) cout << ", ";
        }
        cout << endl;
        cout << "Год издания: " << year << endl;
        cout << "Издательство: " << publisher << endl;
        cout << "Количество страниц: " << pages << endl;
    }
};

class CatalogBook : public Book {
private:
    unsigned int id;
    unsigned int quantity;
    unsigned int instances;
    vector<Reader> picked;

public:
    CatalogBook() : Book(), id(0), quantity(0), instances(0) {}

    CatalogBook(const string& t, const vector<string>& a, unsigned int y, const string& p, 
                unsigned int pg, unsigned int i, unsigned int q, unsigned int inst)
        : Book(t, a, y, p, pg), id(i), quantity(q), instances(inst) {}

    unsigned int getId() const { return id; }
    unsigned int getQuantity() const { return quantity; }
    unsigned int getInstances() const { return instances; }
    vector<Reader> getPicked() const { return picked; }

    void setId(unsigned int i) { id = i; }
    void setQuantity(unsigned int q) { quantity = q; }
    void setInstances(unsigned int inst) { instances = inst; }

    bool issueBook(const string& readerName, const string& issueDate) {
        if (instances > 0) {
            Reader r;
            r.name = readerName;
            r.date = issueDate;
            picked.push_back(r);
            instances--;
            return true;
        }
        return false;
    }

    bool returnBook(const string& readerName) {
        for (auto it = picked.begin(); it != picked.end(); ++it) {
            if (it->name == readerName) {
                picked.erase(it);
                instances++;
                return true;
            }
        }
        return false;
    }

    void printDetailedInfo() const {
        printInfo();
        cout << "ID в каталоге: " << id << endl;
        cout << "Общее количество экземпляров: " << quantity << endl;
        cout << "Количество экземпляров в наличии: " << instances << endl;
        cout << "Читатели, взявшие книгу:" << endl;
        if (picked.empty()) {
            cout << "Нет выданных экземпляров." << endl;
        } else {
            for (const auto& r : picked) {
                cout << "  Читатель: " << r.name << ", Дата выдачи: " << r.date << endl;
            }
        }
    }

    int getDateAsInt(const string& dateStr) const {
        stringstream ss(dateStr);
        string day, month, year;
        getline(ss, day, '.');
        getline(ss, month, '.');
        getline(ss, year, '.');
        
        int d = stoi(day);
        int m = stoi(month);
        int y = stoi(year);
        
        return y * 10000 + m * 100 + d;
    }

    bool isOverdue(const string& issueDate) const {
        int currentDate = 20260119;
        int bookDate = getDateAsInt(issueDate);
        return bookDate < 20250119;
    }

    vector<Reader> getOverdueReaders() const {
        vector<Reader> overdue;
        for (const auto& r : picked) {
            if (isOverdue(r.date)) {
                overdue.push_back(r);
            }
        }
        return overdue;
    }
};

int main() {
    vector<CatalogBook> catalog;
    int choice;
    
    while (true) {
        cout << "\n=== МЕНЮ БИБЛИОТЕЧНОГО КАТАЛОГА ===" << endl;
        cout << "1. Создать/добавить книгу в каталог" << endl;
        cout << "2. Удалить книгу из каталога" << endl;
        cout << "3. Вывести информацию о книге по ID" << endl;
        cout << "4. Поиск книги по названию" << endl;
        cout << "5. Поиск книги по автору" << endl;
        cout << "6. Выдать книгу читателю" << endl;
        cout << "7. Вернуть книгу читателем" << endl;
        cout << "8. Вывести список читателей с просроченными книгами" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string title, publisher;
                vector<string> authors;
                unsigned int year, pages, id, quantity, instances;
                
                cout << "Введите название книги: ";
                cin.ignore();
                getline(cin, title);
                
                cout << "Введите количество авторов: ";
                int authorCount;
                cin >> authorCount;
                for (int i = 0; i < authorCount; i++) {
                    string author;
                    cout << "Введите имя автора " << i + 1 << ": ";
                    cin >> author;
                    authors.push_back(author);
                }
                
                cout << "Введите год издания: ";
                cin >> year;
                
                cout << "Введите издательство: ";
                cin >> publisher;
                
                cout << "Введите количество страниц: ";
                cin >> pages;
                
                cout << "Введите ID книги: ";
                cin >> id;
                
                cout << "Введите общее количество экземпляров: ";
                cin >> quantity;
                
                cout << "Введите количество экземпляров в наличии: ";
                cin >> instances;
                
                CatalogBook newBook(title, authors, year, publisher, pages, id, quantity, instances);
                catalog.push_back(newBook);
                
                cout << "Книга добавлена в каталог!" << endl;
                break;
            }
            
            case 2: {
                unsigned int id;
                cout << "Введите ID книги для удаления: ";
                cin >> id;
                
                bool found = false;
                for (auto it = catalog.begin(); it != catalog.end(); ++it) {
                    if (it->getId() == id) {
                        catalog.erase(it);
                        cout << "Книга удалена из каталога!" << endl;
                        found = true;
                        break;
                    }
                }
                
                if (!found) {
                    cout << "Книга с таким ID не найдена!" << endl;
                }
                break;
            }
            
            case 3: {
                unsigned int id;
                cout << "Введите ID книги: ";
                cin >> id;
                
                bool found = false;
                for (const auto& book : catalog) {
                    if (book.getId() == id) {
                        book.printDetailedInfo();
                        found = true;
                        break;
                    }
                }
                
                if (!found) {
                    cout << "Книга с таким ID не найдена!" << endl;
                }
                break;
            }
            
            case 4: {
                string title;
                cout << "Введите название книги для поиска: ";
                cin.ignore();
                getline(cin, title);
                
                bool found = false;
                for (const auto& book : catalog) {
                    if (book.getTitle().find(title) != string::npos) {
                        cout << "ID: " << book.getId() << ", Название: " << book.getTitle() << endl;
                        found = true;
                    }
                }
                
                if (!found) {
                    cout << "Книги с таким названием не найдены!" << endl;
                }
                break;
            }
            
            case 5: {
                string author;
                cout << "Введите имя автора для поиска: ";
                cin >> author;
                
                bool found = false;
                for (const auto& book : catalog) {
                    for (const auto& bookAuthor : book.getAuthors()) {
                        if (bookAuthor.find(author) != string::npos) {
                            cout << "ID: " << book.getId() << ", Название: " << book.getTitle() << endl;
                            found = true;
                            break;
                        }
                    }
                    if (found) break;
                }
                
                if (!found) {
                    cout << "Книги с таким автором не найдены!" << endl;
                }
                break;
            }
            
            case 6: {
                unsigned int id;
                string readerName, issueDate;
                
                cout << "Введите ID книги для выдачи: ";
                cin >> id;
                
                cout << "Введите имя читателя: ";
                cin >> readerName;
                
                cout << "Введите дату выдачи (DD.MM.YYYY): ";
                cin >> issueDate;
                
                bool found = false;
                for (auto& book : catalog) {
                    if (book.getId() == id) {
                        if (book.issueBook(readerName, issueDate)) {
                            cout << "Книга успешно выдана читателю!" << endl;
                        } else {
                            cout << "Нет доступных экземпляров для выдачи!" << endl;
                        }
                        found = true;
                        break;
                    }
                }
                
                if (!found) {
                    cout << "Книга с таким ID не найдена!" << endl;
                }
                break;
            }
            
            case 7: {
                unsigned int id;
                string readerName;
                
                cout << "Введите ID книги для возврата: ";
                cin >> id;
                
                cout << "Введите имя читателя: ";
                cin >> readerName;
                
                bool found = false;
                for (auto& book : catalog) {
                    if (book.getId() == id) {
                        if (book.returnBook(readerName)) {
                            cout << "Книга успешно возвращена!" << endl;
                        } else {
                            cout << "Книга не найдена у указанного читателя!" << endl;
                        }
                        found = true;
                        break;
                    }
                }
                
                if (!found) {
                    cout << "Книга с таким ID не найдена!" << endl;
                }
                break;
            }
            
            case 8: {
                cout << "Читатели с просроченными книгами:" << endl;
                bool hasOverdue = false;
                
                for (const auto& book : catalog) {
                    vector<Reader> overdueReaders = book.getOverdueReaders();
                    if (!overdueReaders.empty()) {
                        cout << "Книга: " << book.getTitle() << " (ID: " << book.getId() << ")" << endl;
                        for (const auto& reader : overdueReaders) {
                            cout << "  Читатель: " << reader.name << ", Дата выдачи: " << reader.date << endl;
                        }
                        hasOverdue = true;
                    }
                }
                
                if (!hasOverdue) {
                    cout << "Нет читателей с просроченными книгами." << endl;
                }
                break;
            }
            
            case 0:
                cout << "Программа завершена." << endl;
                return 0;
                
            default:
                cout << "Неверный выбор! Попробуйте снова." << endl;
                break;
        }
    }
    
    return 0;
}