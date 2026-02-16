#include <iostream>
#include <string>
#include <string.h>
#include <Windows.h>
#include <vector>
#include <stdlib.h>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;
 
struct Car {
    string type;       // Вид автомобиля
    int capacity;      // Вместимость
    double consumption; // Расход топлива
    double cost;       // Стоимость
    int amount;        // Количество автомобилей данного вида
    float totalCost;   // общая стоимость машин данного вида

    Car() : type(""), capacity(0), consumption(0.0), cost(0.0), amount(0), totalCost(0.0) {} 
};

struct Users {
    string login, password;
    int role;

    Users() : login(""), password(""), role(0) {} 
};

class TaxiPark {
public:
    bool isEnter = false;
    vector<Car> cars;
    vector<Users> users;

    // Отображение всех данных
    void viewAllCars() { //r
        system("cls");
        cout << "================= Данные о таксопарке =================\n";
        if (cars.empty()) {
            cout << "Нет данных для отображения.\n";
        }
        else {
            cout << left << setw(5) << "№"
                << setw(15) << "Тип"
                << setw(10) << "Вмест."
                << setw(10) << "Расход"
                << setw(12) << "Стоимость"
                << setw(10) << "Кол-во"
                << setw(15) << "Общ. стоимость"
                << "\n";
            cout << string(75, '-') << "\n";

            long totalsum = 0;
            for (size_t i = 0; i < cars.size(); ++i) {
                cars[i].totalCost = cars[i].cost * cars[i].amount;
                totalsum += cars[i].totalCost;

                cout << setw(5) << i + 1
                    << setw(15) << cars[i].type
                    << setw(10) << cars[i].capacity
                    << setw(10) << fixed << setprecision(1) << cars[i].consumption
                    << setw(12) << fixed << setprecision(2) << cars[i].cost
                    << setw(10) << cars[i].amount
                    << setw(15) << fixed << setprecision(2) << cars[i].totalCost
                    << "\n";
                cout << string(75, '-') << "\n";
            }
            cout << "Общая стоимость автопарка: " << totalsum << " руб.\n";
        }
        system("pause");
    }
    // просмотр информации об аккаунтах
    void viewAllAccs() {
        system("cls");
        cout << "================= Данные об аккаунтах =================\n";
        if (users.empty()) {
            cout << "Нет данных для отображения.\n";
        }
        else {
            cout << left << setw(5) << "№"
                << setw(15) << "Логин"
                << setw(15) << "Пароль"
                << setw(10) << "Роль"
                << "\n";
            cout << string(45, '-') << "\n";

            for (size_t i = 0; i < users.size(); ++i) {
                cout << setw(5) << i + 1
                    << setw(15) << users[i].login
                    << setw(15) << users[i].password
                    << setw(10) << (users[i].role == 1 ? "Админ" : "Польз.")
                    << "\n";
                cout << string(45, '-') << "\n";
            }
        }
        system("pause");
    }

    // Добавление новой записи
    void addCar() { //r
        system("cls");
        Car newCar;
        cout << "Введите данные нового автомобиля:\n";
        cout << "Тип: ";
        cin >> newCar.type;
        cout << "Вместимость: ";
        cin >> newCar.capacity;
        cout << "Расход топлива: ";
        cin >> newCar.consumption;
        cout << "Стоимость: ";
        cin >> newCar.cost;
        cout << "Количество: ";
        cin >> newCar.amount;

        cars.push_back(newCar);
        cout << "Автомобиль добавлен успешно.\n";
        saveCars("taxopark.txt");
        system("pause");
    }

    // Удаление записи
    void deleteCar() {
        system("cls");
        viewAllCars();
        cout << "Введите номер записи для удаления: ";
        int index;
        cin >> index;
        if (index > 0 && index <= cars.size()) {
            cars.erase(cars.begin() + index - 1);
            cout << "Запись успешно удалена.\n";
        }
        else {
            cout << "Некорректный номер записи.\n";
        }
        saveCars("taxopark.txt");
        system("pause");
    }
    // удаления записи
    void deleteAcc() {
        system("cls");
        viewAllAccs();
        cout << "\nВведите номер аккаунта для удаления: ";
        int index;
        cin >> index;
        if (index > 0 && index <= users.size()) {
            users.erase(users.begin() + index - 1);
            cout << "Аккаунт успешно удален.\n";
        }
        else {
            cout << "Некорректный номер записи.\n";
        }
        system("pause");

    }

