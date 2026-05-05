#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <ctime>
#include <algorithm>
#include <iomanip>


using namespace std;

struct User {
    int id;
    string name;
    string phone;
    string password;
    double bonus;
};

struct Restaurant {
    int id;
    string name;
    string address;
};

struct MenuItem {
    int id;
    int restaurantId;
    string name;
    string description;
    double price;
    int weight;
    string category;
    bool available;
};

struct Order {
    int id;
    int userId;
    int restaurantId;
    int courierId;
    string items;
    double total;
    string status;
    string promoCode;
    string deliveryAddress;
    string comment;
    time_t orderTime;
};

struct Courier {
    int id;
    string firstName;
    string lastName;
    string phone;
    string status;
    double rating;
    int completedOrders;
    double totalEarnings;
};

struct PromoCode {
    string code;
    double discount;
    bool isMultiUse;
    int usesLeft;
};

vector<User> users;
vector<Restaurant> restaurants;
vector<MenuItem> menu;
vector<Order> orders;
vector<Courier> couriers;
vector<PromoCode> promoCodes;

User* currentUser = nullptr;
Courier* currentCourier = nullptr;
Restaurant* currentRestaurant = nullptr;

int nextUserId = 1;
int nextRestaurantId = 1;
int nextMenuItemId = 1;
int nextOrderId = 1;
int nextCourierId = 1;

void loadUsers() {
    ifstream file("data/users.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        User u;
        string temp;
        getline(ss, temp, '|'); u.id = stoi(temp);
        getline(ss, u.name, '|');
        getline(ss, u.phone, '|');
        getline(ss, u.password, '|');
        getline(ss, temp, '|'); u.bonus = stod(temp);
        users.push_back(u);
        if (u.id >= nextUserId) nextUserId = u.id + 1;
    }
    file.close();
}

void saveUsers() {
    ofstream file("data/users.txt");
    for (const auto& u : users) {
        file << u.id << "|" << u.name << "|" << u.phone << "|" << u.password << "|" << u.bonus << "\n";
    }
    file.close();
}

void loadRestaurants() {
    ifstream file("data/restaurants.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Restaurant r;
        string temp;
        getline(ss, temp, '|'); r.id = stoi(temp);
        getline(ss, r.name, '|');
        getline(ss, r.address, '|');
        restaurants.push_back(r);
        if (r.id >= nextRestaurantId) nextRestaurantId = r.id + 1;
    }
    file.close();
}

void saveRestaurants() {
    ofstream file("data/restaurants.txt");
    for (const auto& r : restaurants) {
        file << r.id << "|" << r.name << "|" << r.address << "\n";
    }
    file.close();
}

void loadMenu() {
    ifstream file("data/menu.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        MenuItem m;
        string temp;
        getline(ss, temp, '|'); m.id = stoi(temp);
        getline(ss, temp, '|'); m.restaurantId = stoi(temp);
        getline(ss, m.name, '|');
        getline(ss, m.description, '|');
        getline(ss, temp, '|'); m.price = stod(temp);
        getline(ss, temp, '|'); m.weight = stoi(temp);
        getline(ss, m.category, '|');
        getline(ss, temp, '|'); m.available = (temp == "1");
        menu.push_back(m);
        if (m.id >= nextMenuItemId) nextMenuItemId = m.id + 1;
    }
    file.close();
}

void saveMenu() {
    ofstream file("data/menu.txt");
    for (const auto& m : menu) {
        file << m.id << "|" << m.restaurantId << "|" << m.name << "|" << m.description << "|"
            << m.price << "|" << m.weight << "|" << m.category << "|" << (m.available ? "1" : "0") << "\n";
    }
    file.close();
}

void loadOrders() {
    ifstream file("data/orders.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Order o;
        string temp;
        getline(ss, temp, '|'); o.id = stoi(temp);
        getline(ss, temp, '|'); o.userId = stoi(temp);
        getline(ss, temp, '|'); o.restaurantId = stoi(temp);
        getline(ss, temp, '|'); o.courierId = stoi(temp);
        getline(ss, o.items, '|');
        getline(ss, temp, '|'); o.total = stod(temp);
        getline(ss, o.status, '|');
        getline(ss, o.promoCode, '|');
        getline(ss, o.deliveryAddress, '|');
        getline(ss, o.comment, '|');
        getline(ss, temp, '|'); o.orderTime = stol(temp);
        orders.push_back(o);
        if (o.id >= nextOrderId) nextOrderId = o.id + 1;
    }
    file.close();
}

