#include <iostream>
#include <memory>
#include <vector>
#include "subscriber.h"
#include <windows.h>

using namespace std;

// Функція для демонстрації роботи з покажчиками на об'єкти
void demonstratePointerUsage(Subscriber* subscriberPtr) {
    cout << "=== Демонстрація роботи з покажчиком ===\n";
    if (subscriberPtr) {
        cout << "Виклик методу через покажчик:\n";
        subscriberPtr->displayInfo();
    }
}

// Функція для створення абонента з клавіатури
Subscriber createSubscriberFromInput() {
    string name, phoneNumber;
    int subscriberId;

    cout << "\n=== СТВОРЕННЯ НОВОГО АБОНЕНТА ===\n";

    cout << "Введіть ім'я абонента: ";
    cin.ignore(10000, '\n');
    getline(cin, name);

    cout << "Введіть ID абонента: ";
    cin >> subscriberId;

    cout << "Введіть номер телефону: ";
    cin.ignore(10000, '\n');
    getline(cin, phoneNumber);

    return Subscriber(name, subscriberId, phoneNumber);
}

// Функція для вибору пакету послуг з клавіатури
ServicePackage chooseServicePackageFromInput() {
    int choice;

    cout << "\n=== ВИБІР ПАКЕТУ ПОСЛУГ ===\n";
    cout << "1. Базовий\n";
    cout << "2. Преміум\n";
    cout << "3. Бізнес\n";
    cout << "4. Міжнародний\n";
    cout << "Виберіть пакет послуг (1-4): ";
    cin >> choice;

    switch (choice) {
    case 1: return ServicePackage::BASIC;
    case 2: return ServicePackage::PREMIUM;
    case 3: return ServicePackage::BUSINESS;
    case 4: return ServicePackage::INTERNATIONAL;
    default: return ServicePackage::BASIC;
    }
}

// Функція для додавання пристроїв з клавіатури
void addDevicesFromInput(Subscriber& subscriber) {
    int deviceCount;

    cout << "\nСкільки пристроїв додати? ";
    cin >> deviceCount;

    cin.ignore(10000, '\n');

    for (int i = 0; i < deviceCount; ++i) {
        string deviceName;
        cout << "Введіть назву пристрою " << i + 1 << ": ";
        getline(cin, deviceName);
        subscriber.addDevice(deviceName);
    }
}

// Функція для оплати рахунку з клавіатури
void payBillFromInput(Subscriber& subscriber) {
    double amount;

    cout << "\nПоточний баланс: " << subscriber.getBalance() << " грн\n";
    cout << "Введіть суму для оплати: ";
    cin >> amount;

    subscriber.payBill(amount);
}

// Функція для зміни номера з клавіатури
void changeNumberFromInput(Subscriber& subscriber) {
    string newNumber;

    cin.ignore(10000, '\n');
    cout << "Поточний номер: " << subscriber.getPhoneNumber() << "\n";
    cout << "Введіть новий номер: ";
    getline(cin, newNumber);

    subscriber.requestNumberChange(newNumber);
}

// Головне меню
void showMainMenu() {
    cout << "\n=== ГОЛОВНЕ МЕНЮ ===\n";
    cout << "1. Демонстрація всіх нових функцій\n";
    cout << "2. Створити нового абонента\n";
    cout << "3. Переглянути всіх абонентів\n";
    cout << "4. Оплатити рахунок\n";
    cout << "5. Змінити номер телефону\n";
    cout << "6. Додати пристрої\n";
    cout << "7. Змінити пакет послуг\n";
    cout << "8. Робота з файлами\n";
    cout << "9. Вийти з програми\n";
    cout << "Виберіть опцію (1-9): ";
}

