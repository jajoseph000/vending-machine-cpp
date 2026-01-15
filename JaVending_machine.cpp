#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <algorithm>

using namespace std;

/*
  Vending Machine Program (Console, C++)
  - Items have codes (D1..S4), prices in pence, and limited stock
  - User can add multiple items to cart
  - Payment is "insert money" using allowed GBP denominations
  - Program returns correct change in coins/notes
*/

struct Item {
    string code;
    string name;
    int pricePence;   // store money as integer pence to avoid float rounding issues
    int stock;
    string category;  // "Drinks" or "Snacks"
};

struct CartLine {
    int itemIndex; // index into items vector
    int qty;
};

static const vector<int> ACCEPTED_DENOMS = {10, 20, 50, 100, 200, 500}; // pence: 10p,20p,50p,£1,£2,£5

// ---- Utility Functions ----
string toUpperStr(string s) {
    for (char &c : s) c = (char)toupper((unsigned char)c);
    return s;
}

string formatGBP(int pence) {
    int pounds = pence / 100;
    int rem = abs(pence % 100);
    ostringstream out;
    out << "£" << pounds << "." << setw(2) << setfill('0') << rem;
    return out.str();
}

int findItemIndexByCode(const vector<Item> &items, const string &codeUpper) {
    for (int i = 0; i < (int)items.size(); i++) {
        if (toUpperStr(items[i].code) == codeUpper) return i;
    }
    return -1;
}

int cartTotalPence(const vector<CartLine> &cart, const vector<Item> &items) {
    int total = 0;
    for (const auto &line : cart) {
        total += items[line.itemIndex].pricePence * line.qty;
    }
    return total;
}

void printMenu(const vector<Item> &items) {
    cout << "\n========== VENDING MACHINE MENU ==========\n";
    cout << "\n--- Drinks ---\n";
    cout << left << setw(6) << "Code" << setw(18) << "Item"
         << setw(10) << "Price" << "Stock\n";
    cout << "------------------------------------------\n";
    for (const auto &it : items) {
        if (it.category == "Drinks") {
            cout << left << setw(6) << it.code
                 << setw(18) << it.name
                 << setw(10) << formatGBP(it.pricePence)
                 << it.stock << "\n";
        }
    }

    cout << "\n--- Snacks ---\n";
    cout << left << setw(6) << "Code" << setw(18) << "Item"
         << setw(10) << "Price" << "Stock\n";
    cout << "------------------------------------------\n";
    for (const auto &it : items) {
        if (it.category == "Snacks") {
            cout << left << setw(6) << it.code
                 << setw(18) << it.name
                 << setw(10) << formatGBP(it.pricePence)
                 << it.stock << "\n";
        }
    }
    cout << "==========================================\n";
}

void printCart(const vector<CartLine> &cart, const vector<Item> &items) {
    cout << "\n========== YOUR CART ==========\n";
    if (cart.empty()) {
        cout << "Cart is empty.\n";
        return;
    }
    cout << left << setw(6) << "Code" << setw(18) << "Item"
         << setw(6) << "Qty" << setw(10) << "Unit" << "Line Total\n";
    cout << "------------------------------------------------------\n";

    for (const auto &line : cart) {
        const Item &it = items[line.itemIndex];
        int lineTotal = it.pricePence * line.qty;
        cout << left << setw(6) << it.code
             << setw(18) << it.name
             << setw(6) << line.qty
             << setw(10) << formatGBP(it.pricePence)
             << formatGBP(lineTotal) << "\n";
    }

    cout << "------------------------------------------------------\n";
    cout << "TOTAL: " << formatGBP(cartTotalPence(cart, items)) << "\n";
}

bool isAcceptedDenom(int pence) {
    return find(ACCEPTED_DENOMS.begin(), ACCEPTED_DENOMS.end(), pence) != ACCEPTED_DENOMS.end();
}

void printAcceptedDenoms() {
    cout << "Accepted denominations: ";
    for (size_t i = 0; i < ACCEPTED_DENOMS.size(); i++) {
        int d = ACCEPTED_DENOMS[i];
        if (d < 100) cout << d << "p";
        else cout << "£" << (d / 100);
        if (i + 1 < ACCEPTED_DENOMS.size()) cout << ", ";
    }
    cout << "\n";
}

vector<pair<string,int>> makeChangeBreakdown(int changePence) {
    // Greedy works for UK coin/note denominations used here.
    vector<int> denomsDesc = {500, 200, 100, 50, 20, 10};
    vector<pair<string,int>> breakdown;
    for (int d : denomsDesc) {
        if (changePence >= d) {
            int cnt = changePence / d;
            changePence %= d;
            string label = (d < 100) ? (to_string(d) + "p") : ("£" + to_string(d/100));
            breakdown.push_back({label, cnt});
        }
    }
    return breakdown;
}

