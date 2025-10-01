#ifndef SUBSCRIBER_H
#define SUBSCRIBER_H

#include <string>
#include <vector>
#include <memory>

// Пакети послуг
enum class ServicePackage {
    BASIC,      // Базовий
    PREMIUM,    // Преміум
    BUSINESS,   // Бізнес
    INTERNATIONAL // Міжнародний
};

// Статус підключення
enum class ConnectionStatus {
    ACTIVE,             // Активний
    TEMPORARY_DISABLED, // Тимчасово відключений
    BLOCKED            // Заблокований
};

class Subscriber {
private:
    // Приватні поля (5 полів)
    std::string phoneNumber_;
    double balance_;
    std::vector<std::string> connectedDevices_;
    ConnectionStatus status_;
    bool hasUnpaidBills_;

    // Загальні поля (3 поля)
public:
    std::string name;
    ServicePackage servicePackage;
    int subscriberId;

    // 1. Константне поле та посилання для демонстрації списку ініціалізації
    const int creationYear;
    const std::string countryCode; // Змінимо на звичайну строку

    // 2. Статичне поле даних
    static int totalSubscribersCount;

    // 1. Конструктори: без параметрів, з параметрами, копіювання
    Subscriber();  // Без параметрів
    Subscriber(const std::string& name, int subscriberId, const std::string& phoneNumber);  // З параметрами
    Subscriber(const Subscriber& other);  // Копіювання

    // Деструктор
    ~Subscriber();

    // Методи роботи з даними
    void payBill(double amount);
    void requestNumberChange(const std::string& newNumber);
    void cancelServices();
    void addDevice(const std::string& deviceName);

    // Перевантажені методи
    void changeServicePackage(ServicePackage newPackage);
    void changeServicePackage(const std::string& packageName);

    // Робота з файлами
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    // Додатковий метод для динамічної пам'яті
    std::unique_ptr<int[]> generateRandomCallData(int size) const;

    // 3. Статичний метод
    static int getTotalSubscribers();
    static void resetSubscribersCounter();

    // Геттери та сеттери
    std::string getPhoneNumber() const;
    double getBalance() const;
    ConnectionStatus getStatus() const;
    std::vector<std::string> getConnectedDevices() const;

    void setBalance(double balance);
    void setStatus(ConnectionStatus status);

    // Допоміжні методи
    void displayInfo() const;
    double calculateTotalDebt() const;
};

// 4. Функція поза межами класу для обчислень
void analyzeSubscriberFinances(const Subscriber& subscriber);

// 5. Функція, яка повертає об'єкт класу
Subscriber createPremiumSubscriber(const std::string& name, int id);

#endif // SUBSCRIBER_H