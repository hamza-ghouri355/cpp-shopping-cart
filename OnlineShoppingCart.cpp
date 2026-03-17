#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct CartNode
{
    string Name;
    int Price;
    CartNode* next;
};
CartNode* carthead = NULL;

struct StackNode
{
    CartNode* item;
    StackNode* next;
};
StackNode* top = NULL;

struct QueueNode
{
    string name;
    QueueNode* next;
};
QueueNode* front = NULL;
QueueNode* rear = NULL;

struct StockItem
{
    string name;
    int quantity;
    int price;
};

int orderID = 1000;

void showStock()
{
    StockItem stock[100];
    int n = 0;

    ifstream fin("stock.txt");
    if (!fin)
    {
        cout << "Stock file not found.\n";
        return;
    }

    while (fin >> stock[n].name >> stock[n].quantity >> stock[n].price)
    {
        n++;
    }
    fin.close();


    cout << "\n--- STOCK LIST ---\n";
    cout << "Item\tQty\tPrice\n";

    for (int i = 0; i < n; i++)
    {
        cout << stock[i].name << "\t" << stock[i].quantity << "\t" << stock[i].price << endl;
    }

    char ch;
    cout << "Update stock? (y/n): ";
    cin >> ch;

    if (ch == 'y' || ch == 'Y')
    {
        string name;
        int qty;

        cout << "Enter item name: ";
        cin >> name;

        for (int i = 0; i < n; i++)
        {
            if (stock[i].name == name)
            {
                cout << "Enter new quantity: ";
                cin >> qty;

                if (cin.fail() || qty < 0)
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid quantity.\n";
                    return;
                }

                stock[i].quantity = qty;
                break;
            }
        }

        ofstream fout("stock.txt");
        for (int i = 0; i < n; i++)
        {
            fout << stock[i].name << " "
                << stock[i].quantity << " "
                << stock[i].price << endl;
        }
        fout.close();

        cout << "Stock updated.\n";
    }
}

void AddItems(string name)
{
    StockItem stock[100];
    int n = 0;

    ifstream fin("stock.txt");
    if (!fin)
    {
        cout << "Stock file not found.\n";
        return;
    }

    while (fin >> stock[n].name >> stock[n].quantity >> stock[n].price)
    {
        n++;
    }
    fin.close();

    int index = -1;
    for (int i = 0; i < n; i++)
    {
        if (stock[i].name == name)
        {
            index = i;
        }
    }

    if (index == -1)
    {
        cout << "Item not found in stock.\n";
        return;
    }

    if (stock[index].quantity == 0)
    {
        cout << "Item out of stock.\n";
        return;
    }

    int qty;
    cout << "Enter quantity: ";
    cin >> qty;

    if (cin.fail() || qty <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid quantity.\n";
        return;
    }

    if (qty > stock[index].quantity)
    {
        cout << "Error: Only " << stock[index].quantity << " item(s) available in stock.\n";
        return;
    }

    for (int i = 0; i < qty; i++)
    {
        CartNode* newitem = new CartNode();
        newitem->Name = name;
        newitem->Price = stock[index].price;
        newitem->next = carthead;
        carthead = newitem;

        StackNode* sn = new StackNode();
        sn->item = newitem;
        sn->next = top;
        top = sn;
    }

    stock[index].quantity -= qty;

    ofstream fout("stock.txt");
    for (int i = 0; i < n; i++)
    {
        fout << stock[i].name << " "
            << stock[i].quantity << " "
            << stock[i].price << endl;
    }
    fout.close();

    cout << qty << " item(s) added to cart.\n";
}

void viewCart()
{
    if (carthead == NULL)
    {
        cout << "Cart is empty.\n";
        return;
    }

    cout << "\n--- CART ---\n";
    cout << "Item\tQuantity\tPrice\n";

    CartNode* t = carthead;

    struct TempItem
    {
        string name;
        int count;
        int price;
    };

    TempItem items[100];
    int n = 0;

    while (t != NULL)
    {
        bool found = false;
        for (int i = 0; i < n; i++)  
        {
            if (items[i].name == t->Name)
            {
                items[i].count++;
                found = true;
                break;
            }
        }
        if (!found)
        {
            items[n].name = t->Name;
            items[n].count = 1;
            items[n].price = t->Price;
            n++;
        }
        t = t->next;
    }
    for (int i = 0; i < n; i++)
    {
        cout << items[i].name << "\t" << items[i].count << "\t\tRs." << items[i].price << endl;
    }
}
void undoLast()
{
    if (carthead == NULL || top == NULL)
    {
        cout << "Nothing to undo.\n";
        return;
    }

    CartNode* temp = carthead;
    carthead = carthead->next;

    StackNode* st = top;
    top = top->next;

    delete temp;
    delete st;

    cout << "Last item removed.\n";
}

