
#include <iostream>
#include <string>
#include <cmath>
#include <stdexcept>
#include <limits>
using namespace std;

// ================= ORDER CLASS =================
class Order {
public:
    int orderId;
    string customerName;
    int x, y;

    Order(int id, string name, int a, int b) {
        orderId = id;
        customerName = name;
        x = a;
        y = b;

        cout << "\n[NEW ORDER] Order " << orderId
             << " created for " << customerName << endl;
    }

    ~Order() {
        cout << "[MEMORY RELEASED] Order "
             << orderId << endl;
    }
};

// ============== DELIVERY PARTNER CLASS ==============
class DeliveryPartner {
public:
    int partnerId;
    string name;
    int x, y;
    bool available;
    Order* currentOrder;

    DeliveryPartner(int id, string n, int a, int b) {
        partnerId = id;
        name = n;
        x = a;
        y = b;
        available = true;
        currentOrder = nullptr;
    }

    double distance(int ox, int oy) {
        return sqrt(pow(x - ox, 2) + pow(y - oy, 2));
    }
};

// ================= TEMPLATE QUEUE =================
template <class T>
class OrderQueue {
private:
    T* arr[10];
    int front, rear, count;

public:
    OrderQueue() {
        front = 0;
        rear = -1;
        count = 0;

        for (int i = 0; i < 10; i++)
            arr[i] = nullptr;
    }

    void enqueue(T* order) {
        if (count == 10) {
            throw overflow_error("Order Queue is FULL!");
        }

        rear = (rear + 1) % 10;
        arr[rear] = order;
        count++;
    }

    T* dequeue() {
        if (count == 0)
            return nullptr;

        T* temp = arr[front];
        arr[front] = nullptr;

        front = (front + 1) % 10;
        count--;

        return temp;
    }

    bool isEmpty() {
        return count == 0;
    }

    int size() {
        return count;
    }

    void displayPending() {
        if (count == 0) {
            cout << "\nNo pending orders.\n";
            return;
        }

        cout << "\n========== PENDING ORDERS ==========\n";

        for (int i = 0; i < count; i++) {
            int index = (front + i) % 10;

            cout << "Order ID: " << arr[index]->orderId
                 << " | Customer: "
                 << arr[index]->customerName << endl;
        }
    }
};

// ================= DISPATCHER CLASS =================
class Dispatcher {
private:
    DeliveryPartner partners[3];
    OrderQueue<Order> queue;

    struct OrderRecord {
        int id;
        string name;
        int x, y;
        string status;
    };

    OrderRecord records[10];
    int totalOrders;
    int nextOrderId;

    // Find order record
    int findRecord(int id) {
        for (int i = 0; i < totalOrders; i++) {
            if (records[i].id == id)
                return i;
        }

        return -1;
    }

public:
    Dispatcher()
        : partners{
            DeliveryPartner(1, "Rahul", 2, 3),
            DeliveryPartner(2, "Aman", 7, 5),
            DeliveryPartner(3, "Rohit", 10, 2)
        } {

        totalOrders = 0;
        nextOrderId = 101;

        cout << "\n3 Delivery Partners Registered.\n";
    }

    // ========== CREATE ORDER ==========
    void createOrder(string name, int x, int y) {
        if (totalOrders >= 10) {
            cout << "\nMaximum 10 orders allowed!\n";
            return;
        }

        Order* order = new Order(nextOrderId, name, x, y);

        try {
            queue.enqueue(order);

            records[totalOrders].id = nextOrderId;
            records[totalOrders].name = name;
            records[totalOrders].x = x;
            records[totalOrders].y = y;
            records[totalOrders].status = "Pending";

            totalOrders++;
            nextOrderId++;

            cout << "[QUEUE] Order added successfully.\n";
            cout << "Waiting Orders: " << queue.size() << endl;
        }
        catch (overflow_error& e) {
            cout << "[EXCEPTION] " << e.what() << endl;
            delete order;
        }
    }

    // ========== DISPATCH ORDERS ==========
    void dispatchOrders() {
        if (queue.isEmpty()) {
            cout << "\nNo pending orders to dispatch.\n";
            return;
        }

        bool dispatched = false;

        while (!queue.isEmpty()) {
            int nearest = -1;
            double minDistance = 1e9;

            // Check for an available partner
            for (int i = 0; i < 3; i++) {
                if (partners[i].available) {
                    nearest = i;
                    break;
                }
            }

            // No partner available: handle exception
            if (nearest == -1) {
                try {
                    throw runtime_error(
                        "No partner available. Order remains in queue."
                    );
                }
                catch (runtime_error& e) {
                    cout << "\n[EXCEPTION] " << e.what() << endl;
                }

                break;
            }

            // Get next FIFO order
            Order* order = queue.dequeue();

            // Find nearest available partner
            nearest = -1;

            for (int i = 0; i < 3; i++) {
                if (partners[i].available) {
                    double d = partners[i].distance(
                        order->x, order->y
                    );

                    if (d < minDistance) {
                        minDistance = d;
                        nearest = i;
                    }
                }
            }

            // Assign order
            partners[nearest].available = false;
            partners[nearest].currentOrder = order;

            int index = findRecord(order->orderId);

            if (index != -1) {
                records[index].status =
                    "Assigned to " + partners[nearest].name;
            }

            cout << "\n========== DISPATCH TRACE ==========\n";
            cout << "Order ID: " << order->orderId << endl;
            cout << "Customer: " << order->customerName << endl;
            cout << "Assigned Partner: "
                 << partners[nearest].name << endl;
            cout << "Distance: " << minDistance << endl;
            cout << "Partner Status: BUSY\n";

            dispatched = true;
        }

        if (!dispatched)
            cout << "\nNo order was dispatched.\n";
    }