void saveOrders() {
    ofstream file("data/orders.txt");
    for (const auto& o : orders) {
        file << o.id << "|" << o.userId << "|" << o.restaurantId << "|" << o.courierId << "|"
            << o.items << "|" << o.total << "|" << o.status << "|" << o.promoCode << "|"
            << o.deliveryAddress << "|" << o.comment << "|" << o.orderTime << "\n";
    }
    file.close();
}

void loadCouriers() {
    ifstream file("data/couriers.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Courier c;
        string temp;
        getline(ss, temp, '|'); c.id = stoi(temp);
        getline(ss, c.firstName, '|');
        getline(ss, c.lastName, '|');
        getline(ss, c.phone, '|');
        getline(ss, c.status, '|');
        getline(ss, temp, '|'); c.rating = stod(temp);
        getline(ss, temp, '|'); c.completedOrders = stoi(temp);
        getline(ss, temp, '|'); c.totalEarnings = stod(temp);
        couriers.push_back(c);
        if (c.id >= nextCourierId) nextCourierId = c.id + 1;
    }
    file.close();
}

void saveCouriers() {
    ofstream file("data/couriers.txt");
    for (const auto& c : couriers) {
        file << c.id << "|" << c.firstName << "|" << c.lastName << "|" << c.phone << "|"
            << c.status << "|" << c.rating << "|" << c.completedOrders << "|" << c.totalEarnings << "\n";
    }
    file.close();
}

void loadPromoCodes() {
    ifstream file("data/promocodes.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        PromoCode p;
        string temp;
        getline(ss, p.code, '|');
        getline(ss, temp, '|'); p.discount = stod(temp);
        getline(ss, temp, '|'); p.isMultiUse = (temp == "1");
        getline(ss, temp, '|'); p.usesLeft = stoi(temp);
        promoCodes.push_back(p);
    }
    file.close();
}

void savePromoCodes() {
    ofstream file("data/promocodes.txt");
    for (const auto& p : promoCodes) {
        file << p.code << "|" << p.discount << "|" << (p.isMultiUse ? "1" : "0") << "|" << p.usesLeft << "\n";
    }
    file.close();
}

void loadAllData() {
    loadUsers();
    loadRestaurants();
    loadMenu();
    loadOrders();
    loadCouriers();
    loadPromoCodes();
}

void saveAllData() {
    saveUsers();
    saveRestaurants();
    saveMenu();
    saveOrders();
    saveCouriers();
    savePromoCodes();
}

void clientRegister() {
    User newUser;
    newUser.id = nextUserId++;
    cout << "Регистрация нового клиента\n";
    cout << "Имя: ";
    cin.ignore();
    getline(cin, newUser.name);
    cout << "Номер телефона: ";
    getline(cin, newUser.phone);
    cout << "Пароль: ";
    getline(cin, newUser.password);
    newUser.bonus = 0;
    users.push_back(newUser);
    saveUsers();
    cout << "Регистрация успешна! Ваш ID: " << newUser.id << "\n";
}

User* clientLogin() {
    string phone, password;
    cout << "Вход в аккаунт\n";
    cout << "Номер телефона: ";
    cin >> phone;
    cout << "Пароль: ";
    cin >> password;

    for (auto& u : users) {
        if (u.phone == phone && u.password == password) {
            cout << "Добро пожаловать, " << u.name << "!\n";
            return &u;
        }
    }
    cout << "Неверный номер или пароль\n";
    return nullptr;
}

void showRestaurants() {
    cout << "\n=== Доступные рестораны ===\n";
    for (const auto& r : restaurants) {
        cout << r.id << ". " << r.name << " - " << r.address << "\n";
    }
}

void showMenu(int restaurantId) {
    cout << "\n=== Меню ===\n";
    for (const auto& m : menu) {
        if (m.restaurantId == restaurantId && m.available) {
            cout << m.id << ". " << m.name << " | " << m.price << " руб | "
                << m.weight << "г | " << m.category << "\n";
            cout << "   " << m.description << "\n";
        }
    }
}

double applyPromoCode(double total, const string& code) {
    for (auto& p : promoCodes) {
        if (p.code == code) {
            if (p.isMultiUse || p.usesLeft > 0) {
                if (!p.isMultiUse) p.usesLeft--;
                double discount = total * p.discount / 100;
                cout << "Промокод активирован! Скидка: " << discount << " руб\n";
                savePromoCodes();
                return total - discount;
            }
            else {
                cout << "Промокод уже использован\n";
                return total;
            }
        }
    }
    cout << "Неверный промокод\n";
    return total;
}