    // Редактирование записи
    void editCar() {
        system("cls");
        viewAllCars();
        cout << "Введите номер записи для редактирования: ";
        int index;
        cin >> index;
        if (index > 0 && index <= cars.size()) {
            Car& car = cars[index - 1];
            cout << "Редактируем запись #" << index << ":\n";
            cout << "Текущий тип: " << car.type << ". Новый тип: ";
            cin >> car.type;

            cout << "Текущая вместимость: " << car.capacity << ". Новая вместимость: ";
            cin >> car.capacity;

            cout << "Текущий расход: " << car.consumption << ". Новый расход: ";
            cin >> car.consumption;

            cout << "Текущая стоимость: " << car.cost << ". Новая стоимость: ";
            cin >> car.cost;

            cout << "Текущее количество: " << car.amount << ". Новое количество: ";
            cin >> car.amount;

            cout << "Запись успешно обновлена.\n";
        }
        else {
            cout << "Некорректный номер записи.\n";
        }
        saveCars("taxopark.txt");
        system("pause");
    }
    // редактирование аккаунта
    void editAcc() {
        system("cls");
        viewAllAccs();
        cout << "Введите номер аккаунта для редактирования: ";
        int index;
        cin >> index;
        if (index > 0 && index <= users.size()) {
            Users& user = users[index - 1];
            cout << "Редактируем запись #" << index << ":\n";
            cout << "Текущий логин: " << user.login << ". Новый логин: ";
            cin >> user.login;

            cout << "Текущий пароль: " << user.password << ". Новый пароль: ";
            cin >> user.password;

            cout << "Текущая роль: ";
            if (user.role == 1) cout << "админ";
            if (user.role == 0) cout << "пользователь";
            cout << ". Новая роль\n(0) - пользователь\n(1) - админ\nвведите:";
            cin >> user.role;

            cout << "Запись успешно обновлена.\n";
        }
        else {
            cout << "Некорректный номер записи.\n";
        }
        system("pause");

    }

    // Загрузка данных из файла
    void loadFromFile(const string& taxipark, const string& accounts) {
        ifstream file(taxipark);
        if (!file.is_open()) {
            cout << "Ошибка: не удалось открыть файл " << taxipark << ".\n";
            system("pause");
            return;
        }

        int carsCount;
        file >> carsCount;

        if (file.fail()) {
            cout << "Ошибка чтения количества записей из файла.\n";
            file.close();
            return;
        }

        cars.clear();
        for (size_t i = 0; i < carsCount; ++i) {
            Car car;
            file >> car.type >> car.capacity >> car.consumption >> car.cost >> car.amount;
            if (file.fail()) {
                cout << "Ошибка чтения данных из файла. Проверьте формат файла.\n";
                cars.clear();
                file.close();
                return;
            }
            cars.push_back(car);
        }

        file.close();

        ifstream accsfile(accounts);
        int accsCount;
        accsfile >> accsCount;
        if (!accsfile.is_open()) {
            cout << "Ошибка: не удалось открыть файл " << taxipark << ".\n";
            system("pause");
            return;
        }
        users.clear();
        for (int i = 0; i < accsCount; ++i) {
            Users user;
            accsfile >> user.login >> user.password >> user.role;
            if (accsfile.fail()) {
                cout << "Ошибка чтения данных из файла. Проверьте формат файла.\n";
                cars.clear();
                accsfile.close();
                return;
            }
            users.push_back(user);
        }
    }

    // Сохранение данных об автомобилях в файл
    void saveCars(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Ошибка сохранения файла.\n";
            return;
        }

        file << cars.size() << "\n";
        for (const auto& car : cars) {
            file << car.type << "\n"
                << car.capacity << "\n"
                << car.consumption << "\n"
                << car.cost << "\n"
                << car.amount << "\n";
        }