    // ========== COMPLETE DELIVERY ==========
    void completeDelivery(int id) {
        if (id < 1 || id > 3) {
            cout << "\nInvalid partner ID!\n";
            return;
        }

        DeliveryPartner& partner = partners[id - 1];

        if (partner.available ||
            partner.currentOrder == nullptr) {

            cout << "\nThis partner has no active delivery.\n";
            return;
        }

        Order* order = partner.currentOrder;

        cout << "\n========== DELIVERY COMPLETED ==========\n";
        cout << "Order ID: " << order->orderId << endl;
        cout << "Customer: " << order->customerName << endl;
        cout << "Delivered By: " << partner.name << endl;

        int index = findRecord(order->orderId);

        if (index != -1)
            records[index].status = "Delivered";

        // Update partner location
        partner.x = order->x;
        partner.y = order->y;

        // Free dynamic memory
        delete order;

        partner.currentOrder = nullptr;
        partner.available = true;

        cout << "[AVAILABLE] "
             << partner.name << " is now FREE.\n";

        cout << "Select Dispatch Orders to assign pending orders.\n";
    }

    // ========== DISPLAY ALL ORDERS ==========
    void displayAllOrders() {
        if (totalOrders == 0) {
            cout << "\nNo orders created yet.\n";
            return;
        }

        cout << "\n========== ALL ORDERS ==========\n";

        for (int i = 0; i < totalOrders; i++) {
            cout << "\nOrder ID: " << records[i].id
                 << "\nCustomer: " << records[i].name
                 << "\nLocation: (" << records[i].x
                 << ", " << records[i].y << ")"
                 << "\nStatus: " << records[i].status
                 << "\n";
        }
    }

    // ========== SHOW PARTNERS ==========
    void showPartners() {
        cout << "\n========== DELIVERY PARTNERS ==========\n";

        for (int i = 0; i < 3; i++) {
            cout << "\nPartner ID: " << partners[i].partnerId
                 << "\nName: " << partners[i].name
                 << "\nStatus: "
                 << (partners[i].available ?
                     "AVAILABLE" : "BUSY");

            if (partners[i].currentOrder != nullptr) {
                cout << "\nCurrent Order: "
                     << partners[i].currentOrder->orderId;
            }

            cout << "\n";
        }
    }

    // ========== SHOW PENDING ORDERS ==========
    void showPendingOrders() {
        queue.displayPending();
    }

    // ========== DESTRUCTOR ==========
    ~Dispatcher() {
        while (!queue.isEmpty()) {
            delete queue.dequeue();
        }

        for (int i = 0; i < 3; i++) {
            delete partners[i].currentOrder;
            partners[i].currentOrder = nullptr;
        }

        cout << "\n[DISPATCHER] Memory cleanup completed.\n";
    }
};

// ================= MAIN FUNCTION =================
int main() {
    Dispatcher dispatcher;
    int choice;

    while (true) {
        cout << "\n====================================\n";
        cout << "    FOOD DELIVERY ORDER DISPATCHER\n";
        cout << "====================================\n";

        cout << "1. Place New Order\n";
        cout << "2. Display All Orders\n";
        cout << "3. Show Delivery Partners\n";
        cout << "4. Dispatch Orders\n";
        cout << "5. Complete Delivery\n";
        cout << "6. Show Pending Orders\n";
        cout << "7. Exit\n";

        cout << "====================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {

        case 1: {
            string name;
            int x, y;

            cout << "Enter Customer Name: ";
            getline(cin >> ws, name);

            if (name.empty()) {
                cout << "Customer name cannot be empty.\n";
                break;
            }

            cout << "Enter X Coordinate: ";

            if (!(cin >> x)) {
                cout << "Invalid coordinate!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            cout << "Enter Y Coordinate: ";

            if (!(cin >> y)) {
                cout << "Invalid coordinate!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            dispatcher.createOrder(name, x, y);
            break;
        }

        case 2:
            dispatcher.displayAllOrders();
            break;

        case 3:
            dispatcher.showPartners();
            break;

        case 4:
            dispatcher.dispatchOrders();
            break;

        case 5: {
            int id;

            cout << "\nEnter Partner ID:\n";
            cout << "1. Rahul\n";
            cout << "2. Aman\n";
            cout << "3. Rohit\n";
            cout << "Partner ID: ";

            if (!(cin >> id)) {
                cout << "Invalid input!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            dispatcher.completeDelivery(id);
            break;
        }

        case 6:
            dispatcher.showPendingOrders();
            break;

        case 7:
            cout << "\nThank you for using Food Delivery Dispatcher!\n";
            return 0;

        default:
            cout << "\nInvalid choice! Please try again.\n";
        }
    }

    return 0;
}
