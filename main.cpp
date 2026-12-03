// Pizza Party Planner
// Adrian Marinas
// 11/26/2026
// Create a program to plan for a pizza party
// I wrote this code myself

#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

const double NUM_SLICES = 8.0;
const double GST_TAX = 0.05;
const int SHOPS = 3;

// ---------------------- prototypes ------------------
int findCheapest(double quotes[]);

double calcAverageQuote(double quotes[]);

void printBanner();

int calcSliceNeed(int numGuest, int sliceGuest);

int calcOrderPizza(int sliceNeed);

double calcsubTotal(int orderPizza, double pricePizza);

double calcGstTax(double subTotal);

double calcPerGuest(double finalTotal, int numGuest);

void applyCoupon(double &subTotal, double coupon);

bool isWithinBudget(double total, double budget);


// ---------------------- main function ----------------
int main() {
    string shopNames[] = {"Slice Haven", "Oven Fresh", "Crust Corner"};
    double quotes[3];
    string partyName;
    int numGuest = 0; // number of guests
    int sliceGuest = 0; // slices per guest
    double pricePizza = 0; // price per pizza
    int sliceNeed = 0; // slices needed
    int orderPizza = 0; // amount of pizzas to order
    double subTotal = 0; // total before tax
    double finalTotal = 0; // total after tax
    double gstTax = 0; // the tax
    double perGuest = 0; // total per guest
    double avgQuote = 0; // the average of the three quotes
    int cheapest = 0;
    int coupon = 0;
    double discount = 0;
    double budget = 0;
    // INPUT

    cout << "Please enter your party name: " << endl;
    getline(cin, partyName);


    cout << "Enter the quote for " << shopNames[0] << " $";
    cin >> quotes[0];
    cout << "Enter the quote for " << shopNames[1] << " $";
    cin >> quotes[1];
    cout << "Enter the quote for " << shopNames[2] << " $";
    cin >> quotes[2];


    cout << "Please enter the amount of guests" << endl;
    cin >> numGuest;
    cout << "How many slice for each guest?" << endl;
    cin >> sliceGuest;
    cout << "What's your coupon value? (% off, 0 if none) " << endl;
    cin >> coupon;
    cout << "What is the party budget? " << "(amount in $)" << endl;
    cin >> budget;

    // PROCESSING
    cheapest = findCheapest(quotes);
    pricePizza = quotes[cheapest];
    avgQuote = calcAverageQuote(quotes);
    sliceNeed = calcSliceNeed(numGuest, sliceGuest);
    orderPizza = calcOrderPizza(sliceNeed);
    subTotal = calcsubTotal(orderPizza, pricePizza);



    cout << fixed << setprecision(2); // two decimal places from here on
    // OUTPUT
    cout << "Party Name: " << partyName << endl;
    cout << "Number of guests: " << numGuest << endl;
    cout << "Slices per guest: " << sliceGuest << endl;
    cout << "Quote from " << shopNames[0] << ": $" << quotes[0] << endl;
    cout << "Quote from " << shopNames[1] << ": $" << quotes[1] << endl;
    cout << "Quote from " << shopNames[2] << ": $" << quotes[2] << endl;
    cout << "Coupon (% off, 0 if none): " << coupon << endl;
    cout << "Party budget: $" << budget << endl << endl;


    printBanner();
    cout << "Party:                 " << partyName << endl;
    cout << "Guests:                " << numGuest << endl;
    cout << "Slices needed:         " << sliceNeed << endl;
    cout << "Pizzas to order:       " << orderPizza << endl;
    cout << "-----------------------------------------" << endl;
    cout << shopNames[0] << ":   $" << quotes[0] << endl;
    cout << shopNames[1] << ":    $" << quotes[1] << endl;
    cout << shopNames[2] << ":  $" << quotes[2] << endl;
    cout << "Average Quote: $" << avgQuote << endl;
    cout << "Cheapest Shop: " << shopNames[cheapest] << endl;
    cout << "-----------------------------------------" << endl;
    cout << "Subtotal:              $" << subTotal << endl;

    applyCoupon(subTotal, coupon);
    gstTax = calcGstTax(subTotal);
    finalTotal = subTotal + gstTax;
    perGuest = calcPerGuest(finalTotal, numGuest);

    cout << "After coupon:          $" << subTotal << endl;
    cout << "GST (5%):              $" << gstTax << endl;
    cout << "Total:                 $" << finalTotal << endl;
    cout << "Per guest:             $" << perGuest << endl;
    cout << "-----------------------------------------" << endl;
    cout << "Budget:                $" << budget << endl;
    cout << "Within budget?         ";
    if (isWithinBudget(finalTotal, budget)) {
        cout << "YES" << endl;
    }
    else {
        cout << "NO" << endl;
    }
    cout << "=========================================" << endl;
    return 0;
}


