
/* Program name: burger.cpp
 * Author: Sahar Musleh
 * Date last updated: 10/31/2025
 * Purpose: Implements the burger class functionality such as pricing computation, vegetarian check, and formatting.
 */


#include "burger.h"
#include <iostream>

// Helper arrays to convert enums to strings
const std::string proteinNames[] = { "Beef", "Turkey", "Chicken Breast", "Portabella Mushroom", "Veggie" };
const double proteinPrices[] = { 3.5, 4.0, 4.0, 4.5, 4.5 };

const std::string condimentNames[] = { "Ketchup", "Mustard", "Mayonnaise", "Special Sauce", "BBQ Sauce", "Steak Sauce", "Peppercorn Ranch", "None" };
const std::string toppingNames[] = { "Grilled Onion", "Raw Onion", "Tomato", "Lettuce", "Bacon", "Grilled Mushroom", "Pickle", "None" };
const std::string bunNames[] = { "Brioche", "Wheat", "Sesame", "Onion", "Rye Bread", "None", "Gluten Free" };
const std::string cheeseNames[] = { "Cheddar", "American", "Pepper Jack", "Swiss", "Colby Jack", "None" };

// Constructor
burger::burger(proteinType p, condimentType c[], int cCount, toppingType t[], int tCount, bunType b, cheeseType ch, int patties) {
    protein = p;
    bun = b;
    cheese = ch;

    // Validate patties
    if (patties < 1) {
        std::cout << "Invalid number of patties. Defaulting to 1.\n";
        numPatties = 1;
    } else {
        numPatties = patties;
    }

    // Validate condiments
    if (cCount < 0 || cCount > 7) {
        numCondiments = 0;
    } else {
        numCondiments = cCount;
        for (int i = 0; i < cCount; i++) {
            condiments[i] = c[i];
        }
    }

    // Validate toppings
    if (tCount < 0 || tCount > 7) {
        numToppings = 0;
    } else {
        numToppings = tCount;
        for (int i = 0; i < tCount; i++) {
            toppings[i] = t[i];
        }
    }

    // Check vegetarian status
    vegetarian = (protein == MUSH || protein == VEGGIE);
    for (int i = 0; i < numToppings; i++) {
        if (toppings[i] == BACON) {
            vegetarian = false;
            break;
        }
    }
}

// Getters
proteinType burger::getProtein() const { return protein; }
bunType burger::getBun() const { return bun; }
cheeseType burger::getCheese() const { return cheese; }
int burger::getNumPatties() const { return numPatties; }
bool burger::isVegetarian() const { return vegetarian; }

std::string burger::getCondiments() const {
    std::string result;
    for (int i = 0; i < numCondiments; i++) {
        result += condimentNames[condiments[i]];
        if (i < numCondiments - 1) result += ", ";
    }
    return result.empty() ? "None" : result;
}

std::string burger::getToppings() const {
    std::string result;
    for (int i = 0; i < numToppings; i++) {
        result += toppingNames[toppings[i]];
        if (i < numToppings - 1) result += ", ";
    }
    return result.empty() ? "None" : result;
}

// Setters
void burger::setProtein(proteinType p) {
    if (vegetarian && (p == BEEF || p == TURKEY || p == CHICKEN)) {
        std::cout << "Warning: You are changing the burger from vegetarian to meat based.\n";
    }
    protein = p;
    vegetarian = (protein == MUSH || protein == VEGGIE);
    for (int i = 0; i < numToppings; i++) {
        if (toppings[i] == BACON) {
            vegetarian = false;
            break;
        }
    }
}

void burger::setCondiments(condimentType c[], int count) {
    if (count < 0 || count > 7) {
        numCondiments = 0;
    } else {
        numCondiments = count;
        for (int i = 0; i < count; i++) {
            condiments[i] = c[i];
        }
    }
}

void burger::setToppings(toppingType t[], int count) {
    if (count < 0 || count > 7) {
        numToppings = 0;
    } else {
        numToppings = count;
        for (int i = 0; i < count; i++) {
            toppings[i] = t[i];
        }
    }

    // Update vegetarian status
    vegetarian = (protein == MUSH || protein == VEGGIE);
    for (int i = 0; i < numToppings; i++) {
        if (toppings[i] == BACON) {
            vegetarian = false;
            break;
        }
    }
}

void burger::setBun(bunType b) {
    bun = b;
}

void burger::setCheese(cheeseType ch) {
    cheese = ch;
}
// Ensures at least one patty is present; defaults to 1 if input is invalid
void burger::setNumPatties(int patties) {
    if (patties < 1) {
        std::cout << "Invalid number of patties. Defaulting to 1.\n";
        numPatties = 1;
    } else {
        numPatties = patties;
    }
}

// Price calculation
double burger::getPrice() const {
    double price = proteinPrices[protein] * numPatties;
    price += 0.50 * numToppings;
    price += 0.25 * numCondiments;
    if (cheese != NOCHEESE) price += 0.10;
    return price;
}

// toString
std::string burger::tostring() {
    std::string result;
    result += "Protein: " + proteinNames[protein] + "\n";
    result += "Number of patties: " + std::to_string(numPatties) + "\n";
    result += "Bun Type: " + bunNames[bun] + "\n";
    result += "Cheese: " + cheeseNames[cheese] + "\n";
    result += "Condiments: " + getCondiments() + "\n";
    result += "Toppings: " + getToppings() + "\n";
    if (vegetarian) result += "This is a vegetarian burger.\n";
    return result;
}