void clientMakeOrder(User* user) {
    if (restaurants.empty()) {
        cout << "Нет доступных ресторанов\n";
        return;
    }

    showRestaurants();
    int restId;
    cout << "Выберите ресторан (ID): ";
    cin >> restId;

    bool restExists = false;
    for (const auto& r : restaurants) {
        if (r.id == restId) restExists = true;
    }
    if (!restExists) {
        cout << "Ресторан не найден\n";
        return;
    }

    showMenu(restId);

    Order newOrder;
    newOrder.id = nextOrderId++;
    newOrder.userId = user->id;
    newOrder.restaurantId = restId;
    newOrder.courierId = -1;
    newOrder.status = "Принят";
    newOrder.total = 0;
    newOrder.items = "";
    newOrder.promoCode = "";
    newOrder.orderTime = time(0);

    cin.ignore();
    cout << "Адрес доставки: ";
    getline(cin, newOrder.deliveryAddress);
    cout << "Комментарий к заказу: ";
    getline(cin, newOrder.comment);

    while (true) {
        int itemId, quantity;
        cout << "Введите ID блюда (0 - закончить): ";
        cin >> itemId;
        if (itemId == 0) break;

        cout << "Количество: ";
        cin >> quantity;

        for (const auto& m : menu) {
            if (m.id == itemId && m.restaurantId == restId && m.available) {
                double itemTotal = m.price * quantity;
                newOrder.total += itemTotal;
                if (!newOrder.items.empty()) newOrder.items += ",";
                newOrder.items += to_string(m.id) + ":" + to_string(quantity);
                cout << "Добавлено: " << m.name << " x" << quantity << " = " << itemTotal << " руб\n";
                break;
            }
        }
    }

    cout << "Сумма заказа: " << newOrder.total << " руб\n";

    string promo;
    cout << "Введите промокод (или Enter): ";
    cin.ignore();
    getline(cin, promo);
    if (!promo.empty()) {
        newOrder.total = applyPromoCode(newOrder.total, promo);
        newOrder.promoCode = promo;
    }

    if (user->bonus > 0) {
        char useBonus;
        cout << "У вас " << user->bonus << " бонусов. Использовать? (y/n): ";
        cin >> useBonus;
        if (useBonus == 'y' || useBonus == 'Y') {
            double bonusUse = min(user->bonus, newOrder.total);
            newOrder.total -= bonusUse;
            user->bonus -= bonusUse;
            cout << "Списано бонусов: " << bonusUse << " руб\n";
        }
    }

    double bonusToAdd = newOrder.total * 0.05;
    user->bonus += bonusToAdd;

    orders.push_back(newOrder);
    saveOrders();
    saveUsers();

    cout << "\n✅ Заказ #" << newOrder.id << " оформлен!\n";
    cout << "Итоговая сумма: " << newOrder.total << " руб\n";
    cout << "Начислено бонусов: " << bonusToAdd << "\n";
}

void clientTrackOrder(User* user) {
    cout << "\n=== Ваши заказы ===\n";
    for (const auto& o : orders) {
        if (o.userId == user->id) {
            cout << "Заказ #" << o.id << " | Статус: " << o.status << " | Сумма: " << o.total << " руб\n";
        }
    }

    int orderId;
    cout << "\nВведите ID заказа для деталей: ";
    cin >> orderId;

    for (const auto& o : orders) {
        if (o.id == orderId && o.userId == user->id) {
            cout << "\n=== Детали заказа #" << o.id << " ===\n";
            cout << "Статус: " << o.status << "\n";
            cout << "Адрес доставки: " << o.deliveryAddress << "\n";
            cout << "Комментарий: " << o.comment << "\n";
            cout << "Сумма: " << o.total << " руб\n";
            cout << "Состав:\n";
            stringstream ss(o.items);
            string itemPair;
            while (getline(ss, itemPair, ',')) {
                int itemId, qty;
                char colon;
                stringstream pairStream(itemPair);
                pairStream >> itemId >> colon >> qty;
                for (const auto& m : menu) {
                    if (m.id == itemId) {
                        cout << "  - " << m.name << " x" << qty << "\n";
                        break;
                    }
                }
            }
            return;
        }
    }
    cout << "Заказ не найден\n";
}

