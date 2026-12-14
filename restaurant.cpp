// Interactive Restaurant Ordering & Dining Experience System
// Usage: website writes input.txt -> this program runs -> writes output.txt

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_MENU = 20;     // most dishes on the menu
const int MAX_ORDER = 20;    // most lines in one order
const int MAX_QUEUE = 50;    // most orders waiting in the kitchen
const int MAX_QTY = 10;      // most plates of one dish
const int TAX_PERCENT = 5;   // example rate
const int DISCOUNT_LIMIT = 2000;
const int DISCOUNT_PERCENT = 10;

// ---------------- MEMBER 1: MENU ----------------
// menu.txt line: code name price seconds
// menu[i][0] = price, menu[i][1] = cooking seconds
// returns how many dishes were loaded
int loadMenu(string names[], int menu[][2])
{
    ifstream file("menu.txt");
    int count = 0;
    int code, price, seconds;
    string name;

    while (count < MAX_MENU && file >> code >> name >> price >> seconds)
    {
        if (price > 0 && seconds > 0)
        {
            names[count] = name;
            menu[count][0] = price;
            menu[count][1] = seconds;
            count++;
        }
    }
    file.close();
    return count;
}

// ---------------- MEMBER 2: ORDER TAKING ----------------
// order[i][0] = dish code, order[i][1] = quantity
// returns number of order lines, or 0 if the order is wrong
int takeOrder(ifstream &input, int order[][2], int menuCount)
{
    int lines = 0;
    input >> lines;

    if (lines < 1 || lines > MAX_ORDER)
        return 0;

    for (int i = 0; i < lines; i++)
    {
        int code = 0, qty = 0;
        input >> code >> qty;

        if (code < 1 || code > menuCount)
            return 0;
        if (qty < 1 || qty > MAX_QTY)
            return 0;

        order[i][0] = code;
        order[i][1] = qty;
    }
    return lines;
}

// ---------------- MEMBER 3: KITCHEN (CHEF) ----------------
// RECURSION: total cooking time = last line + total of the lines before it
int cookingTime(int order[][2], int lines, int menu[][2])
{
    if (lines == 0)                      // base case: no lines left
        return 0;
    int index = order[lines - 1][0] - 1; // code 1 is at index 0
    return menu[index][1] * order[lines - 1][1]
           + cookingTime(order, lines - 1, menu);   // recursive call
}

// removes the oldest order (first come, first served)
void serveNextOrder()
{
    int queue[MAX_QUEUE][2];   // [0] = customer number, [1] = seconds
    int count = 0;

    ifstream in("queue.txt");
    while (count < MAX_QUEUE && in >> queue[count][0] >> queue[count][1])
        count++;
    in.close();

    ofstream out("output.txt");
    if (count == 0)
    {
        out << "STATUS ERROR" << endl;
        out << "MESSAGE No_orders_waiting" << endl;
    }
    else
    {
        out << "STATUS OK" << endl;
        out << "SERVED c" << queue[0][0] << endl;
        out << "REMAINING " << count - 1 << endl;

        // rewrite the queue without the first order
        ofstream save("queue.txt");
        for (int i = 1; i < count; i++)
            save << queue[i][0] << " " << queue[i][1] << endl;
        save.close();
    }
    out.close();
}

// ---------------- MEMBER 4: WAITER (ID + QUEUE) ----------------
// returns the new customer number, or 0 if the kitchen is full
// waitTime[0] receives the total waiting seconds
int addToQueue(int cookTime, int *waitTime)
{
    int count = 0, number, seconds;
    int total = 0;

    ifstream in("queue.txt");
    while (in >> number >> seconds)
    {
        total = total + seconds;
        count++;
    }
    in.close();

    if (count >= MAX_QUEUE)
        return 0;

    int last = 0;
    ifstream counterIn("counter.txt");
    counterIn >> last;          // stays 0 if file does not exist
    counterIn.close();
    int customer = last + 1;

    ofstream counterOut("counter.txt");
    counterOut << customer << endl;
    counterOut.close();

    ofstream out("queue.txt", ios::app);   // add at the end
    out << customer << " " << cookTime << endl;
    out.close();

    *waitTime = total + cookTime;   // POINTER: writes into main's variable
    return customer;
}

// ---------------- MEMBER 5: BILLING ----------------
void generateBill(int customer, string customerName, int order[][2], int lines,
                  string names[], int menu[][2], int cookTime, int waitTime)
{
    ofstream out("output.txt");
    out << "STATUS OK" << endl;
    out << "CUSTOMER c" << customer << endl;
    out << "NAME " << customerName << endl;

    int subtotal = 0;
    for (int i = 0; i < lines; i++)
    {
        int index = order[i][0] - 1;
        int qty = order[i][1];
        int amount = menu[index][0] * qty;
        subtotal = subtotal + amount;
        out << "ITEM " << names[index] << " " << qty << " " << amount << endl;
    }

    int discount = 0;
    if (subtotal >= DISCOUNT_LIMIT)
        discount = subtotal * DISCOUNT_PERCENT / 100;

    int tax = (subtotal - discount) * TAX_PERCENT / 100;
    int total = subtotal - discount + tax;

    out << "SUBTOTAL " << subtotal << endl;
    out << "DISCOUNT " << discount << endl;
    out << "TAX " << tax << endl;
    out << "TOTAL " << total << endl;
    out << "COOK " << cookTime << endl;
    out << "WAIT " << waitTime << endl;
    out.close();
}

// used whenever something goes wrong
void writeError(string message)
{
    ofstream out("output.txt");
    out << "STATUS ERROR" << endl;
    out << "MESSAGE " << message << endl;
    out.close();
}

// ---------------- MAIN: connects all the parts ----------------
int main()
{
    string names[MAX_MENU];
    int menu[MAX_MENU][2];
    int order[MAX_ORDER][2];
    int waitTime = 0;

    ifstream input("input.txt");
    string command;
    input >> command;

    if (command == "SERVE")
    {
        serveNextOrder();
    }
    else if (command == "ORDER")
    {
        string customerName;
        input >> customerName;

        int menuCount = loadMenu(names, menu);
        int lines = takeOrder(input, order, menuCount);

        if (lines == 0)
        {
            writeError("Invalid_order");
        }
        else
        {
            int cookTime = cookingTime(order, lines, menu);
            int customer = addToQueue(cookTime, &waitTime);

            if (customer == 0)
                writeError("Kitchen_is_full");
            else
                generateBill(customer, customerName, order, lines,
                             names, menu, cookTime, waitTime);
        }
    }
    else
    {
        writeError("Unknown_command");
    }

    input.close();
    return 0;
}