void checkoutAndPay(vector<CartLine> &cart, vector<Item> &items) {
    if (cart.empty()) {
        cout << "\nNothing to checkout. Your cart is empty.\n";
        return;
    }

    int total = cartTotalPence(cart, items);
    cout << "\n========== CHECKOUT ==========\n";
    printCart(cart, items);
    cout << "\nAmount due: " << formatGBP(total) << "\n";
    printAcceptedDenoms();

    int inserted = 0;

    // Loop until inserted money is enough
    while (inserted < total) {
        cout << "\nInsert money (enter value in pence, e.g., 50 for 50p, 200 for £2): ";
        int p;
        if (!(cin >> p)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (!isAcceptedDenom(p)) {
            cout << "Not accepted. ";
            printAcceptedDenoms();
            continue;
        }

        inserted += p;
        cout << "Inserted so far: " << formatGBP(inserted) << "\n";

        int remaining = total - inserted;
        if (remaining > 0) {
            cout << "Remaining: " << formatGBP(remaining) << "\n";
        }
    }

    int change = inserted - total;

    // Successful payment: now permanently reduce stock (we kept stock unchanged while adding to cart)
    for (const auto &line : cart) {
        items[line.itemIndex].stock -= line.qty;
    }

    cout << "\nPayment successful ✅\n";
    cout << "Dispensing items...\n";

    // Dispense message per item line
    for (const auto &line : cart) {
        const Item &it = items[line.itemIndex];
        cout << "- " << it.name << " x" << line.qty << "\n";
    }

    // Change return message
    cout << "\nChange returned: " << formatGBP(change) << "\n";
    if (change > 0) {
        auto breakdown = makeChangeBreakdown(change);
        cout << "Change breakdown:\n";
        for (auto &b : breakdown) {
            cout << "  " << b.first << " x" << b.second << "\n";
        }
    }

    cout << "\nThank you for using the vending machine!\n";

    // Clear cart for next transaction
    cart.clear();
}

bool addToCart(vector<CartLine> &cart, const vector<Item> &items, int itemIndex, int qty) {
    // We check stock against what is already in the cart (stock will be reduced only after payment)
    int alreadyInCart = 0;
    for (auto &line : cart) {
        if (line.itemIndex == itemIndex) alreadyInCart += line.qty;
    }
    if (alreadyInCart + qty > items[itemIndex].stock) return false;

    // Add / merge
    for (auto &line : cart) {
        if (line.itemIndex == itemIndex) {
            line.qty += qty;
            return true;
        }
    }
    cart.push_back({itemIndex, qty});
    return true;
}

int main() {
    vector<Item> items = {
        // Drinks
        {"D1", "Cola",        150, 10, "Drinks"},
        {"D2", "Water",       100, 12, "Drinks"},
        {"D3", "Orange Juice",180,  8, "Drinks"},
        {"D4", "Energy Drink",220,  6, "Drinks"},
        // Snacks
        {"S1", "Crisps",      120, 10, "Snacks"},
        {"S2", "Chocolate",   110, 10, "Snacks"},
        {"S3", "Cookies",     140,  8, "Snacks"},
        {"S4", "Nuts",        170,  7, "Snacks"}
    };

    vector<CartLine> cart;

    cout << "=====================================\n";
    cout << "        WELCOME TO VENDING MACHINE   \n";
    cout << "              Currency: GBP (£)      \n";
    cout << "=====================================\n";

    while (true) {
        cout << "\nMain Menu:\n";
        cout << "1) Show Menu\n";
        cout << "2) Add Item to Cart\n";
        cout << "3) View Cart\n";
        cout << "4) Checkout & Pay\n";
        cout << "5) Exit\n";
        cout << "Choose an option: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number 1-5.\n";
            continue;
        }

        if (choice == 1) {
            printMenu(items);
        } else if (choice == 2) {
            printMenu(items);
            cout << "\nEnter item code (e.g., D2): ";
            string code;
            cin >> code;
            code = toUpperStr(code);

            int idx = findItemIndexByCode(items, code);
            if (idx == -1) {
                cout << "Invalid code. Please try again.\n";
                continue;
            }

            cout << "Enter quantity: ";
            int qty;
            if (!(cin >> qty) || qty <= 0) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid quantity.\n";
                continue;
            }

            // Check stock considering what’s already in cart
            bool ok = addToCart(cart, items, idx, qty);
            if (!ok) {
                cout << "Not enough stock available for that quantity.\n";
            } else {
                cout << "Added to cart: " << items[idx].name << " x" << qty << "\n";
            }

        } else if (choice == 3) {
            printCart(cart, items);
        } else if (choice == 4) {
            checkoutAndPay(cart, items);
        } else if (choice == 5) {
            cout << "\nGoodbye!\n";
            break;
        } else {
            cout << "Please choose a valid option (1-5).\n";
        }
    }

    return 0;
}