void clientMenu() {
    int choice;
    do {
        cout << "\n=== Клиентское меню ===\n";
        cout << "1. Рестораны и меню\n";
        cout << "2. Сделать заказ\n";
        cout << "3. Мои заказы\n";
        cout << "4. Мой профиль (бонусы: " << currentUser->bonus << " руб)\n";
        cout << "0. Выйти из аккаунта\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            showRestaurants();
            int restId;
            cout << "Введите ID ресторана для просмотра меню: ";
            cin >> restId;
            showMenu(restId);
            break;
        case 2:
            clientMakeOrder(currentUser);
            break;
        case 3:
            clientTrackOrder(currentUser);
            break;
        case 4:
            cout << "Имя: " << currentUser->name << "\n";
            cout << "Телефон: " << currentUser->phone << "\n";
            cout << "Бонусный счёт: " << currentUser->bonus << " руб\n";
            break;
        }
    } while (choice != 0);
}

Restaurant* restaurantLogin() {
    string name;
    cout << "Название ресторана: ";
    cin.ignore();
    getline(cin, name);

    for (auto& r : restaurants) {
        if (r.name == name) {
            cout << "Вход выполнен: " << r.name << "\n";
            return &r;
        }
    }
    cout << "Ресторан не найден. Обратитесь к администратору для регистрации.\n";
    return nullptr;
}

void restaurantViewOrders(Restaurant* rest) {
    cout << "\n=== Заказы в ресторане " << rest->name << " ===\n";
    for (auto& o : orders) {
        if (o.restaurantId == rest->id) {
            cout << "Заказ #" << o.id << " | Статус: " << o.status << " | Сумма: " << o.total << " руб\n";
            for (const auto& u : users) {
                if (u.id == o.userId) {
                    cout << "Клиент: " << u.name << " (" << u.phone << ")\n";
                    break;
                }
            }
            cout << "Комментарий: " << o.comment << "\n";
            cout << "Блюда:\n";
            stringstream ss(o.items);
            string itemPair;
            while (getline(ss, itemPair, ',')) {
                int itemId, qty;
                char colon;
                stringstream pairStream(itemPair);
                pairStream >> itemId >> colon >> qty;
                for (const auto& m : menu) {
                    if (m.id == itemId) {
                        cout << "  - " << m.name << " x" << qty << "\n";
                        break;
                    }
                }
            }
            cout << "------------------------\n";
        }
    }
}

void restaurantUpdateOrderStatus(Restaurant* rest) {
    int orderId;
    cout << "Введите ID заказа: ";
    cin >> orderId;

    for (auto& o : orders) {
        if (o.id == orderId && o.restaurantId == rest->id) {
            cout << "Текущий статус: " << o.status << "\n";
            cout << "Новый статус (Принят/Готовится/Готов к выдаче): ";
            cin >> o.status;
            saveOrders();
            cout << "Статус обновлён!\n";
            return;
        }
    }
    cout << "Заказ не найден\n";
}

void restaurantManageMenu(Restaurant* rest) {
    int choice;
    do {
        cout << "\n=== Управление меню ===\n";
        cout << "1. Показать текущее меню\n";
        cout << "2. Добавить блюдо\n";
        cout << "3. Редактировать блюдо\n";
        cout << "4. Удалить блюдо\n";
        cout << "5. Изменить доступность блюда\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            showMenu(rest->id);
            break;
        case 2: {
            MenuItem newItem;
            newItem.id = nextMenuItemId++;
            newItem.restaurantId = rest->id;
            cin.ignore();
            cout << "Название блюда: ";
            getline(cin, newItem.name);
            cout << "Описание: ";
            getline(cin, newItem.description);
            cout << "Цена: ";
            cin >> newItem.price;
            cout << "Вес (г): ";
            cin >> newItem.weight;
            cin.ignore();
            cout << "Категория (салаты/горячее/напитки и т.д.): ";
            getline(cin, newItem.category);
            newItem.available = true;
            menu.push_back(newItem);
            saveMenu();
            cout << "Блюдо добавлено!\n";
            break;
        }
        case 3: {
            int itemId;
            cout << "ID блюда: ";
            cin >> itemId;
            for (auto& m : menu) {
                if (m.id == itemId && m.restaurantId == rest->id) {
                    cin.ignore();
                    cout << "Новое название (" << m.name << "): ";
                    string newName;
                    getline(cin, newName);
                    if (!newName.empty()) m.name = newName;
                    cout << "Новая цена (" << m.price << "): ";
                    string newPrice;
                    getline(cin, newPrice);
                    if (!newPrice.empty()) m.price = stod(newPrice);
                    saveMenu();
                    cout << "Блюдо обновлено!\n";
                    break;
                }
            }
            break;
        }
        case 4: {
            int itemId;
            cout << "ID блюда для удаления: ";
            cin >> itemId;
            auto it = remove_if(menu.begin(), menu.end(),
                [itemId, rest](const MenuItem& m) { return m.id == itemId && m.restaurantId == rest->id; });
            if (it != menu.end()) {
                menu.erase(it, menu.end());
                saveMenu();
                cout << "Блюдо удалено\n";
            }
            else {
                cout << "Блюдо не найдено\n";
            }
            break;
        }
        case 5: {
            int itemId;
            cout << "ID блюда: ";
            cin >> itemId;
            for (auto& m : menu) {
                if (m.id == itemId && m.restaurantId == rest->id) {
                    m.available = !m.available;
                    saveMenu();
                    cout << "Доступность изменена на " << (m.available ? "доступно" : "недоступно") << "\n";
                    break;
                }
            }
            break;
        }
        }
    } while (choice != 0);
}

