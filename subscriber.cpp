#include "subscriber.h"
#include <iostream>
#include <fstream>
#include <random>
#include <algorithm>
#include <sstream>

// 3. Ініціалізація статичного поля
int Subscriber::totalSubscribersCount = 0;

// 1. Конструктор без параметрів з списком ініціалізації
Subscriber::Subscriber()
    : name(""), subscriberId(0), phoneNumber_(""), balance_(0.0),
    status_(ConnectionStatus::ACTIVE), hasUnpaidBills_(false),
    servicePackage(ServicePackage::BASIC),
    creationYear(2025),  // 2. Ініціалізація константного поля
    countryCode("+380")  // 2. Ініціалізація константної строки
{
    // 3. Збільшення статичного лічильника
    totalSubscribersCount++;
    std::cout << "Створено абонента за замовчуванням. Всього абонентів: "
        << totalSubscribersCount << "\n";
}

// 1. Конструктор з параметрами з списком ініціалізації
Subscriber::Subscriber(const std::string& name, int subscriberId,
    const std::string& phoneNumber)
    : name(name), subscriberId(subscriberId), phoneNumber_(phoneNumber),
    balance_(0.0), status_(ConnectionStatus::ACTIVE),
    hasUnpaidBills_(false), servicePackage(ServicePackage::BASIC),
    creationYear(2025),      // 2. Константне поле
    countryCode("+380")      // 2. Константна строка
{
    // 3. Збільшення статичного лічильника
    totalSubscribersCount++;
    std::cout << "Створено абонента " << name << ". Всього абонентів: "
        << totalSubscribersCount << "\n";
}

// 1. Конструктор копіювання з списком ініціалізації
Subscriber::Subscriber(const Subscriber& other)
    : name(other.name), subscriberId(other.subscriberId + 1000), // Змінюємо ID для унікальності
    phoneNumber_(other.phoneNumber_), balance_(other.balance_),
    status_(other.status_), hasUnpaidBills_(other.hasUnpaidBills_),
    servicePackage(other.servicePackage),
    creationYear(other.creationYear),  // 2. Копіювання константного поля
    countryCode(other.countryCode)     // 2. Копіювання константної строки
{
    // Копіювання пристроїв
    connectedDevices_ = other.connectedDevices_;

    // 3. Збільшення статичного лічильника
    totalSubscribersCount++;
    std::cout << "Скопійовано абонента " << name << ". Всього абонентів: "
        << totalSubscribersCount << "\n";
}

// Деструктор
Subscriber::~Subscriber() {
    // 3. Зменшення статичного лічильника
    totalSubscribersCount--;
    std::cout << "Абонент " << name << " видалений. Залишилось абонентів: "
        << totalSubscribersCount << "\n";
}

// 3. Статичний метод для отримання загальної кількості абонентів
int Subscriber::getTotalSubscribers() {
    return totalSubscribersCount;
}

// 3. Статичний метод для скидання лічильника
void Subscriber::resetSubscribersCounter() {
    totalSubscribersCount = 0;
    std::cout << "Лічильник абонентів скинуто до 0\n";
}

// Метод оплати рахунку
void Subscriber::payBill(double amount) {
    balance_ -= amount;
    if (balance_ >= 0) {
        hasUnpaidBills_ = false;
        if (status_ == ConnectionStatus::TEMPORARY_DISABLED) {
            status_ = ConnectionStatus::ACTIVE;
            std::cout << "Рахунок оплачено. Статус змінено на АКТИВНИЙ\n";
        }
    }
    std::cout << "Оплачено: " << amount << " грн. Поточний баланс: "
        << balance_ << " грн.\n";
}

// Запит на зміну номера
void Subscriber::requestNumberChange(const std::string& newNumber) {
    std::cout << "Абонент " << name << " запросив зміну номера з "
        << phoneNumber_ << " на " << newNumber << "\n";
    phoneNumber_ = newNumber;
}

// Відмова від послуг
void Subscriber::cancelServices() {
    servicePackage = ServicePackage::BASIC;
    std::cout << "Усі додаткові послуги скасовано. Встановлено базовий пакет.\n";
}

// Додавання пристрою
void Subscriber::addDevice(const std::string& deviceName) {
    connectedDevices_.push_back(deviceName);
    std::cout << "Додано пристрій: " << deviceName << "\n";
}