        file.close();
    }
    // сохранение данных о пользователях в файл
    void saveAccs(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Ошибка сохранения файла.\n";
            return;
        }

        file << users.size() << "\n";
        for (const auto& user1 : users) {
            file << user1.login << "\n"
                << user1.password << "\n"
                << user1.role << "\n";
        }

        file.close();
    }
    // добавление аккаунта
    void addNewAcc() {
        system("cls");
        Users newAcc;
        string newLogin;
        int newrole;
        cout << "Введите данные нового аккаунта:\n";
        cout << "логин: ";
        cin >> newLogin;
        for (size_t i = 0; i < users.size(); i++) {
            if (users[i].login == newLogin) {
                cout << "Пользователь с таким логином уже существует!";
                system("pause");
                return;
            }
        }
        cin >> newAcc.password;
        cout << "Роль\n(0) - пользователь\n(1) - админ: "; 
        cin >> newrole;
        if (newrole == 1 || newrole == 0) {
            newAcc.role = newrole; 
        }
        else {
            cout << "\nНекорректно введена роль!";
            system("pause");
            addNewAcc();
        }
        

        users.push_back(newAcc);
        cout << "Аккаунт добавлен успешно.\n";
        system("pause");
    }

    // Меню администратора
    void adminMenu() {
        int choice;
        do {
            system("cls");
            cout << "Вы зарегистрировались как админ!\n";
            cout << "Меню таксопарка:\n";
            cout << "1. Просмотр всех данных\n";
            cout << "2. Добавить новую запись\n";
            cout << "3. Удалить запись\n";
            cout << "4. Редактировать запись\n";
            cout << "5. Добавить новый аккаунт\n";
            cout << "6. Удалить аккаунт\n";
            cout << "7. Редактироваь аккаунт\n";
            cout << "8. Просмотр всех аккаунтов\n";
            cout << "9. Выход из аккаунта\n";
            cout << "Выберите действие: ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear(); // Очистка ввода
                cin.ignore(100, '\n'); // Игнорирование некорректного ввода
                cout << "Введите корректный номер пункта меню" << endl;
                continue; // Возврат к началу цикла
            }

            switch (choice) {
            case 1:
                viewAllCars();
                break;
            case 2:
                addCar();
                break;
            case 3:
                deleteCar();
                break;
            case 4:
                editCar();
                break;
            case 5:
                addNewAcc();
                break;
            case 6:
                deleteAcc();
                break;
            case 7:
                editAcc();
                break;
            case 8:
                viewAllAccs();
                break;
            case 9:
                saveCars("taxopark.txt");
                saveAccs("accounts.txt");
                cout << "Данные сохранены. Выход...\n";
                break;
            default:
                cout << "Некорректный выбор. Попробуйте снова.\n";
                system("pause");
            }
        } while (choice != 9);
    }
    // Меню авторизации
    void authMenu() {
        system("cls");
        int choice;
        do {
            system("cls");
            isEnter = false;
            cout << "Меню авторизации:\n";
            cout << "1. войти в аккаунт\n";
            cout << "2. выйти из программы\n";
            cout << "Выберите действие:";
            cin >> choice;

            if (cin.fail()) {
                cin.clear(); // Очистка ввода
                cin.ignore(100, '\n'); // Игнорирование некорректного ввода
                cout << "Введите корректный номер пункта меню" << endl;
                continue; // Возврат к началу цикла
            }

            switch (choice) {
            case 1:
                auth();
                break;
            case 2:
                break;
            default:
                cout << "Некорректный выбор. Попробуйте снова.\n";
                system("pause");
            }
        } while (choice != 2);
    }
    // Авторизация
    void auth() {
        system("cls");
        string reqlog, reqpas;
        cout << "введите логин: ";
        cin >> reqlog;
        cout << "\nвведите пароль: ";
        cin >> reqpas;
        for (size_t i = 0; i < users.size(); i++) {
            if (users[i].login == reqlog) {
                if (users[i].password == reqpas) {
                    if (users[i].role == 1) {
                        isEnter = true;
                        adminMenu();
                    }
                    else if (users[i].role == 0) {
                        isEnter = true;
                        menu();
                    }
                }
            }
        }
        if (isEnter == false) {
            cout << "Неправильные логин или пароль!\n";
            system("pause");
        }

    }
    // вызов меню пользователя
    void menu() {
        int choice;
        

            do {
                system("cls");
                cout << "Вы зарегистрировались как пользователь!\n";
                cout << "Меню таксопарка:\n";
                cout << "(1) просмотр всех данных: \n"
                    << "(2) поиск и фильтрация\n"
                    << "(3) сортировка\n"
                    << "(4) выйти из аккаунта\n"
                    << "выберите действие: ";
                cin >> choice;

                if (cin.fail()) {
                    cin.clear(); // Очистка ввода
                    cin.ignore(100, '\n'); // Игнорирование некорректного ввода
                    cout << "Введите корректный номер пункта меню" << endl;
                    continue; // Возврат к началу цикла
                }

                switch (choice) {
                case 1:
                    viewAllCars();
                    break;
                case 2:
                    searchMenu();
                    break;
                case 3:
                    sortMenu();
                    break;
                case 4:
                    break;
                default:
                    cout << "Некорректный выбор. Попробуйте снова.\n";
                    system("pause");
                }
            } while (choice != 4);

    }
    // Метод для сортировки по вместимости
    void sortByCapacity() {
        sort(cars.begin(), cars.end(), [](const Car& a, const Car& b) {
            return a.capacity > b.capacity;
            });
        cout << "Данные отсортированы по вместимости.\n";
        viewAllCars();
    }

    // Метод для сортировки по расходу топлива
    void sortByConsumption() {
        sort(cars.begin(), cars.end(), [](const Car& a, const Car& b) {
            return a.consumption > b.consumption;
            });
        cout << "Данные отсортированы по расходу топлива.\n";
        viewAllCars();
    }

    // Метод для сортировки по стоимости автомобиля
    void sortByCost() {
        sort(cars.begin(), cars.end(), [](const Car& a, const Car& b) {
            return a.cost > b.cost;
            });
        cout << "Данные отсортированы по стоимости автомобиля.\n";
        viewAllCars();
    }

    // Метод для сортировки по количеству автомобилей данного вида
    void sortByAmount() {
        sort(cars.begin(), cars.end(), [](const Car& a, const Car& b) {
            return a.amount > b.amount;
            });
        cout << "Данные отсортированы по количеству автомобилей данного вида.\n";
        viewAllCars();
    }

    // Метод для меню выбора сортировки
    void sortMenu() {
        int choice;
        do {
            system("cls");
            cout << "-------------------Меню сортировки ------------------------------\n";
            cout << "1. по вместимости\n";
            cout << "2. по расходу топлива\n";
            cout << "3. по стоимости автомобиля\n";
            cout << "4. по количеству автомобилей данного вида\n";
            cout << "5. выйти в главное меню\n";
            cout << "Выберите действие: ";
            cin >> choice;

            switch (choice) {
            case 1:
                sortByCapacity();
                break;
            case 2:
                sortByConsumption();
                break;
            case 3:
                sortByCost();
                break;
            case 4:
                sortByAmount();
                break;
            case 5:
                return;
            default:
                cout << "Некорректный выбор. Попробуйте снова.\n";
                system("pause");
            }
        } while (choice != 5);
    }
    // Метод для поиска по вместимости
    void searchByCapacity() {
        system("cls");
        int capacity;
        cout << "Введите вместимость для поиска: ";
        cin >> capacity;

        bool found = false;
        for (const auto& car : cars) {
            if (car.capacity == capacity) {
                cout << "\nНайден автомобиль:\n";
                cout << "Тип: " << car.type
                    << "\nВместимость: " << car.capacity
                    << "\nРасход топлива: " << car.consumption
                    << "\nСтоимость: " << car.cost
                    << "\nКоличество: " << car.amount
                    << "\n====================================\n";
                found = true;
            }
        }
        if (!found) {
            cout << "Автомобили с заданной вместимостью не найдены.\n";
        }
        system("pause");
    }

    // Метод для поиска по расходу топлива
    void searchByConsumption() {
        system("cls");
        double consumption;
        cout << "Введите расход топлива для поиска: ";
        cin >> consumption;

        bool found = false;
        for (const auto& car : cars) {
            if (car.consumption == consumption) {
                cout << "\nНайден автомобиль:\n";
                cout << "Тип: " << car.type
                    << "\nВместимость: " << car.capacity
                    << "\nРасход топлива: " << car.consumption
                    << "\nСтоимость: " << car.cost
                    << "\nКоличество: " << car.amount
                    << "\n====================================\n";
                found = true;
            }
        }
        if (!found) {
            cout << "Автомобили с заданным расходом топлива не найдены.\n";
        }
        system("pause");
    }

    // Метод для поиска по стоимости автомобиля
    void searchByCost() {
        system("cls");
        double cost;
        cout << "Введите стоимость автомобиля для поиска: ";
        cin >> cost;

        bool found = false;
        for (const auto& car : cars) {
            if (car.cost == cost) {
                cout << "\nНайден автомобиль:\n";
                cout << "Тип: " << car.type
                    << "\nВместимость: " << car.capacity
                    << "\nРасход топлива: " << car.consumption
                    << "\nСтоимость: " << car.cost
                    << "\nКоличество: " << car.amount
                    << "\n====================================\n";
                found = true;
            }
        }
        if (!found) {
            cout << "Автомобили с заданной стоимостью не найдены.\n";
        }
        system("pause");
    }

    // Метод для поиска по количеству автомобилей данного вида
    void searchByAmount() {
        system("cls");
        int amount;
        cout << "Введите количество автомобилей для поиска: ";
        cin >> amount;

        bool found = false;
        for (const auto& car : cars) {
            if (car.amount == amount) {
                cout << "\nНайден автомобиль:\n";
                cout << "Тип: " << car.type
                    << "\nВместимость: " << car.capacity
                    << "\nРасход топлива: " << car.consumption
                    << "\nСтоимость: " << car.cost
                    << "\nКоличество: " << car.amount
                    << "\n====================================\n";
                found = true;
            }
        }
        if (!found) {
            cout << "Автомобили с заданным количеством не найдены.\n";
        }
        system("pause");
    }

    // Метод для вызова меню поиска
    void searchMenu() {
        int choice;
        do {
            system("cls");
            cout << "------------------- Меню поиска ---------------------\n";
            cout << "1. по вместимости\n";
            cout << "2. по расходу топлива\n";
            cout << "3. по стоимости автомобиля\n";
            cout << "4. по количеству автомобилей\n";
            cout << "5. по типу\n";
            cout << "6. по диапозону\n";
            cout << "7. выйти в главное меню\n";
            cout << "Выберите действие: ";
            cin >> choice;

            switch (choice) {
            case 1:
                searchByCapacity();
                break;
            case 2:
                searchByConsumption();
                break;
            case 3:
                searchByCost();
                break;
            case 4:
                searchByAmount();
                break;
            case 5:
                searchByType();
                break;
            case 6:
                searchByCapacityRange();
                break;
            case 7:
                return;
            default:
                cout << "Некорректный выбор. Попробуйте снова.\n";
                system("pause");
            }
        } while (choice != 7);
    }
    // Метод для поиска автомобилей по диапазону вместимости
    void searchByCapacityRange() {
        system("cls");
        int minCapacity, maxCapacity;
        cout << "Введите минимальную вместимость: ";
        cin >> minCapacity;
        cout << "Введите максимальную вместимость: ";
        cin >> maxCapacity;

        if (minCapacity > maxCapacity) {
            cout << "Некорректный диапазон: минимальное значение больше максимального.\n";
            system("pause");
            return;
        }

        bool found = false;
        cout << "\nАвтомобили с вместимостью в диапазоне от " << minCapacity << " до " << maxCapacity << ":\n";
        for (const auto& car : cars) {
            if (car.capacity >= minCapacity && car.capacity <= maxCapacity) {
                cout << "Тип: " << car.type
                    << "\nВместимость: " << car.capacity
                    << "\nРасход топлива: " << car.consumption
                    << "\nСтоимость: " << car.cost
                    << "\nКоличество: " << car.amount
                    << "\n====================================\n";
                found = true;
            }
        }

        if (!found) {
            cout << "Автомобили в заданном диапазоне вместимости не найдены.\n";
        }
        system("pause");
    }
    // Метод для поиска автомобилей по названию типа
    void searchByType() {
        system("cls");
        string searchType;
        cout << "Введите название типа автомобиля для поиска: ";
        cin >> searchType;

        bool found = false;
        cout << "\nРезультаты поиска по типу \"" << searchType << "\":\n";
        for (const auto& car : cars) {
            if (car.type.find(searchType) != string::npos) {
                cout << "Тип: " << car.type
                    << "\nВместимость: " << car.capacity
                    << "\nРасход топлива: " << car.consumption
                    << "\nСтоимость: " << car.cost
                    << "\nКоличество: " << car.amount
                    << "\n====================================\n";
                found = true;
            }
        }

        if (!found) {
            cout << "Автомобили с указанным типом не найдены.\n";
        }
        system("pause");
    }



};

int main() {
    setlocale(LC_ALL, "RU");
    TaxiPark taxipark;
    taxipark.loadFromFile("taxopark.txt", "accounts.txt");
    taxipark.authMenu();
}