#include <iostream>
#include <vector>

using LevelInfos = std::vector<int>;

// BAD: Returns reference to local variable - DANGEROUS!
int& BadLocalReference() {
    int x = 42; // x only lives inside this function
    return x;   // Don't ever do this! x will die after function ends!
}

// SAFER: Return value - makes a copy
int GoodReturnValue() {
    int x = 42;
    return x; // OK, returns a copy of x
}

// EVEN SAFER: Return by reference to static/global (long-lived)
int& SafeStaticReference() {
    static int y = 100; // Lives for entire program
    return y;           // OK
}

// A Class to show good usage of references in getters
class OrderbookLevelInfos {
public:
    // Constructor: takes two LevelInfos (vectors of int)
    OrderbookLevelInfos(const LevelInfos& bids, const LevelInfos& asks)
        : bids_{bids}, asks_{asks} {}

    // GOOD: Getter returns a const reference to member (safe!)
    const LevelInfos& GetBids() const { return bids_; }
    // BAD: Getter returns non-const reference, allows external modification!
    LevelInfos& UnsafeGetAsks() { return asks_; }

private:
    LevelInfos bids_;
    LevelInfos asks_;
};

int main() {
    // Illustrate plain function return types
    std::cout << "GoodReturnValue: " << GoodReturnValue() << std::endl;

    // DANGEROUS USAGE (Uncomment to see warning)
    // int& badRef = BadLocalReference();    // Compiler will often warn about this!
    // std::cout << "BadLocalReference: " << badRef << std::endl; // UNDEFINED BEHAVIOR

    // SAFE: Reference to static
    int& sref = SafeStaticReference();
    std::cout << "SafeStaticReference (before): " << sref << std::endl;
    sref = 200;
    std::cout << "SafeStaticReference (after): " << SafeStaticReference() << std::endl;

    // Demonstrating references in a class
    LevelInfos bids = {1, 2, 3};
    LevelInfos asks = {10, 20};
    OrderbookLevelInfos book(bids, asks);

    // SAFE: Get reference to bids, cannot modify
    const LevelInfos& bidsRef = book.GetBids();
    std::cout << "OrderbookLevelInfos: bids are: ";
    for (int price : bidsRef) std::cout << price << " ";
    std::cout << std::endl;

    // UNSAFE: Get modifiable reference to asks, can change class data from outside!
    LevelInfos& asksRef = book.UnsafeGetAsks();
    asksRef[0] = 999;
    std::cout << "OrderbookLevelInfos: asks after unsafe change: ";
    for (int price : book.UnsafeGetAsks()) std::cout << price << " ";
    std::cout << std::endl;

    // CONST OBJECT: can only call const methods!
    const OrderbookLevelInfos constBook(bids, asks);
    const LevelInfos& cbidsRef = constBook.GetBids(); // Okay
    // constBook.UnsafeGetAsks(); // ERROR: can't call non-const method on const object

    return 0;
}

/*
    SUMMARY/COMMENTS:
    -----------------
    - Return by value: always safe (makes a copy) but less efficient for big things.
    - Return by reference to local variable: DANGEROUS, never do this.
    - Return by reference to static/global/member: safe, as long as object lives.
    - Use const reference in your class getters for efficiency and safety.
    - const at end of method: method does not/cannot modify object, safe for const objs.
    - Non-const reference as getter: allows user to modify class internals, usually bad.

    Remember: references must ALWAYS refer to a variable that's still alive!
*/