// 7. Демонстрація всіх конструкторів та нових функцій
void demonstrateAllFeatures() {
    cout << "\n" << string(60, '=') << "\n";
    cout << "ДЕМОНСТРАЦІЯ ВСІХ НОВИХ ФУНКЦІЙ ТА КОНСТРУКТОРІВ";
    cout << "\n" << string(60, '=') << "\n";

    // 3. Демонстрація статичного поля та методу
    cout << "\n--- 3. СТАТИЧНЕ ПОЛЕ ТА МЕТОД ---\n";
    cout << "Початкова кількість абонентів: " << Subscriber::getTotalSubscribers() << "\n";

    // 1. Демонстрація конструктора без параметрів
    cout << "\n--- 1. КОНСТРУКТОР БЕЗ ПАРАМЕТРІВ ---\n";
    Subscriber defaultSubscriber;
    defaultSubscriber.displayInfo();

    // 1. Демонстрація конструктора з параметрами
    cout << "\n--- 1. КОНСТРУКТОР З ПАРАМЕТРАМИ ---\n";
    Subscriber paramSubscriber("Олександр Коваль", 1001, "+380501234567");
    paramSubscriber.displayInfo();

    // 1. Демонстрація конструктора копіювання
    cout << "\n--- 1. КОНСТРУКТОР КОПІЮВАННЯ ---\n";
    Subscriber copiedSubscriber = paramSubscriber;
    copiedSubscriber.displayInfo();

    // 6. Демонстрація роботи з динамічною пам'яттю
    cout << "\n--- 6. ДИНАМІЧНА ПАМ'ЯТЬ ---\n";
    Subscriber* dynamicSubscriber = new Subscriber("Динамічний Абонент", 2001, "+380671234568");
    dynamicSubscriber->displayInfo();

    // 6. Демонстрація масиву об'єктів у динамічній пам'яті
    cout << "\n--- 6. МАСИВ ОБ'ЄКТІВ У ДИНАМІЧНІЙ ПАМ'ЯТІ ---\n";
    Subscriber* dynamicArray = new Subscriber[3]{
        Subscriber("Абонент 1", 3001, "+380501111111"),
        Subscriber("Абонент 2", 3002, "+380501111112"),
        Subscriber("Абонент 3", 3003, "+380501111113")
    };

    for (int i = 0; i < 3; ++i) {
        cout << "Абонент " << i + 1 << " з масиву:\n";
        dynamicArray[i].displayInfo();
    }

    // 6. Демонстрація масиву об'єктів у статичній пам'яті
    cout << "\n--- 6. МАСИВ ОБ'ЄКТІВ У СТАТИЧНІЙ ПАМ'ЯТІ ---\n";
    Subscriber staticArray[2] = {
        Subscriber("Статичний 1", 4001, "+380502222221"),
        Subscriber("Статичний 2", 4002, "+380502222222")
    };

    for (int i = 0; i < 2; ++i) {
        cout << "Абонент " << i + 1 << " з статичного масиву:\n";
        staticArray[i].displayInfo();
    }

    // 4. Демонстрація функції поза класом
    cout << "\n--- 4. ФУНКЦІЯ ПОЗА КЛАСОМ ---\n";
    paramSubscriber.setBalance(-50.5);
    analyzeSubscriberFinances(paramSubscriber);

    // 5. Демонстрація функції, яка повертає об'єкт класу
    cout << "\n--- 5. ФУНКЦІЯ, ЩО ПОВЕРТАЄ ОБ'ЄКТ ---\n";
    Subscriber premiumSub = createPremiumSubscriber("Преміум Користувач", 5001);
    premiumSub.displayInfo();

    // 6. Демонстрація покажчика на екземпляр класу
    cout << "\n--- 6. ПОКАЖЧИК НА ЕКЗЕМПЛЯР КЛАСУ ---\n";
    Subscriber* ptr = &premiumSub;
    demonstratePointerUsage(ptr);

    // Демонстрація статичного методу
    cout << "\n--- 3. СТАТИЧНИЙ МЕТОД ---\n";
    cout << "Загальна кількість абонентів: " << Subscriber::getTotalSubscribers() << "\n";

    // Демонстрація роботи з файлами
    cout << "\n--- РОБОТА З ФАЙЛАМИ ---\n";
    paramSubscriber.saveToFile("test_subscriber.txt");

    Subscriber loadedSubscriber;
    loadedSubscriber.loadFromFile("test_subscriber.txt");
    cout << "Завантажені дані:\n";
    loadedSubscriber.displayInfo();

    // Очищення динамічної пам'яті
    cout << "\n--- ОЧИЩЕННЯ ПАМ'ЯТІ ---\n";
    delete dynamicSubscriber;
    delete[] dynamicArray;

    cout << "\nКількість абонентів після очищення: " << Subscriber::getTotalSubscribers() << "\n";

    cout << "\n" << string(60, '=') << "\n";
    cout << "ДЕМОНСТРАЦІЯ ЗАВЕРШЕНА";
    cout << "\n" << string(60, '=') << "\n";
}

