#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <cstdlib>

using namespace std;

// ------------------------------------------------------------
// INPUT VALIDATION FUNCTIONS
// ------------------------------------------------------------

int readInt(const string& message)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& message)
{
    double value;

    while (true)
    {
        cout << message;

        if (cin >> value && value >= 0)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please enter a valid non-negative number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& message)
{
    string value;

    while (true)
    {
        cout << message;
        getline(cin, value);

        if (!value.empty())
        {
            // Keep the file separator out of stored text.
            for (int i = 0; i < (int)value.length(); i++)
            {
                if (value[i] == '|')
                    value[i] = '/';
            }
            return value;
        }

        cout << "Input cannot be empty. Please try again.\n";
    }
}

// ------------------------------------------------------------
// MODULE 1: FOOD MENU MANAGEMENT USING SINGLY LINKED LIST
// Member: Muhammad Sareer
// ------------------------------------------------------------

struct FoodNode
{
    int id;
    string name;
    string category;
    double price;
    FoodNode* next;

    FoodNode(int foodId, string foodName, string foodCategory, double foodPrice)
    {
        id = foodId;
        name = foodName;
        category = foodCategory;
        price = foodPrice;
        next = NULL;
    }
};

class FoodMenu
{
private:
    FoodNode* head;
    int nextId;

public:
    FoodMenu()
    {
        head = NULL;
        nextId = 1;
        loadFromFile();
    }

    ~FoodMenu()
    {
        saveToFile();
        clearList();
    }

    void clearList()
    {
        FoodNode* current = head;

        while (current != NULL)
        {
            FoodNode* temp = current;
            current = current->next;
            delete temp;
        }

        head = NULL;
    }

    FoodNode* findFood(int id)
    {
        FoodNode* current = head;

        while (current != NULL)
        {
            if (current->id == id)
                return current;

            current = current->next;
        }

        return NULL;
    }

    void addFood()
    {
        cout << "\n--- Add New Food Item ---\n";

        string name = readText("Enter food name: ");
        string category = readText("Enter food category: ");
        double price = readDouble("Enter food price: ");

        FoodNode* newNode = new FoodNode(nextId, name, category, price);

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            FoodNode* current = head;

            while (current->next != NULL)
                current = current->next;

            current->next = newNode;
        }

        cout << "Food item added successfully. Food ID: " << nextId << "\n";
        nextId++;
        saveToFile();
    }

    void displayFoods()
    {
        cout << "\n---------------- FOOD MENU ----------------\n";

        if (head == NULL)
        {
            cout << "No food items are available.\n";
            return;
        }

        cout << left << setw(8) << "ID"
             << setw(25) << "Food Name"
             << setw(20) << "Category"
             << "Price\n";

        cout << "-------------------------------------------------------------\n";

        FoodNode* current = head;

        while (current != NULL)
        {
            cout << left << setw(8) << current->id
                 << setw(25) << current->name
                 << setw(20) << current->category
                 << fixed << setprecision(2) << current->price << "\n";

            current = current->next;
        }
    }

    void searchFood()
    {
        int id = readInt("Enter food ID to search: ");
        FoodNode* food = findFood(id);

        if (food == NULL)
        {
            cout << "Food item not found.\n";
            return;
        }

        cout << "\nFood found:\n";
        cout << "ID       : " << food->id << "\n";
        cout << "Name     : " << food->name << "\n";
        cout << "Category : " << food->category << "\n";
        cout << "Price    : " << fixed << setprecision(2) << food->price << "\n";
    }

    void updateFood()
    {
        int id = readInt("Enter food ID to update: ");
        FoodNode* food = findFood(id);

        if (food == NULL)
        {
            cout << "Food item not found.\n";
            return;
        }

        cout << "Enter new details:\n";
        food->name = readText("New food name: ");
        food->category = readText("New category: ");
        food->price = readDouble("New price: ");

        cout << "Food item updated successfully.\n";
        saveToFile();
    }

    void deleteFood()
    {
        int id = readInt("Enter food ID to delete: ");

        FoodNode* current = head;
        FoodNode* previous = NULL;

        while (current != NULL && current->id != id)
        {
            previous = current;
            current = current->next;
        }

        if (current == NULL)
        {
            cout << "Food item not found.\n";
            return;
        }

        if (previous == NULL)
            head = current->next;
        else
            previous->next = current->next;

        delete current;

        cout << "Food item deleted successfully.\n";
        saveToFile();
    }

    void saveToFile()
    {
        ofstream file("foodmenu.txt");

        if (!file)
        {
            cout << "Warning: Could not save food menu file.\n";
            return;
        }

        FoodNode* current = head;

        while (current != NULL)
        {
            file << current->id << "|"
                 << current->name << "|"
                 << current->category << "|"
                 << current->price << "\n";

            current = current->next;
        }

        file.close();
    }

    void loadFromFile()
    {
        ifstream file("foodmenu.txt");

        if (!file)
            return;

        int id;
        string name, category;
        double price;
        int largestId = 0;

        while (file >> id)
        {
            if (file.peek() == '|')
                file.ignore();

            if (!getline(file, name, '|'))
                break;

            if (!getline(file, category, '|'))
                break;

            if (!(file >> price))
                break;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            FoodNode* newNode = new FoodNode(id, name, category, price);

            if (head == NULL)
                head = newNode;
            else
            {
                FoodNode* current = head;
                while (current->next != NULL)
                    current = current->next;
                current->next = newNode;
            }

            if (id > largestId)
                largestId = id;
        }

        nextId = largestId + 1;
        file.close();
    }

    void menu()
    {
        int choice;

        do
        {
            cout << "\n========== FOOD MENU MANAGEMENT ==========\n";
            cout << "1. Add Food Item\n";
            cout << "2. Display Food Menu\n";
            cout << "3. Search Food Item\n";
            cout << "4. Update Food Item\n";
            cout << "5. Delete Food Item\n";
            cout << "0. Back to Main Menu\n";

            choice = readInt("Enter your choice: ");

            switch (choice)
            {
                case 1: addFood(); break;
                case 2: displayFoods(); break;
                case 3: searchFood(); break;
                case 4: updateFood(); break;
                case 5: deleteFood(); break;
                case 0: break;
                default: cout << "Invalid choice. Try again.\n";
            }
        }
        while (choice != 0);
    }
};