void restaurantMenu() {
    int choice;
    do {
        cout << "\n=== Меню ресторана ===\n";
        cout << "1. Просмотр заказов\n";
        cout << "2. Изменить статус заказа\n";
        cout << "3. Управление меню\n";
        cout << "0. Выйти\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            restaurantViewOrders(currentRestaurant);
            break;
        case 2:
            restaurantUpdateOrderStatus(currentRestaurant);
            break;
        case 3:
            restaurantManageMenu(currentRestaurant);
            break;
        }
    } while (choice != 0);
}

Courier* courierLogin() {
    string phone;
    cout << "Номер телефона курьера: ";
    cin >> phone;

    for (auto& c : couriers) {
        if (c.phone == phone) {
            cout << "Добро пожаловать, " << c.firstName << " " << c.lastName << "!\n";
            return &c;
        }
    }

    cout << "Курьер не найден. Пройдите регистрацию.\n";
    Courier newCourier;
    newCourier.id = nextCourierId++;
    cout << "Имя: ";
    cin >> newCourier.firstName;
    cout << "Фамилия: ";
    cin >> newCourier.lastName;
    cout << "Телефон: ";
    cin >> newCourier.phone;
    newCourier.status = "Не в сети";
    newCourier.rating = 5.0;
    newCourier.completedOrders = 0;
    newCourier.totalEarnings = 0;
    couriers.push_back(newCourier);
    saveCouriers();
    cout << "Регистрация завершена! Ваш ID: " << newCourier.id << "\n";
    return &couriers.back();
}

void courierViewActiveOrders(Courier* courier) {
    cout << "\n=== Заказы, готовые к выдаче ===\n";
    for (auto& o : orders) {
        if (o.status == "Готов к выдаче" && o.courierId == -1) {
            string restName;
            for (const auto& r : restaurants) {
                if (r.id == o.restaurantId) restName = r.name;
            }
            cout << "Заказ #" << o.id << " | Ресторан: " << restName
                << " | Адрес доставки: " << o.deliveryAddress << " | Сумма: " << o.total << " руб\n";
        }
    }

    cout << "\n=== Ваши активные заказы ===\n";
    for (auto& o : orders) {
        if (o.courierId == courier->id && o.status != "Доставлен") {
            string restName;
            for (const auto& r : restaurants) {
                if (r.id == o.restaurantId) restName = r.name;
            }
            cout << "Заказ #" << o.id << " | " << restName << " | Статус: " << o.status << "\n";
        }
    }
}

void courierTakeOrder(Courier* courier) {
    int orderId;
    cout << "Введите ID заказа, который хотите взять: ";
    cin >> orderId;

    for (auto& o : orders) {
        if (o.id == orderId && o.status == "Готов к выдаче" && o.courierId == -1) {
            o.courierId = courier->id;
            o.status = "В пути";
            saveOrders();
            cout << "✅ Заказ #" << orderId << " принят в доставку!\n";
            return;
        }
    }
    cout << "Заказ недоступен для взятия\n";
}