int main() {
    SetConsoleOutputCP(1251);

    vector<Subscriber> subscribers;
    int choice;

    cout << "=== СИСТЕМА ТЕЛЕФОННОЇ СТАНЦІЇ ===\n";
    cout << "З виконанням всіх додаткових вимог\n\n";

    do {
        showMainMenu();
        cin >> choice;
        cin.ignore(10000, '\n');

        switch (choice) {
        case 1: {
            demonstrateAllFeatures();
            break;
        }

        case 2: {
            Subscriber newSubscriber = createSubscriberFromInput();
            newSubscriber.changeServicePackage(chooseServicePackageFromInput());
            subscribers.push_back(newSubscriber);
            cout << "Абонента успішно створено!\n";
            break;
        }

        case 3: {
            cout << "\n=== СПИСОК ВСІХ АБОНЕНТІВ ===\n";
            cout << "Загальна кількість: " << Subscriber::getTotalSubscribers() << "\n";
            if (subscribers.empty()) {
                cout << "Список абонентів порожній!\n";
            }
            else {
                for (size_t i = 0; i < subscribers.size(); ++i) {
                    cout << "Абонент " << i + 1 << ":\n";
                    subscribers[i].displayInfo();
                }
            }
            break;
        }

        case 4: {
            if (subscribers.empty()) {
                cout << "Список абонентів порожній!\n";
                break;
            }

            cout << "Оберіть абонента (1-" << subscribers.size() << "): ";
            int subChoice;
            cin >> subChoice;
            cin.ignore(10000, '\n');

            if (subChoice > 0 && subChoice <= static_cast<int>(subscribers.size())) {
                payBillFromInput(subscribers[subChoice - 1]);
            }
            else {
                cout << "Невірний вибір!\n";
            }
            break;
        }

        case 5: {
            if (subscribers.empty()) {
                cout << "Список абонентів порожній!\n";
                break;
            }

            cout << "Оберіть абонента (1-" << subscribers.size() << "): ";
            int subChoice;
            cin >> subChoice;
            cin.ignore(10000, '\n');

            if (subChoice > 0 && subChoice <= static_cast<int>(subscribers.size())) {
                changeNumberFromInput(subscribers[subChoice - 1]);
            }
            else {
                cout << "Невірний вибір!\n";
            }
            break;
        }

        case 6: {
            if (subscribers.empty()) {
                cout << "Список абонентів порожній!\n";
                break;
            }

            cout << "Оберіть абонента (1-" << subscribers.size() << "): ";
            int subChoice;
            cin >> subChoice;
            cin.ignore(10000, '\n');

            if (subChoice > 0 && subChoice <= static_cast<int>(subscribers.size())) {
                addDevicesFromInput(subscribers[subChoice - 1]);
            }
            else {
                cout << "Невірний вибір!\n";
            }
            break;
        }

        case 7: {
            if (subscribers.empty()) {
                cout << "Список абонентів порожній!\n";
                break;
            }

            cout << "Оберіть абонента (1-" << subscribers.size() << "): ";
            int subChoice;
            cin >> subChoice;
            cin.ignore(10000, '\n');

            if (subChoice > 0 && subChoice <= static_cast<int>(subscribers.size())) {
                subscribers[subChoice - 1].changeServicePackage(chooseServicePackageFromInput());
            }
            else {
                cout << "Невірний вибір!\n";
            }
            break;
        }

        case 8: {
            if (subscribers.empty()) {
                cout << "Список абонентів порожній!\n";
                break;
            }

            cout << "Оберіть абонента (1-" << subscribers.size() << "): ";
            int subChoice;
            cin >> subChoice;
            cin.ignore(10000, '\n');

            if (subChoice > 0 && subChoice <= static_cast<int>(subscribers.size())) {
                string filename;
                cout << "Введіть ім'я файлу: ";
                cin >> filename;

                cout << "1. Зберегти у файл\n";
                cout << "2. Завантажити з файлу\n";
                cout << "Виберіть опцію: ";
                int fileChoice;
                cin >> fileChoice;
                cin.ignore(10000, '\n');

                if (fileChoice == 1) {
                    subscribers[subChoice - 1].saveToFile(filename);
                }
                else if (fileChoice == 2) {
                    subscribers[subChoice - 1].loadFromFile(filename);
                }
                else {
                    cout << "Невірний вибір!\n";
                }
            }
            else {
                cout << "Невірний вибір!\n";
            }
            break;
        }

        case 9:
            cout << "До побачення!\n";
            break;

        default:
            cout << "Невірний вибір! Спробуйте ще раз.\n";
            break;
        }

    } while (choice != 9);

    return 0;
}