// ------------------------------------------------------------
// MODULE 2: CUSTOMER MANAGEMENT USING HASH TABLE
// Member: Raja Saif
// Collision handling: Separate Chaining
// ------------------------------------------------------------

const int TABLE_SIZE = 101;

struct CustomerNode
{
    int id;
    string name;
    string phone;
    CustomerNode* next;

    CustomerNode(int customerId, string customerName, string customerPhone)
    {
        id = customerId;
        name = customerName;
        phone = customerPhone;
        next = NULL;
    }
};

class CustomerTable
{
private:
    CustomerNode* table[TABLE_SIZE];
    int nextId;

    int hashFunction(int id)
    {
        if (id < 0)
            id = -id;

        return id % TABLE_SIZE;
    }

public:
    CustomerTable()
    {
        nextId = 1;

        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = NULL;

        loadFromFile();
    }

    ~CustomerTable()
    {
        saveToFile();

        for (int i = 0; i < TABLE_SIZE; i++)
        {
            CustomerNode* current = table[i];

            while (current != NULL)
            {
                CustomerNode* temp = current;
                current = current->next;
                delete temp;
            }

            table[i] = NULL;
        }
    }

    CustomerNode* findCustomer(int id)
    {
        int index = hashFunction(id);
        CustomerNode* current = table[index];

        while (current != NULL)
        {
            if (current->id == id)
                return current;

            current = current->next;
        }

        return NULL;
    }