void courierUpdateStatus(Courier* courier) {
    cout << "\n=== Ваши заказы ===\n";
    for (auto& o : orders) {
        if (o.courierId == courier->id && o.status != "Доставлен") {
            cout << "Заказ #" << o.id << " | Текущий статус: " << o.status << "\n";
        }
    }

    int orderId;
    cout << "Введите ID заказа: ";
    cin >> orderId;

    for (auto& o : orders) {
        if (o.id == orderId && o.courierId == courier->id) {
            cout << "Новый статус (В пути/Доставлен): ";
            cin >> o.status;

            if (o.status == "Доставлен") {
                courier->completedOrders++;
                double deliveryEarning = 100;
                courier->totalEarnings += deliveryEarning;

                cout << "Оцените доставку (1-5): ";
                int rating;
                cin >> rating;
                courier->rating = (courier->rating * (courier->completedOrders - 1) + rating) / courier->completedOrders;
                saveCouriers();
            }
            saveOrders();
            cout << "Статус обновлён!\n";
            return;
        }
    }
    cout << "Заказ не найден\n";
}

void courierProfile(Courier* courier) {
    cout << "\n=== Профиль курьера ===\n";
    cout << "Имя: " << courier->firstName << " " << courier->lastName << "\n";
    cout << "Телефон: " << courier->phone << "\n";
    cout << "Статус: " << courier->status << "\n";
    cout << "Рейтинг: " << courier->rating << "\n";
    cout << "Доставленных заказов: " << courier->completedOrders << "\n";
    cout << "Общий заработок: " << courier->totalEarnings << " руб\n";

    cout << "\nИзменить статус (На смене/Не в сети): ";
    string newStatus;
    cin >> newStatus;
    if (newStatus == "На смене" || newStatus == "Не в сети") {
        courier->status = newStatus;
        saveCouriers();
        cout << "Статус изменён\n";
    }
}

void courierMenu() {
    int choice;
    do {
        cout << "\n=== Меню курьера ===\n";
        cout << "1. Показать заказы\n";
        cout << "2. Взять заказ\n";
        cout << "3. Обновить статус заказа\n";
        cout << "4. Мой профиль\n";
        cout << "0. Выйти\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            courierViewActiveOrders(currentCourier);
            break;
        case 2:
            courierTakeOrder(currentCourier);
            break;
        case 3:
            courierUpdateStatus(currentCourier);
            break;
        case 4:
            courierProfile(currentCourier);
            break;
        }
    } while (choice != 0);
}

int main() {
    loadAllData();

    if (restaurants.empty()) {
        Restaurant r1 = { nextRestaurantId++, "Пиццерия Маргарита", "ул. Ленина, 10" };
        Restaurant r2 = { nextRestaurantId++, "Суши Wok", "пр. Мира, 25" };
        restaurants.push_back(r1);
        restaurants.push_back(r2);
        saveRestaurants();

        MenuItem m1 = { nextMenuItemId++, r1.id, "Маргарита", "Классическая пицца", 450, 350, "Пицца", true };
        MenuItem m2 = { nextMenuItemId++, r1.id, "Пепперони", "Острая пицца", 550, 400, "Пицца", true };
        MenuItem m3 = { nextMenuItemId++, r2.id, "Филадельфия", "Нежный ролл", 600, 250, "Роллы", true };
        menu.push_back(m1);
        menu.push_back(m2);
        menu.push_back(m3);
        saveMenu();

        PromoCode p1 = { "WELCOME20", 20, false, 1 };
        PromoCode p2 = { "FREEDELIVERY", 10, true, 100 };
        promoCodes.push_back(p1);
        promoCodes.push_back(p2);
        savePromoCodes();
    }

    int roleChoice;
    do {
        cout << "\n========================================\n";
        cout << "   ДОСТАВКА ЕДЫ - CLI ПРИЛОЖЕНИЕ\n";
        cout << "========================================\n";
        cout << "1. Я клиент\n";
        cout << "2. Я ресторан\n";
        cout << "3. Я курьер\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> roleChoice;

        switch (roleChoice) {
        case 1: {
            int authChoice;
            cout << "1. Вход\n2. Регистрация\nВыбор: ";
            cin >> authChoice;
            if (authChoice == 1) {
                currentUser = clientLogin();
                if (currentUser) clientMenu();
            }
            else if (authChoice == 2) {
                clientRegister();
            }
            break;
        }
        case 2: {
            currentRestaurant = restaurantLogin();
            if (currentRestaurant) restaurantMenu();
            break;
        }
        case 3: {
            currentCourier = courierLogin();
            if (currentCourier) courierMenu();
            break;
        }
        }
    } while (roleChoice != 0);

    saveAllData();
    cout << "До свидания!\n";
    return 0;
}