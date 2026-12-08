/*
Smart Travel Planner - Component 2
Authors: Nameera Awais & Roshan-e-Fatima
Roll No: F26BSCS054 & F26BSCS042*/


#include <iostream>
#include <string>
using namespace std;

const int MIN_TRAVELLERS = 1;
const int MAX_TRAVELLERS = 10;
const int MIN_DAYS = 1;
const int MAX_DAYS = 30;

// Function Prototypes
int mainMenu();
void viewDestinations();
int destinationChoice();
int travelers();
int duration();
int activities(string& selectedActs);
int budget();

int calculateAccommodation(int, int, int);
int calculateTransport(int, int);
int calculateFood(int, int, int);
int calculateTotalCost(int, int, int, int);

void compareBudget(int, int);

void displaySummary(int, int, int, string, int, int);

// Main Function
int main()
{
    int choice = 0;

    while (choice != 3)
    {
        choice = mainMenu();

        if (choice == 1)
        {
            viewDestinations();

            int destChoice = destinationChoice();
            int numTravelers = travelers();
            int numDays = duration();

            string selectedActs;
            int actCost = activities(numTravelers, selectedActs);

            int userBudget = budget();

            displaySummary(destChoice, numTravelers, numDays,
                selectedActs, actCost, userBudget);
        }

        else if (choice == 2)
        {
            viewDestinations();
        }

        else if (choice == 3)
        {
            cout << "Thank you for using the Travel Planner!" << endl;
        }
    }

    return 0;
}


// Displays menu and validates the choice
int mainMenu()
{
    int menuChoice;

    while (true)
    {
        cout << "\n1. Plan a trip" << endl;
        cout << "2. View available destinations" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";

        cin >> menuChoice;

        if (menuChoice >= 1 && menuChoice <= 3)
        {
            return menuChoice;
        }

        cout << "Invalid choice! Please enter 1, 2 or 3." << endl;
    }
}


// Displays available destinations and their rates
void viewDestinations()
{
    cout << "\nAvailable Destinations (PKR)" << endl;

    cout << "1. Murree - Accommodation: 9000, Transport: 4000, Food: 3000" << endl;
    cout << "2. Hunza - Accommodation: 12000, Transport: 15000, Food: 3000" << endl;
    cout << "3. Swat - Accommodation: 8000, Transport: 6000, Food: 2000" << endl;
    cout << "4. Naran - Accommodation: 10000, Transport: 8000, Food: 2500" << endl;
}


// Gets and validates destination choice
int destinationChoice()
{
    int destChoice;

    cout << "Enter destination choice (1 to 4): ";
    cin >> destChoice;

    while (destChoice < 1 || destChoice > 4)
    {
        cout << "Invalid destination! Enter again (1 to 4): ";
        cin >> destChoice;
    }

    return destChoice;
}


// Gets and validates number of travellers
int travelers()
{
    int count;

    cout << "Enter number of travellers (1 to 10): ";
    cin >> count;

    while (count < MIN_TRAVELLERS || count > MAX_TRAVELLERS)
    {
        cout << "Invalid number! Enter between 1 and 10: ";
        cin >> count;
    }

    return count;
}


// Gets and validates trip duration
int duration()
{
    int days;

    cout << "Enter trip duration in days (1 to 30): ";
    cin >> days;

    while (days < MIN_DAYS || days > MAX_DAYS)
    {
        cout << "Invalid duration! Enter between 1 and 30 days: ";
        cin >> days;
    }

    return days;
}


