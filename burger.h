/* Program name: burger.h
 * Author: Sahar Musleh
 * Date last updated: 10/31/2025
 * Purpose: Declares the burger class and details required to create a customisable burger.
 */


#ifndef BURGER_H
#define BURGER_H

#include <string>

enum proteinType { BEEF, TURKEY, CHICKEN, MUSH, VEGGIE };
enum condimentType { KETCHUP, MUSTARD, MAYO, SPECIAL, BBQ, STEAK, PEPPERCORN, NOCOND };
enum toppingType { GRILLONION, RAWONION, TOMATO, LETTUCE, BACON, MUSHROOM, PICKLE, NOTOP };
enum bunType { BRIOCHE, WHEAT, SESAME, ONION, RYE, NOBUN, GLUTENFREE };
enum cheeseType { CHEDDAR, AMERICAN, PEPPERJACK, SWISS, COLBYJACK, NOCHEESE };

class burger {
private:
    proteinType protein;
    condimentType condiments[7];
    toppingType toppings[7];
    bunType bun;
    cheeseType cheese;
    int numPatties;
    bool vegetarian;
    int numCondiments;
    int numToppings;

public:
    // Constructor
    burger(proteinType protein, condimentType condiments[], int numCondiments,
           toppingType toppings[], int numToppings, bunType bun,
           cheeseType cheese, int numPatties);

    // Getters
    proteinType getProtein() const;
    std::string getCondiments() const;
    std::string getToppings() const;
    bunType getBun() const;
    cheeseType getCheese() const;
    bool isVegetarian() const;
    // Returns the number of patties in the burger
    int getNumPatties() const;
    double getPrice() const;

    // Setters
    void setProtein(proteinType);
    void setCondiments(condimentType[], int);
    void setToppings(toppingType[], int);
    void setBun(bunType);
    void setCheese(cheeseType);
    void setNumPatties(int);

    // Other
    std::string tostring();
};

#endif