void deleteItem()
{
    if (!carthead) 
    {
        cout << "Cart is empty.\n";
        return;
    }

    string key;
    int qtyToDelete;

    cout << "Enter item name to delete: ";
    cin >> key;

    cout << "Enter quantity to delete: ";
    cin >> qtyToDelete;

    if (cin.fail() || qtyToDelete <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid quantity.\n";
        return;
    }

    int deletedCount = 0; 
    CartNode* temp = carthead;
    CartNode* prev = NULL;

    while (temp!=NULL && deletedCount < qtyToDelete) 
    {
        if (temp->Name == key)
        {
            CartNode* toDelete = temp;
            if (prev == NULL)
            {
                carthead = temp->next;
                temp = carthead;
            }
            else
            {
                prev->next = temp->next;
                temp = temp->next;
            }

            delete toDelete;
            deletedCount++;
        }
        else
        {
            prev = temp;
            temp = temp->next;
        }
    }
    if (deletedCount == 0)
    {
        cout << "Item not found in cart.\n";
    }
    else
    {
        cout << deletedCount << " item(s) deleted from cart.\n";
    }
}


void total()
{
    int sum = 0;
    CartNode* t = carthead;

    while (t != NULL)
    {
        sum += t->Price;
        t = t->next;
    }

    cout << "Total: Rs." << sum << endl;
}

void placeOrder()
{
    if (carthead == NULL)
    {
        cout << "Cart empty.\n";
        return;
    }

    CartNode* t = carthead;
    int total = 0;
    int count = 0;
    orderID++;

    while (t != NULL)
    {
        total += t->Price;
        count++;

        QueueNode* q = new QueueNode();
        q->name = t->Name;
        q->next = NULL;

        if (!front) 
        {
            front = rear = q;
        }
        else
        {
            rear->next = q;
            rear = q;
        }

        t = t->next;
    }

    cout << "Order ID: " << orderID << endl;
    cout << "Items: " << count << endl;
    cout << "Total: Rs." << total << endl;
    cout << "Order placed.\n";

    carthead = NULL;
    top = NULL;
}

void processOrder()
{
    if (front == NULL)
    {
        cout << "No orders.\n";
        return;
    }

    cout << "Processing order...\n";

    while (front != NULL)
    {
        QueueNode* t = front;
        cout << "Delivered: " << t->name << endl;
        front = front->next;
        delete t;
    }

    rear = NULL;
}

int main()
{
    int choice;
    string name;

    do
    {
        cout << "\n===== ONLINE SHOPPING CART =====\n";
        cout << "1. Show Stock\n";
        cout << "2. Add Item\n";
        cout << "3. Undo Last Item\n";
        cout << "4. View Cart\n";
        cout << "5. View Total\n";
        cout << "6. Delete Item From Cart\n";
        cout << "7. Place Order\n";
        cout << "8. Process Order\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            showStock();
            break;
        }
        case 2:
        {
            while (true)
            {
                cout << "Enter item name (0 to stop): ";
                cin >> name;
                if (name == "0")
                {
                    break;
                }
                AddItems(name);
            }
            break;
        }
        case 3:
        {
            undoLast();
            break;
        }
        case 4:
        {
            viewCart();
            break;
        }
        case 5:
        {
            total();
            break;
        }
        case 6:
        {
            deleteItem();
            break;
        }
        case 7:
        {
            placeOrder();
            break;
        }
        case 8:
        {
            processOrder();
            break;
        }
        case 0:
        {
            cout << "Exiting...\n";
            break;
        }
        default:
        {
            cout << "Invalid choice.\n";
        }
        }
    } while (choice != 0);

    return 0;
}