    void addCustomer()
    {
        cout << "\n--- Register New Customer ---\n";

        string name = readText("Enter customer name: ");
        string phone = readText("Enter phone number: ");

        int index = hashFunction(nextId);
        CustomerNode* newNode = new CustomerNode(nextId, name, phone);

        // Insert at the beginning of the bucket's linked list.
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Customer registered successfully. Customer ID: "
             << nextId << "\n";

        nextId++;
        saveToFile();
    }

    void searchCustomer()
    {
        int id = readInt("Enter customer ID to search: ");
        CustomerNode* customer = findCustomer(id);

        if (customer == NULL)
        {
            cout << "Customer not found.\n";
            return;
        }

        cout << "\nCustomer found:\n";
        cout << "ID    : " << customer->id << "\n";
        cout << "Name  : " << customer->name << "\n";
        cout << "Phone : " << customer->phone << "\n";
    }

    void displayCustomers()
    {
        cout << "\n------------- CUSTOMER LIST -------------\n";

        bool found = false;

        cout << left << setw(10) << "ID"
             << setw(30) << "Customer Name"
             << "Phone Number\n";

        cout << "------------------------------------------------------\n";

        for (int i = 0; i < TABLE_SIZE; i++)
        {
            CustomerNode* current = table[i];

            while (current != NULL)
            {
                found = true;

                cout << left << setw(10) << current->id
                     << setw(30) << current->name
                     << current->phone << "\n";

                current = current->next;
            }
        }

        if (!found)
            cout << "No customers registered yet.\n";
    }

    void saveToFile()
    {
        ofstream file("customers.txt");

        if (!file)
        {
            cout << "Warning: Could not save customer file.\n";
            return;
        }

        for (int i = 0; i < TABLE_SIZE; i++)
        {
            CustomerNode* current = table[i];

            while (current != NULL)
            {
                file << current->id << "|"
                     << current->name << "|"
                     << current->phone << "\n";

                current = current->next;
            }
        }

        file.close();
    }

    void loadFromFile()
    {
        ifstream file("customers.txt");

        if (!file)
            return;

        int id;
        string name, phone;
        int largestId = 0;

        while (file >> id)
        {
            if (file.peek() == '|')
                file.ignore();

            if (!getline(file, name, '|'))
                break;

            if (!getline(file, phone))
                break;

            int index = hashFunction(id);
            CustomerNode* newNode = new CustomerNode(id, name, phone);

            newNode->next = table[index];
            table[index] = newNode;

            if (id > largestId)
                largestId = id;
        }

        nextId = largestId + 1;
        file.close();
    }

    void menu()
    {
        int choice;

        do
        {
            cout << "\n========== CUSTOMER MANAGEMENT ==========\n";
            cout << "1. Register Customer\n";
            cout << "2. Search Customer\n";
            cout << "3. Display All Customers\n";
            cout << "0. Back to Main Menu\n";

            choice = readInt("Enter your choice: ");

            switch (choice)
            {
                case 1: addCustomer(); break;
                case 2: searchCustomer(); break;
                case 3: displayCustomers(); break;
                case 0: break;
                default: cout << "Invalid choice. Try again.\n";
            }
        }
        while (choice != 0);
    }
};

// ------------------------------------------------------------
// MODULE 3: ORDER MANAGEMENT USING LINKED QUEUE
// Member: Malik Muhammad Shaheer
// FIFO: First In, First Out
// ------------------------------------------------------------

struct OrderNode
{
    int orderId;
    int customerId;
    int foodId;
    string foodName;
    double unitPrice;
    int quantity;
    OrderNode* next;

    OrderNode(int oId, int cId, int fId, string fName,
              double price, int qty)
    {
        orderId = oId;
        customerId = cId;
        foodId = fId;
        foodName = fName;
        unitPrice = price;
        quantity = qty;
        next = NULL;
    }
};

class OrderQueue
{
private:
    OrderNode* front;
    OrderNode* rear;
    int nextOrderId;

public:
    OrderQueue()
    {
        front = NULL;
        rear = NULL;
        nextOrderId = 1;
        loadFromFile();
    }