// Перевантажений метод 1 - зміна пакету послуг через enum
void Subscriber::changeServicePackage(ServicePackage newPackage) {
    servicePackage = newPackage;
    std::cout << "Пакет послуг змінено. Новий пакет: ";
    switch (newPackage) {
    case ServicePackage::BASIC:
        std::cout << "Базовий";
        break;
    case ServicePackage::PREMIUM:
        std::cout << "Преміум";
        break;
    case ServicePackage::BUSINESS:
        std::cout << "Бізнес";
        break;
    case ServicePackage::INTERNATIONAL:
        std::cout << "Міжнародний";
        break;
    }
    std::cout << "\n";
}

// Перевантажений метод 2 - зміна пакету послуг через рядок
void Subscriber::changeServicePackage(const std::string& packageName) {
    if (packageName == "PREMIUM") {
        changeServicePackage(ServicePackage::PREMIUM);
    }
    else if (packageName == "BUSINESS") {
        changeServicePackage(ServicePackage::BUSINESS);
    }
    else if (packageName == "INTERNATIONAL") {
        changeServicePackage(ServicePackage::INTERNATIONAL);
    }
    else {
        changeServicePackage(ServicePackage::BASIC);
    }
}

// Запис у файл
void Subscriber::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << name << "\n";
        file << subscriberId << "\n";
        file << phoneNumber_ << "\n";
        file << balance_ << "\n";
        file << static_cast<int>(status_) << "\n";
        file << hasUnpaidBills_ << "\n";
        file << static_cast<int>(servicePackage) << "\n";

        file << connectedDevices_.size() << "\n";
        for (const auto& device : connectedDevices_) {
            file << device << "\n";
        }

        file.close();
        std::cout << "Дані збережено у файл: " << filename << "\n";
    }
    else {
        std::cout << "Помилка: не вдалося відкрити файл " << filename << " для запису\n";
    }
}

// Читання з файлу
void Subscriber::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        std::getline(file, name);

        std::string idStr;
        std::getline(file, idStr);
        subscriberId = std::stoi(idStr);

        std::getline(file, phoneNumber_);

        std::string balanceStr;
        std::getline(file, balanceStr);
        balance_ = std::stod(balanceStr);

        std::string statusStr;
        std::getline(file, statusStr);
        status_ = static_cast<ConnectionStatus>(std::stoi(statusStr));

        std::string unpaidStr;
        std::getline(file, unpaidStr);
        hasUnpaidBills_ = (unpaidStr == "1");

        std::string packageStr;
        std::getline(file, packageStr);
        servicePackage = static_cast<ServicePackage>(std::stoi(packageStr));

        std::string deviceCountStr;
        std::getline(file, deviceCountStr);
        int deviceCount = std::stoi(deviceCountStr);

        connectedDevices_.clear();
        for (int i = 0; i < deviceCount; ++i) {
            std::string device;
            std::getline(file, device);
            connectedDevices_.push_back(device);
        }

        file.close();

        // Детальний вивід інформації про зчитані дані
        std::cout << "=== ДАНІ ЗЧИТАНО З ФАЙЛУ: " << filename << " ===\n";
        std::cout << "Ім'я: " << name << "\n";
        std::cout << "ID: " << subscriberId << "\n";
        std::cout << "Номер: " << phoneNumber_ << "\n";
        std::cout << "Баланс: " << balance_ << " грн\n";

        std::cout << "Статус: ";
        switch (status_) {
        case ConnectionStatus::ACTIVE: std::cout << "Активний"; break;
        case ConnectionStatus::TEMPORARY_DISABLED: std::cout << "Тимчасово відключений"; break;
        case ConnectionStatus::BLOCKED: std::cout << "Заблокований"; break;
        }
        std::cout << "\n";

        std::cout << "Пакет послуг: ";
        switch (servicePackage) {
        case ServicePackage::BASIC: std::cout << "Базовий"; break;
        case ServicePackage::PREMIUM: std::cout << "Преміум"; break;
        case ServicePackage::BUSINESS: std::cout << "Бізнес"; break;
        case ServicePackage::INTERNATIONAL: std::cout << "Міжнародний"; break;
        }
        std::cout << "\n";

        std::cout << "Кількість пристроїв: " << connectedDevices_.size() << "\n";
        for (const auto& device : connectedDevices_) {
            std::cout << "  - " << device << "\n";
        }
        std::cout << "==================================\n";

    }
    else {
        std::cout << "Помилка: не вдалося відкрити файл " << filename << " для читання\n";
    }
}

// Метод для роботи з динамічною пам'яттю
std::unique_ptr<int[]> Subscriber::generateRandomCallData(int size) const {
    auto callData = std::make_unique<int[]>(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 600); // Тривалість дзвінків у секундах

    for (int i = 0; i < size; ++i) {
        callData[i] = dis(gen);
    }

    // Сортування даних
    std::sort(callData.get(), callData.get() + size);

    std::cout << "Згенеровано та відсортовано " << size
        << " значень тривалості дзвінків\n";

    return callData;
}

