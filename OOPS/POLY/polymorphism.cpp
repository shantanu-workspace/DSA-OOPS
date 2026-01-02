#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ==========================================
// PART 1: STATIC POLYMORPHISM (Compile-Time)
// Concept: Function Overloading
// ==========================================

class ReceiptPrinter {
public:
    // Form 1: Printing a standard message (String)
    void print(string message) {
        cout << "[LOG]: " << message << endl;
    }

    // Form 2: Printing a price (Double) - Same name, different behavior!
    void print(double price) {
        cout << "[RECEIPT]: Price is $" << price << endl;
    }

    // Form 3: Printing an Order ID (Integer)
    void print(int orderID) {
        cout << "[ORDER]: Processing ID #" << orderID << endl;
    }
};

// ==========================================
// PART 2: DYNAMIC POLYMORPHISM (Run-Time)
// Concept: Virtual Functions & Overriding
// ==========================================

// Abstract Base Class (The Contract)
class PaymentMethod {
protected:
    string ownerName;

public:
    PaymentMethod(string name) : ownerName(name) {}

    // Pure Virtual Function: Forces children to implement their own logic.
    virtual void processPayment(double amount) = 0;

    // Virtual Destructor: CRITICAL for preventing memory leaks!
    virtual ~PaymentMethod() {
        cout << "  -> Cleaning up generic payment resources..." << endl;
    }
};

// Derived Class 1: Credit Card
class CreditCard : public PaymentMethod {
public:
    CreditCard(string name) : PaymentMethod(name) {}

    void processPayment(double amount) override {
        // Unique logic for Credit Cards
        cout << "Processing Credit Card for " << ownerName << "..." << endl;
        cout << "  -> Contacting Visa Network..." << endl;
        cout << "  -> Charged $" << amount << " successfully." << endl;
    }

    ~CreditCard() {
        cout << "  -> Ejecting Card..." << endl;
    }
};

// Derived Class 2: Bitcoin
class Bitcoin : public PaymentMethod {
public:
    Bitcoin(string name) : PaymentMethod(name) {}

    void processPayment(double amount) override {
        // Unique logic for Crypto
        cout << "Processing Bitcoin Transaction for " << ownerName << "..." << endl;
        cout << "  -> Verifying Blockchain Hash..." << endl;
        cout << "  -> Transferred " << amount * 0.00002 << " BTC." << endl;
    }

    ~Bitcoin() {
        cout << "  -> Closing Crypto Wallet..." << endl;
    }
};

// ==========================================
// PART 3: THE EXECUTION
// ==========================================

int main() {
    // --- DEMO 1: STATIC POLYMORPHISM ---
    cout << "=== 1. STATIC POLYMORPHISM (Overloading) ===" << endl;
    ReceiptPrinter printer;
    
    // The Compiler decides WHICH 'print' to call right here, right now.
    // It sees an integer, it links to 'print(int)'.
    printer.print(101);         
    // It sees a double, it links to 'print(double)'.
    printer.print(499.99);      
    // It sees a string, it links to 'print(string)'.
    printer.print("Transaction Pending..."); 

    cout << "\n--------------------------------------------\n" << endl;


    // --- DEMO 2: DYNAMIC POLYMORPHISM (Overriding) ---
    cout << "=== 2. DYNAMIC POLYMORPHISM (Virtual Functions) ===" << endl;
    
    // We create a generic list of payments.
    // Notice the type is 'PaymentMethod*', but we store children inside.
    vector<PaymentMethod*> wallet;

    // We add different "forms" (Poly-Morph) to the same list.
    wallet.push_back(new CreditCard("Alice"));
    wallet.push_back(new Bitcoin("Bob"));

    // The Magic Loop
    // We treat every item as a generic "PaymentMethod".
    // The DECISION of which function to call happens LIVE as the loop runs.
    for (PaymentMethod* method : wallet) {
        cout << "\n[Attempting Payment...]" << endl;
        method->processPayment(150.00); 
    }

    cout << "\n=== CLEANUP (Virtual Destructor Check) ===" << endl;
    // Cleaning up memory
    for (PaymentMethod* method : wallet) {
        delete method; // This triggers the specific child destructor first!
        cout << "---" << endl;
    }
    wallet.clear();

    return 0;
}