    ~OrderQueue()
    {
        saveToFile();

        while (front != NULL)
        {
            OrderNode* temp = front;
            front = front->next;
            delete temp;
        }

        rear = NULL;
    }

    bool isEmpty()
    {
        return front == NULL;
    }

    void enqueue(int customerId, int foodId, string foodName,
                 double price, int quantity)
    {
        OrderNode* newNode = new OrderNode(
            nextOrderId, customerId, foodId,
            foodName, price, quantity
        );

        if (rear == NULL)
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }

        cout << "Order placed successfully. Order ID: "
             << nextOrderId << "\n";

        nextOrderId++;
        saveToFile();
    }

    void placeOrder(CustomerTable& customers, FoodMenu& foods)
    {
        cout << "\n--- Place New Order ---\n";

        int customerId = readInt("Enter customer ID: ");
        CustomerNode* customer = customers.findCustomer(customerId);

        if (customer == NULL)
        {
            cout << "Customer ID does not exist. Register the customer first.\n";
            return;
        }

        foods.displayFoods();

        int foodId = readInt("Enter food ID: ");
        FoodNode* food = foods.findFood(foodId);

        if (food == NULL)
        {
            cout << "Food ID does not exist.\n";
            return;
        }

        int quantity;

        do
        {
            quantity = readInt("Enter quantity: ");

            if (quantity <= 0)
                cout << "Quantity must be greater than zero.\n";
        }
        while (quantity <= 0);

        enqueue(customerId, foodId, food->name, food->price, quantity);
    }

    void displayOrders()
    {
        cout << "\n-------------- PENDING ORDERS --------------\n";

        if (isEmpty())
        {
            cout << "There are no pending orders.\n";
            return;
        }

        cout << left << setw(10) << "Order ID"
             << setw(12) << "Customer"
             << setw(10) << "Food ID"
             << setw(22) << "Food Name"
             << setw(10) << "Quantity"
             << "Total\n";

        cout << "--------------------------------------------------------------------------\n";

        OrderNode* current = front;

        while (current != NULL)
        {
            double total = current->unitPrice * current->quantity;

            cout << left << setw(10) << current->orderId
                 << setw(12) << current->customerId
                 << setw(10) << current->foodId
                 << setw(22) << current->foodName
                 << setw(10) << current->quantity
                 << fixed << setprecision(2) << total << "\n";

            current = current->next;
        }
    }

    void processNextOrder()
    {
        if (isEmpty())
        {
            cout << "No pending order to process.\n";
            return;
        }

        OrderNode* temp = front;
        double total = temp->unitPrice * temp->quantity;

        cout << "\n========== ORDER BILL ==========\n";
        cout << "Order ID       : " << temp->orderId << "\n";
        cout << "Customer ID    : " << temp->customerId << "\n";
        cout << "Food           : " << temp->foodName << "\n";
        cout << "Unit Price     : " << fixed << setprecision(2)
             << temp->unitPrice << "\n";
        cout << "Quantity       : " << temp->quantity << "\n";
        cout << "Total Amount   : " << total << "\n";
        cout << "Order processed successfully.\n";
        cout << "================================\n";

        // Remove the front node because a queue follows FIFO.
        front = front->next;

        if (front == NULL)
            rear = NULL;

        delete temp;
        saveToFile();
    }

    void cancelOrder()
    {
        if (isEmpty())
        {
            cout << "There are no pending orders.\n";
            return;
        }

        int id = readInt("Enter order ID to cancel: ");

        OrderNode* current = front;
        OrderNode* previous = NULL;

        while (current != NULL && current->orderId != id)
        {
            previous = current;
            current = current->next;
        }

        if (current == NULL)
        {
            cout << "Order not found.\n";
            return;
        }

        if (previous == NULL)
            front = current->next;
        else
            previous->next = current->next;

        if (current == rear)
            rear = previous;

        delete current;

        cout << "Order cancelled successfully.\n";
        saveToFile();
    }

    void saveToFile()
    {
        ofstream file("orders.txt");

        if (!file)
        {
            cout << "Warning: Could not save orders file.\n";
            return;
        }

        OrderNode* current = front;

        while (current != NULL)
        {
            file << current->orderId << "|"
                 << current->customerId << "|"
                 << current->foodId << "|"
                 << current->foodName << "|"
                 << current->unitPrice << "|"
                 << current->quantity << "\n";

            current = current->next;
        }

        file.close();
    }

    void loadFromFile()
    {
        ifstream file("orders.txt");

        if (!file)
            return;

        int orderId, customerId, foodId, quantity;
        string foodName;
        double price;
        int largestId = 0;

        while (file >> orderId)
        {
            if (file.peek() == '|')
                file.ignore();

            if (!getline(file, foodName, '|'))
                break;

            // The first field after order ID is customer ID.
            // Re-read the line in a simpler, complete format.
            // This block is replaced below by line-based parsing.
            break;
        }

        file.close();

        // Read each saved order line safely.
        ifstream input("orders.txt");
        string line;

        while (getline(input, line))
        {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);
            size_t p4 = line.find('|', p3 + 1);
            size_t p5 = line.find('|', p4 + 1);

            if (p1 == string::npos || p2 == string::npos ||
                p3 == string::npos || p4 == string::npos ||
                p5 == string::npos)
                continue;

            orderId = atoi(line.substr(0, p1).c_str());
            customerId = atoi(line.substr(p1 + 1, p2 - p1 - 1).c_str());
            foodId = atoi(line.substr(p2 + 1, p3 - p2 - 1).c_str());
            foodName = line.substr(p3 + 1, p4 - p3 - 1);
            price = atof(line.substr(p4 + 1, p5 - p4 - 1).c_str());
            quantity = atoi(line.substr(p5 + 1).c_str());

            if (orderId <= 0 || customerId <= 0 || foodId <= 0 ||
                price < 0 || quantity <= 0)
                continue;

            OrderNode* newNode = new OrderNode(
                orderId, customerId, foodId,
                foodName, price, quantity
            );

            if (rear == NULL)
                front = rear = newNode;
            else
            {
                rear->next = newNode;
                rear = newNode;
            }

            if (orderId > largestId)
                largestId = orderId;
        }

        input.close();
        nextOrderId = largestId + 1;
    }

    void menu(CustomerTable& customers, FoodMenu& foods)
    {
        int choice;

        do
        {
            cout << "\n========== ORDER MANAGEMENT ==========\n";
            cout << "1. Place New Order\n";
            cout << "2. Display Pending Orders\n";
            cout << "3. Process Next Order\n";
            cout << "4. Cancel Order\n";
            cout << "0. Back to Main Menu\n";

            choice = readInt("Enter your choice: ");

            switch (choice)
            {
                case 1: placeOrder(customers, foods); break;
                case 2: displayOrders(); break;
                case 3: processNextOrder(); break;
                case 4: cancelOrder(); break;
                case 0: break;
                default: cout << "Invalid choice. Try again.\n";
            }
        }
        while (choice != 0);
    }
};

// ------------------------------------------------------------
// MAIN FUNCTION: INTEGRATION OF ALL THREE MODULES
// ------------------------------------------------------------

int main()
{
    FoodMenu foods;
    CustomerTable customers;
    OrderQueue orders;

    int choice;

    do
    {
        cout << "\n============================================\n";
        cout << "       ONLINE FOOD ORDERING SYSTEM\n";
        cout << "============================================\n";
        cout << "1. Food Menu Management\n";
        cout << "2. Customer Management\n";
        cout << "3. Order Management\n";
        cout << "0. Exit\n";
        cout << "============================================\n";

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
            case 1:
                foods.menu();
                break;

            case 2:
                customers.menu();
                break;

            case 3:
                orders.menu(customers, foods);
                break;

            case 0:
                cout << "\nThank you for using the Online Food Ordering System.\n";
                cout << "All data will be saved automatically.\n";
                break;

            default:
                cout << "Invalid choice. Please select again.\n";
        }
    }
    while (choice != 0);

    return 0;
}