// Метод для розрахунку загального боргу
double Subscriber::calculateTotalDebt() const {
    if (balance_ < 0) {
        return -balance_; // Повертаємо додатне значення боргу
    }
    return 0.0;
}

// Геттери
std::string Subscriber::getPhoneNumber() const { return phoneNumber_; }
double Subscriber::getBalance() const { return balance_; }
ConnectionStatus Subscriber::getStatus() const { return status_; }
std::vector<std::string> Subscriber::getConnectedDevices() const {
    return connectedDevices_;
}

// Сеттери
void Subscriber::setBalance(double balance) { balance_ = balance; }
void Subscriber::setStatus(ConnectionStatus status) { status_ = status; }

// Відображення інформації
void Subscriber::displayInfo() const {
    std::cout << "\n=== Інформація про абонента ===\n";
    std::cout << "ID: " << subscriberId << "\n";
    std::cout << "Ім'я: " << name << "\n";
    std::cout << "Номер телефону: " << phoneNumber_ << "\n";
    std::cout << "Баланс: " << balance_ << " грн\n";
    std::cout << "Рік створення: " << creationYear << "\n";
    std::cout << "Код країни: " << countryCode << "\n";

    std::cout << "Статус: ";
    switch (status_) {
    case ConnectionStatus::ACTIVE:
        std::cout << "Активний";
        break;
    case ConnectionStatus::TEMPORARY_DISABLED:
        std::cout << "Тимчасово відключений";
        break;
    case ConnectionStatus::BLOCKED:
        std::cout << "Заблокований";
        break;
    }
    std::cout << "\n";

    std::cout << "Пакет послуг: ";
    switch (servicePackage) {
    case ServicePackage::BASIC:
        std::cout << "Базовий";
        break;
    case ServicePackage::PREMIUM:
        std::cout << "Преміум";
        break;
    case ServicePackage::BUSINESS:
        std::cout << "Бізнес";
        break;
    case ServicePackage::INTERNATIONAL:
        std::cout << "Міжнародний";
        break;
    }
    std::cout << "\n";

    std::cout << "Підключені пристрої: ";
    if (connectedDevices_.empty()) {
        std::cout << "немає";
    }
    else {
        for (size_t i = 0; i < connectedDevices_.size(); ++i) {
            std::cout << connectedDevices_[i];
            if (i < connectedDevices_.size() - 1) std::cout << ", ";
        }
    }
    std::cout << "\n================================\n\n";
}

// 4. Функція поза межами класу для аналізу фінансів
void analyzeSubscriberFinances(const Subscriber& subscriber) {
    std::cout << "\n=== АНАЛІЗ ФІНАНСІВ АБОНЕНТА ===\n";
    std::cout << "Абонент: " << subscriber.name << "\n";
    std::cout << "Поточний баланс: " << subscriber.getBalance() << " грн\n";

    double debt = subscriber.calculateTotalDebt();
    if (debt > 0) {
        std::cout << "⚠️  Заборгованість: " << debt << " грн\n";
        std::cout << "Рекомендація: необхідно оплатити рахунок!\n";
    }
    else {
        std::cout << "✅ Заборгованість відсутня\n";
        std::cout << "Рекомендація: стан рахунку в нормі\n";
    }

    // Додаткові розрахунки
    double recommendedPayment = debt > 0 ? debt * 1.1 : 50.0; // 10% більше боргу або мінімум 50 грн
    std::cout << "Рекомендована сума оплати: " << recommendedPayment << " грн\n";
    std::cout << "==================================\n";
}

// 5. Функція, яка повертає об'єкт класу
Subscriber createPremiumSubscriber(const std::string& name, int id) {
    std::cout << "\n=== СТВОРЕННЯ ПРЕМІУМ-АБОНЕНТА ===\n";
    Subscriber newSubscriber(name, id, "+380501111111");
    newSubscriber.changeServicePackage(ServicePackage::PREMIUM);
    newSubscriber.setBalance(100.0); // Стартовий баланс

    // Додаємо стандартні пристрої для преміум-абонента
    newSubscriber.addDevice("Смартфон iPhone");
    newSubscriber.addDevice("Планшет iPad");
    newSubscriber.addDevice("Ноутбук MacBook");

    std::cout << "Створено преміум-абонента: " << name << "\n";
    return newSubscriber;
}