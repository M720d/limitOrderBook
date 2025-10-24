#include <iostream>
using namespace std;

/*
===============================================================
 TRADITIONAL ENUM SECTION
===============================================================
*/
// Defines named integer constants with auto-increment
enum Level {
    LOW = 1,    // LOW is explicitly set to 1
    MEDIUM,     // MEDIUM auto-increments to 2
    HIGH        // HIGH auto-increments to 3
};

void testTraditionalEnum() {
    Level myLevel = MEDIUM;         // Valid: myLevel is 2 (MEDIUM)
    cout << "[Traditional Enum] myLevel = MEDIUM (" << myLevel << ")\n";

    // You can also assign ANY integer using a cast.
    myLevel = (Level)100;           // Allowed, but 100 isn't a known Level value!
    cout << "[Traditional Enum] myLevel assigned (Level)100: " << myLevel << "\n";

    // If you switch on myLevel now, none of the cases match!
    switch (myLevel) {
        case LOW:    cout << "It's LOW (1)\n"; break;
        case MEDIUM: cout << "It's MEDIUM (2)\n"; break;
        case HIGH:   cout << "It's HIGH (3)\n"; break;
        default:     cout << "It's an unknown Level value!\n";
    }
    /* WARNING: 
       This works because traditional enums are 'weakly typed' in C++.
       It is NOT safe; your variable can hold any int, even if not defined
       in the enum. Use enum class for safer code!
    */
}

/*
===============================================================
 ENUM CLASS SECTION (SCOPED ENUM)
===============================================================
*/
enum class Side {
    BUY,    // BUY = 0
    SELL,   // SELL = 1
    CANCEL  // CANCEL = 2
};

void testEnumClass() {
    Side orderSide = Side::BUY;  // Only valid defined values allowed

    cout << "[Enum Class] orderSide = Side::BUY (int value: "
         << static_cast<int>(orderSide) << ")\n";

    // Uncommenting below is discouraged; enum class is stricter
    // orderSide = (Side)100; // Not recommended; may work via cast, but unsafe!
}

/*
===============================================================
 REGULAR CLASS OBJECT SECTION (FOR COMPARISON)
===============================================================
*/
class Status {
public:
    int value;
    Status(int val) : value(val) {}
};

void testRegularClass() {
    Status obj(5);      // Can hold any value you provide, no restriction!
    obj.value = -99;    // Still allowed!
    obj.value = 42;     // Still allowed!
    cout << "[Regular Class] Status.value: " << obj.value << endl;
}

/*
===============================================================
 ENUM CLASS OBJECT SECTION
===============================================================
*/
void testEnumClassObject() {
    Side orderSide = Side::SELL; // Object variable can ONLY be valid enum values
    cout << "[Enum Class Object] orderSide = Side::SELL (int value: "
         << static_cast<int>(orderSide) << ")\n";
}

/*
===============================================================
 MAIN FUNCTION: RUN ALL DEMONSTRATIONS
===============================================================
*/
int main() {
    cout << "== Traditional Enum Demonstration ==" << endl;
    testTraditionalEnum();

    cout << "\n== Enum Class (Scoped) Demonstration ==" << endl;
    testEnumClass();

    cout << "\n== Regular Class Object Demonstration ==" << endl;
    testRegularClass();

    cout << "\n== Enum Class Object Demonstration ==" << endl;
    testEnumClassObject();

    return 0;
}

/*
===============================================================
  EXPLANATION SUMMARY

- Traditional enum: Named integer constants, auto-incrementing, weakly typed.
  WARNING: You can cast any integer to enum type like (Level)100!
           This can lead to unknown/invalid values in your variable.

- Enum class (scoped): Defines a new type, only allows valid constants,
  cannot assign or compare with ints directly (unless you cast).

- Regular class object: Class member can hold any value, no restriction unless
  you write code to check/enforce.

- Enum class object: Variable can only hold allowed enum values, type safety is
  enforced by the compiler.

Play with the code, especially the cast examples, to see the difference
between type safety in traditional enum vs enum class!
===============================================================
*/