// --------------------- function definitions -----------------

// PURPOSE: to determine the cheapest quote
// INPUT: quotes[] - the list of the quotes from the different stores
// OUTPUT: the index of the cheapest store
int findCheapest(double quotes[3]) {
    int cheapest = 0; // assuming the first quote is the cheapest
    if (quotes[1] < quotes[cheapest]) {
        cheapest = 1; // since the quotes[1]} is less
    }

    if (quotes[2] < quotes[cheapest]) {
        // cheapest is either 0 or 1 depending on the lines above
        cheapest = 2;
    }

    return cheapest;
}

// PURPOSE: finds the average of the three quotes
// INPUT: quote[3] - the quote of each store
// OUTPUT: the average of the three stores' quotes
double calcAverageQuote(double quotes[3]) {
    return (quotes[0] + quotes[1] + quotes[2]) / 3;
}

// PURPOSE: Prints the three-line banner at the top of the receipt
// INPUT: none
// OUTPUT: none
void printBanner() {
    cout << "=========================================" << endl;
    cout << "           PIZZA PARTY PLANNER           " << endl;
    cout << "-----------------------------------------" << endl;
}

// PURPOSE: calculates the slices of pizza needed
// INPUT: guests - the number of guests
//        slicesPerGuest - the number of slices each guest is going to eat
// OUTPUT: returns the total number of slices needed for the party.
int calcSliceNeed(int numGuest, int sliceGuest) {
    return numGuest * sliceGuest;
}

// PURPOSE: calculates how many whole pizzas to order, rounded up
// INPUT: sliceNeed - the amount of slices needed
// OUTPUT: returns the total amount of pizzas to order
int calcOrderPizza(int sliceNeed) {
    return ceil(sliceNeed / NUM_SLICES);
}


// PURPOSE: calculates the gst of the order
// INPUT: subTotal - the cost of the order before tax
// OUTPUT: returns the GST on the order
double calcGstTax(double subTotal) {
    return subTotal * GST_TAX;
}

// PURPOSE: calculates the subtotal of the order
// INPUT: orderPizza - the amount of pizzas to order
//        pricePizza - the price of each pizza
// OUTPUT: returns the cost before tax
double calcsubTotal(int orderPizza, double pricePizza) {
    return orderPizza * pricePizza;
}

// PURPOSE: calculate how much each guest has to pay
// INPUT: finalTotal - the total cost of the order including GST
//        numGuest - the amount of guests attending the party
// OUTPUT: returns each guest's share of the total
double calcPerGuest(double finalTotal, int numGuest) {
    return finalTotal / numGuest;
}

// PURPOSE: calculates the coupon percentage off of the subtotal and replaces the value
// INPUT: %subTotal - the subTotal that eventually gets updated with the new value after discounts
//        coupon - the coupon with a value that gets subtracted off of the subtotal
// OUTPUT: the new value of subTotal after discounts
void applyCoupon(double &subTotal, double coupon) {
    double discount = subTotal * (coupon / 100);
    subTotal = subTotal - discount;
}

// PURPOSE: calculate whether the total is within the budget or not
// INPUT: total - the final total of the pizza party after discounts and tax
//        budget - the budget of the party
// OUTPUT: returns true or false depending if the total of the party is within the budget or not.
bool isWithinBudget(double total, double budget) {
 return total < budget;
}