// Displays activities, prevents duplicates and calculates their cost
int activities(int numTravelers, string& selectedActs)
{
    int actChoice = -1;
    int totalPerPerson = 0;

    bool added1 = false, added2 = false, added3 = false;
    bool added4 = false, added5 = false;

    selectedActs = "";
    bool first = true;

    while (actChoice != 0)
    {
        cout << "\nAvailable Activities" << endl;
        cout << "1. Sightseeing (Rs. 600)" << endl;
        cout << "2. Hiking (Rs. 1200)" << endl;
        cout << "3. Boating (Rs. 1100)" << endl;
        cout << "4. Museum (Rs. 350)" << endl;
        cout << "5. Adventure (Rs. 1800)" << endl;

        cout << "Enter activity choice (0 to finish): ";
        cin >> actChoice;

        switch (actChoice)
        {
        case 0:
            break;

        case 1:
            if (added1)
                cout << "Already added!" << endl;
            else
            {
                added1 = true;
                totalPerPerson += 600;

                if (!first) selectedActs += ", ";
                selectedActs += "Sightseeing";
                first = false;
            }
            break;

        case 2:
            if (added2)
                cout << "Already added!" << endl;
            else
            {
                added2 = true;
                totalPerPerson += 1200;

                if (!first) selectedActs += ", ";
                selectedActs += "Hiking";
                first = false;
            }
            break;

        case 3:
            if (added3)
                cout << "Already added!" << endl;
            else
            {
                added3 = true;
                totalPerPerson += 1100;

                if (!first) selectedActs += ", ";
                selectedActs += "Boating";
                first = false;
            }
            break;

        case 4:
            if (added4)
                cout << "Already added!" << endl;
            else
            {
                added4 = true;
                totalPerPerson += 350;

                if (!first) selectedActs += ", ";
                selectedActs += "Museum";
                first = false;
            }
            break;

        case 5:
            if (added5)
                cout << "Already added!" << endl;
            else
            {
                added5 = true;
                totalPerPerson += 1800;

                if (!first) selectedActs += ", ";
                selectedActs += "Adventure";
                first = false;
            }
            break;

        default:
            cout << "Invalid activity choice! Enter 1 to 5 or 0 to finish." << endl;
        }
    }

    if (first)
        selectedActs = "None";

    return numTravelers * totalPerPerson;
}


// Gets and validates user budget
int budget()
{
    int userBudget;

    cout << "Enter your budget in PKR: ";
    cin >> userBudget;

    while (userBudget <= 0)
    {
        cout << "Invalid budget! Enter an amount greater than 0: ";
        cin >> userBudget;
    }

    return userBudget;
}


// Calculates accommodation cost
int calculateAccommodation(int destChoice, int numTravelers, int numDays)
{
    int rate = 0;

    if (destChoice == 1)
        rate = 9000;
    else if (destChoice == 2)
        rate = 12000;
    else if (destChoice == 3)
        rate = 8000;
    else if (destChoice == 4)
        rate = 10000;

    int rooms = (numTravelers + 1) / 2;
    int nights = numDays - 1;

    return rooms * nights * rate;
}


// Calculates transport cost
int calculateTransport(int destChoice, int numTravelers)
{
    int rate = 0;

    if (destChoice == 1)
        rate = 4000;
    else if (destChoice == 2)
        rate = 15000;
    else if (destChoice == 3)
        rate = 6000;
    else if (destChoice == 4)
        rate = 8000;

    return numTravelers * rate;
}


// Calculates food cost
int calculateFood(int destChoice, int numTravelers, int numDays)
{
    int rate = 0;

    if (destChoice == 1)
        rate = 3000;
    else if (destChoice == 2)
        rate = 3000;
    else if (destChoice == 3)
        rate = 2000;
    else if (destChoice == 4)
        rate = 2500;

    return numTravelers * numDays * rate;
}


// Calculates total trip cost
int calculateTotalCost(int accomCost, int transCost, int foodCost, int actCost)
{
    return accomCost + transCost + foodCost + actCost;
}


// Compares total cost with user budget
void compareBudget(int totalCost, int userBudget)
{
    if (totalCost <= userBudget)
    {
        int remaining = userBudget - totalCost;
        cout << "WITHIN BUDGET - remaining PKR " << remaining << endl;
    }
    else
    {
        int exceeded = totalCost - userBudget;
        cout << "OVER BUDGET - exceeded by PKR " << exceeded << endl;
    }
}


// Displays final trip summary
void displaySummary(int destChoice, int numTravelers, int numDays,
    string selectedActs, int actCost, int userBudget)
{
    string destName;

    if (destChoice == 1)
        destName = "Murree";
    else if (destChoice == 2)
        destName = "Hunza";
    else if (destChoice == 3)
        destName = "Swat";
    else
        destName = "Naran";

    int accomCost = calculateAccommodation(destChoice, numTravelers, numDays);
    int transCost = calculateTransport(destChoice, numTravelers);
    int foodCost = calculateFood(destChoice, numTravelers, numDays);

    int totalCost = calculateTotalCost(accomCost, transCost, foodCost, actCost);

    cout << "\nTrip Summary" << endl;
    cout << "Destination: " << destName << endl;
    cout << "Travellers: " << numTravelers << endl;
    cout << "Duration: " << numDays << " days" << endl;
    cout << "Selected Activities: " << selectedActs << endl;

    cout << "Accommodation: " << accomCost << endl;
    cout << "Transport: " << transCost << endl;
    cout << "Food: " << foodCost << endl;
    cout << "Activities: " << actCost << endl;

    cout << "Total Estimated Cost: " << totalCost << endl;
    cout << "Budget: " << userBudget << endl;

    compareBudget(totalCost, userBudget);
}

