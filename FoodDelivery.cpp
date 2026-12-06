
#include <iostream>
#include <string>
#include <cmath>
#include <stdexcept>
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
        if (count == 0) {
            return nullptr;
        }

        T* temp = arr[front];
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
};

// ================= DISPATCHER CLASS =================
class Dispatcher {
private:
    DeliveryPartner partners[3];
    OrderQueue<Order> queue;

public:
    Dispatcher()
        : partners{
            DeliveryPartner(1, "Rahul", 2, 3),
            DeliveryPartner(2, "Aman", 7, 5),
            DeliveryPartner(3, "Rohit", 10, 2)
        } {
        cout << "\n3 Delivery Partners Registered.\n";
    }

    // Create order dynamically
    void createOrder(int id, string name, int x, int y) {
        Order* order = new Order(id, name, x, y);

        try {
            queue.enqueue(order);

            cout << "[QUEUE] Order " << id
                 << " added. Waiting orders: "
                 << queue.size() << endl;
        }
        catch (overflow_error& e) {
            cout << "[EXCEPTION] " << e.what() << endl;
            delete order;
        }
    }

    // Assign nearest available partner
    void dispatchOrders() {
        while (!queue.isEmpty()) {
            int nearest = -1;
            double minDistance = 1e9;

            for (int i = 0; i < 3; i++) {
                if (partners[i].available) {
                    Order* waitingOrder = nullptr;

                    // Get the front order only once
                    // after a free partner is found.
                    if (nearest == -1) {
                        nearest = i;
                        minDistance = 1e9;
                    }
                }
            }

            // Find front order without removing it
            // until a partner is available.
            bool partnerFound = false;

            for (int i = 0; i < 3; i++) {
                if (partners[i].available) {
                    partnerFound = true;
                    break;
                }
            }

            if (!partnerFound) {
                try {
                    throw runtime_error(
                        "No partner available. Order remains in queue."
                    );
                }
                catch (runtime_error& e) {
                    cout << "[WAITING] " << e.what() << endl;
                }
                break;
            }

            // Take the next FIFO order
            Order* order = queue.dequeue();

            // Find nearest available partner
            nearest = -1;
            minDistance = 1e9;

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

            partners[nearest].available = false;
            partners[nearest].currentOrder = order;

            cout << "\n[DISPATCH] Order "
                 << order->orderId
                 << " assigned to "
                 << partners[nearest].name << endl;

            cout << "Distance: " << minDistance << endl;
            cout << "Partner Status: BUSY" << endl;
        }
    }

    // Complete all currently assigned deliveries
    void completeDeliveries() {
        cout << "\n========== DELIVERY COMPLETION ==========\n";

        for (int i = 0; i < 3; i++) {
            if (!partners[i].available &&
                partners[i].currentOrder != nullptr) {

                Order* order = partners[i].currentOrder;

                cout << "\n[DELIVERED] Order "
                     << order->orderId
                     << " delivered by "
                     << partners[i].name << endl;

                delete order;

                partners[i].currentOrder = nullptr;
                partners[i].available = true;

                cout << "[AVAILABLE] "
                     << partners[i].name
                     << " is now FREE.\n";
            }
        }
    }

    // Display partner status
    void showPartners() {
        cout << "\n========== PARTNER STATUS ==========\n";

        for (int i = 0; i < 3; i++) {
            cout << partners[i].name << " : "
                 << (partners[i].available ?
                     "AVAILABLE" : "BUSY") << endl;
        }
    }

    // Check whether any partner is busy
    bool anyBusy() {
        for (int i = 0; i < 3; i++) {
            if (!partners[i].available) {
                return true;
            }
        }
        return false;
    }

    // Cleanup remaining dynamic memory
    ~Dispatcher() {
        while (!queue.isEmpty()) {
            delete queue.dequeue();
        }

        for (int i = 0; i < 3; i++) {
            delete partners[i].currentOrder;
        }
    }
};

// ================= MAIN FUNCTION =================
int main() {
    cout << "====================================\n";
    cout << " FOOD DELIVERY ORDER DISPATCHER\n";
    cout << "====================================\n";

    Dispatcher dispatcher;

    // Create 10 orders
    cout << "\n========== CREATING 10 ORDERS ==========\n";

    dispatcher.createOrder(101, "Amit", 3, 4);
    dispatcher.createOrder(102, "Ravi", 8, 6);
    dispatcher.createOrder(103, "Sumit", 5, 5);
    dispatcher.createOrder(104, "Karan", 1, 2);
    dispatcher.createOrder(105, "Priya", 9, 3);
    dispatcher.createOrder(106, "Neha", 6, 7);
    dispatcher.createOrder(107, "Ankit", 2, 8);
    dispatcher.createOrder(108, "Pooja", 10, 5);
    dispatcher.createOrder(109, "Vikas", 4, 3);
    dispatcher.createOrder(110, "Rohit", 7, 2);

    // First dispatch
    cout << "\n========== FIRST DISPATCH ==========\n";
    dispatcher.dispatchOrders();

    dispatcher.showPartners();

    // Retry pending orders after delivery completion
    int round = 1;

    while (dispatcher.anyBusy() || round == 1) {
        cout << "\n\n========== DELIVERY ROUND "
             << round << " ==========\n";

        dispatcher.completeDeliveries();

        cout << "\n[RETRY] Checking pending orders...\n";
        dispatcher.dispatchOrders();

        dispatcher.showPartners();

        round++;

        if (!dispatcher.anyBusy()) {
            break;
        }
    }

    cout << "\n====================================\n";
    cout << " ALL ORDERS PROCESSED SUCCESSFULLY\n";
    cout << "====================================\n";

    return 0;
}
