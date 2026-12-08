/*
Smart Travel Planner - Component 3 (Phase 2)
Authors: Nameera Awais & Roshan-e-Fatima
Roll No: F26BSCS054 & F26BSCS042
*/


#include <iostream>
#include <string>
using namespace std;

// Function Prototypes
int mainMenu();

void viewDestinations(string[], int[], int[], int[], int);

int destinationChoice();
int travelers();
int duration();
int budget();

int activities(int, string&, string[], int[][5], int, bool[]);

int calculateAccommodation(int, int, int, int[]);
int calculateTransport(int, int, int[]);
int calculateFood(int, int, int, int[]);

int calculateTotalCost(int, int, int, int);

void compareBudget(int, int);

void displaySummary(int, int, int, string, int, int,
    string[], int[], int[], int[]);

int linearSearch(string[], int, string);

void lookupActivityCost(string[], int, string[], int, int[][5]);


// Main Function
int main()
{
    const int DEST_SIZE = 4;
    const int ACT_SIZE = 5;

    // Destination Arrays
    string destinationNames[4] = { "Murree", "Hunza", "Swat", "Naran" };

    int accommodationRate[4] = { 9000, 12000, 8000, 10000 };

    int transportRate[4] = { 4000, 15000, 6000, 8000 };

    int foodRate[4] = { 3000, 3000, 2000, 2500 };

    // Activity Arrays
    string activityNames[5] = {
        "Sightseeing", "Hiking", "Boating", "Museum", "Adventure"
    };

    int activityCost[4][5] = {
        { 500, 1000, 800, 300, 1500 },
        { 700, 1200, 1500, 400, 2000 },
        { 400, 900, 1000, 350, 1800 },
        { 600, 1500, 1200, 300, 2200 }
    };

    bool selected[5];

    int choice = 0;

    while (choice != 4)
    {
        choice = mainMenu();

        if (choice == 1)
        {
            viewDestinations(destinationNames, accommodationRate,
                transportRate, foodRate, DEST_SIZE);

            int destChoice = destinationChoice();
            int destIndex = destChoice - 1;

            int numTravelers = travelers();
            int numDays = duration();

            string selectedActs;

            int actCost = activities(numTravelers, selectedActs,
                activityNames, activityCost, destIndex, selected);

            int userBudget = budget();

            displaySummary(destChoice, numTravelers, numDays,
                selectedActs, actCost, userBudget,
                destinationNames, accommodationRate,
                transportRate, foodRate);
        }

        else if (choice == 2)
        {
            viewDestinations(destinationNames, accommodationRate,
                transportRate, foodRate, DEST_SIZE);
        }

        else if (choice == 3)
        {
            lookupActivityCost(destinationNames, DEST_SIZE,
                activityNames, ACT_SIZE, activityCost);
        }

        else if (choice == 4)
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
        cout << "3. Look up activity cost" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        cin >> menuChoice;

        if (menuChoice >= 1 && menuChoice <= 4)
        {
            return menuChoice;
        }

        cout << "Invalid choice! Please enter 1, 2, 3 or 4." << endl;
    }
}


// Displays destinations and their rates using arrays
void viewDestinations(string destinationNames[], int accommodationRate[],
    int transportRate[], int foodRate[], int destSize)
{
    cout << "\nAvailable Destinations (PKR)" << endl;

    for (int i = 0; i < destSize; i++)
    {
        cout << i + 1 << ". " << destinationNames[i]
            << " - Accommodation: " << accommodationRate[i]
            << ", Transport: " << transportRate[i]
            << ", Food: " << foodRate[i] << endl;
    }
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

    while (count < 1 || count > 10)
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

    while (days < 1 || days > 30)
    {
        cout << "Invalid duration! Enter between 1 and 30 days: ";
        cin >> days;
    }

    return days;
}


// Displays activities, prevents duplicates and calculates their cost
int activities(int numTravelers, string& selectedActs,
    string activityNames[], int activityCost[][5],
    int destIndex, bool selected[])
{
    int actChoice = -1;
    int totalPerPerson = 0;

    selectedActs = "";
    bool first = true;

    // Initially marks all activities as not selected
    for (int i = 0; i < 5; i++)
    {
        selected[i] = false;
    }

    while (actChoice != 0)
    {
        cout << "\nAvailable Activities" << endl;

        for (int i = 0; i < 5; i++)
        {
            cout << i + 1 << ". " << activityNames[i]
                << " (Rs. " << activityCost[destIndex][i] << ")" << endl;
        }

        cout << "Enter activity choice (0 to finish): ";
        cin >> actChoice;

        if (actChoice >= 1 && actChoice <= 5)
        {
            int index = actChoice - 1;

            if (selected[index])
            {
                cout << "Already added!" << endl;
            }
            else
            {
                selected[index] = true;

                totalPerPerson += activityCost[destIndex][index];

                if (!first)
                {
                    selectedActs += ", ";
                }

                selectedActs += activityNames[index];

                first = false;
            }
        }

        else if (actChoice != 0)
        {
            cout << "Invalid activity choice! Enter 1 to 5 or 0 to finish."
                << endl;
        }
    }

    if (first)
    {
        selectedActs = "None";
    }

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


// Calculates accommodation cost using accommodation array
int calculateAccommodation(int destChoice, int numTravelers,
    int numDays, int accommodationRate[])
{
    int rooms = (numTravelers + 1) / 2;
    int nights = numDays - 1;

    return rooms * nights * accommodationRate[destChoice - 1];
}


// Calculates transport cost using transport array
int calculateTransport(int destChoice, int numTravelers,
    int transportRate[])
{
    return numTravelers * transportRate[destChoice - 1];
}


// Calculates food cost using food array
int calculateFood(int destChoice, int numTravelers,
    int numDays, int foodRate[])
{
    return numTravelers * numDays * foodRate[destChoice - 1];
}


// Calculates total trip cost
int calculateTotalCost(int accomCost, int transCost,
    int foodCost, int actCost)
{
    return accomCost + transCost + foodCost + actCost;
}


// Compares total cost with user budget
void compareBudget(int totalCost, int userBudget)
{
    if (totalCost <= userBudget)
    {
        int remaining = userBudget - totalCost;

        cout << "WITHIN BUDGET - remaining PKR "
            << remaining << endl;
    }
    else
    {
        int exceeded = totalCost - userBudget;

        cout << "OVER BUDGET - exceeded by PKR "
            << exceeded << endl;
    }
}


// Displays final trip summary
void displaySummary(int destChoice, int numTravelers, int numDays,
    string selectedActs, int actCost, int userBudget,
    string destinationNames[], int accommodationRate[],
    int transportRate[], int foodRate[])
{
    string destName = destinationNames[destChoice - 1];

    int accomCost = calculateAccommodation(destChoice,
        numTravelers, numDays, accommodationRate);

    int transCost = calculateTransport(destChoice,
        numTravelers, transportRate);

    int foodCost = calculateFood(destChoice,
        numTravelers, numDays, foodRate);

    int totalCost = calculateTotalCost(accomCost,
        transCost, foodCost, actCost);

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


// Performs linear search and returns index or -1
int linearSearch(string arr[], int size, string key)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
        {
            return i;
        }
    }

    return -1;
}


// Looks up activity cost for a particular destination
void lookupActivityCost(string destinationNames[], int destSize,
    string activityNames[], int actSize, int activityCost[][5])
{
    string destName, actName;

    cout << "\nEnter destination name: ";
    cin >> destName;

    cout << "Enter activity name: ";
    cin >> actName;

    int destIndex = linearSearch(destinationNames, destSize, destName);

    int actIndex = linearSearch(activityNames, actSize, actName);

    if (destIndex == -1)
    {
        cout << "Destination not found" << endl;
    }

    if (actIndex == -1)
    {
        cout << "Activity not found" << endl;
    }

    if (destIndex != -1 && actIndex != -1)
    {
        cout << "Cost shown: PKR "
            << activityCost[destIndex][actIndex]
            << " per person" << endl;
    }
}*/

/*
Smart Travel Planner - Component 3 (Phase 2)
Authors: Nameera Awais & Roshan-e-Fatima
Roll No: F26BSCS054 & F26BSCS042
*/

#include <iostream>
#include <string>
using namespace std;
//function prototypes

int mainMenu();

void viewDestinations(string[], int[], int[], int[], int);

int destinationChoice();
int travelers();
int duration();
int budget();

int activities(int, string&, string[], int[][5], int, int[]);

int calculateAccommodation(int, int, int, int[]);
int calculateTransport(int, int, int[]);
int calculateFood(int, int, int, int[]);

int calculateTotalCost(int, int, int, int);

void compareBudget(int, int);

void displaySummary(int, int, int, string, int, int,
    string[], int[], int[], int[]);

int linearSearch(string[], int, string);

void lookupActivityCost(string[], int, string[], int, int[][5]);


int main()
{
    const int D = 4;
    const int A = 5;

    //Arrays for destinations, accommodation, transport, food, activities and their costs
    string dest[D] = { "Murree", "Hunza", "Swat", "Naran" };

    int accom[D] = { 9000, 12000, 8000, 10000 };

    int trans[D] = { 4000, 15000, 6000, 8000 };

    int food[D] = { 3000, 3000, 2000, 2500 };


    string acts[A]
    {
        "Sightseeing", "Hiking", "Boating", "Museum", "Adventure"
    };

    int cost[D][A]
    {
        { 500, 1000, 800, 300, 1500 },
        { 700, 1200, 1500, 400, 2000 },
        { 400, 900, 1000, 350, 1800 },
        { 600, 1500, 1200, 300, 2200 }
    };

    int selected[A];

    int choice = 0;

    while (choice != 4)
    {
        choice = mainMenu();

        if (choice == 1)
        {
            viewDestinations(dest, accom, trans, food, D);

            int destChoice = destinationChoice();
            int numTravelers = travelers();
            int numDays = duration();

            string selectedActs;

            int actCost = activities(numTravelers, selectedActs,
                acts, cost, destChoice - 1, selected);

            int userBudget = budget();

            displaySummary(destChoice, numTravelers, numDays,
                selectedActs, actCost, userBudget,
                dest, accom, trans, food);
        }

        else if (choice == 2)
            viewDestinations(dest, accom, trans, food, D);

        else if (choice == 3)
            lookupActivityCost(dest, D, acts, A, cost);

        else if (choice == 4)
            cout << "Thank you for using the Travel Planner!" << endl;
    }

    return 0;
}



int mainMenu()
{
    int menuChoice;

    while (true)
    {
        cout << "\n1. Plan a trip" << endl;
        cout << "2. View available destinations" << endl;
        cout << "3. Look up activity cost" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        cin >> menuChoice;

        if (menuChoice >= 1 && menuChoice <= 4)
            return menuChoice;

        cout << "Invalid choice! Please enter 1, 2, 3 or 4." << endl;
    }
}


void viewDestinations(string dest[], int accom[], int trans[], int food[], int size)
{
    cout << "\nAvailable Destinations (PKR)" << endl;

    for (int i = 0; i < size; i++)
        cout << i + 1 << ". " << dest[i]
        << " - Accommodation: " << accom[i]
        << ", Transport: " << trans[i]
        << ", Food: " << food[i] << endl;
}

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



int travelers()
{
    int count;

    cout << "Enter number of travellers from 1 till 10: ";
    cin >> count;

    while (count < 1 || count > 10)
    {
        cout << "Invalid number! Enter between 1 and 10: ";
        cin >> count;
    }

    return count;
}


int duration()
{
    int days;

    cout << "Enter trip duration in days 1 till 30: ";
    cin >> days;

    while (days < 1 || days > 30)
    {
        cout << "Invalid duration! Enter between 1 and 30 days: ";
        cin >> days;
    }

    return days;
}


int activities(int numTravelers, string& selectedActs,
    string acts[], int cost[][5], int destIndex, int selected[])
{
    int actChoice = -1;
    int totalPerPerson = 0;
    int first = 1;



    for (int i = 0; i < 5; i++)
        selected[i] = 0;

    while (actChoice != 0)
    {
        cout << "Available Activities" << endl;

        for (int i = 0; i < 5; i++)
            cout << i + 1 << ". " << acts[i]
            << " (Rs: " << cost[destIndex][i] << ")" << endl;

        cout << "Enter activity choice 0 to finish: ";
        cin >> actChoice;

        if (actChoice >= 1 && actChoice <= 5)
        {
            int index = actChoice - 1;

            if (selected[index] == 1)
                cout << "Already added!" << endl;

            else
            {
                selected[index] = 1;

                totalPerPerson += cost[destIndex][index];

                if (first == 0)
                    selectedActs += ", ";

                selectedActs += acts[index];

                first = 0;
            }
        }

        else if (actChoice != 0)
            cout << "Invalid activity choice! Enter 1 to 5 or 0 to finish."
            << endl;
    }

    if (first == 1)
        selectedActs = "None";

    return numTravelers * totalPerPerson;
}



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


int calculateAccommodation(int destChoice, int numTravelers, int numDays, int accom[])
{
    int rooms = (numTravelers + 1) / 2;
    int nights = numDays - 1;

    return rooms * nights * accom[destChoice - 1];
}

int calculateTransport(int destChoice, int numTravelers, int trans[])
{
    return numTravelers * trans[destChoice - 1];
}


int calculateFood(int destChoice, int numTravelers, int numDays, int food[])
{
    return numTravelers * numDays * food[destChoice - 1];
}
int calculateTotalCost(int accomCost, int transCost,
    int foodCost, int actCost)
{
    return accomCost + transCost + foodCost + actCost;
}
void compareBudget(int totalCost, int userBudget)
{
    if (totalCost <= userBudget)
    {
        int remaining = userBudget - totalCost;

        cout << "WITHIN BUDGET - remaining PKR "
            << remaining << endl;
    }

    else
    {
        int exceeded = totalCost - userBudget;

        cout << "OVER BUDGET - exceeded by PKR "
            << exceeded << endl;
    }
}
void displaySummary(int destChoice, int numTravelers, int numDays,
    string selectedActs, int actCost, int userBudget,
    string dest[], int accom[], int trans[], int food[])
{
    string destName = dest[destChoice - 1];

    int accomCost = calculateAccommodation(destChoice,
        numTravelers, numDays, accom);

    int transCost = calculateTransport(destChoice, numTravelers, trans);

    int foodCost = calculateFood(destChoice, numTravelers, numDays, food);

    int totalCost = calculateTotalCost(accomCost,
        transCost, foodCost, actCost);

    cout << "\nTrip Summary" << endl;
    cout << "Destination is : " << destName << endl;
    cout << "Travellers are : " << numTravelers << endl;
    cout << "Duration is : " << numDays << " days" << endl;
    cout << "Selected Activities is/are : " << selectedActs << endl;

    cout << "Accommodation: " << accomCost << endl;
    cout << "Transport: " << transCost << endl;
    cout << "Food: " << foodCost << endl;
    cout << "Activities: " << actCost << endl;

    cout << "Total Estimated Cost: " << totalCost << endl;
    cout << "Budget: " << userBudget << endl;

    compareBudget(totalCost, userBudget);
}
int linearSearch(string arr[], int size, string key)
{
    for (int i = 0; i < size; i++)
        if (arr[i] == key)
            return i;

    return -1;
}

void lookupActivityCost(string dest[], int destSize,
    string acts[], int actSize, int cost[][5])
{
    string destName, actName;

    cout << "\nEnter destination name: ";
    cin >> destName;

    cout << "Enter activity name: ";
    cin >> actName;

    int destIndex = linearSearch(dest, destSize, destName);

    int actIndex = linearSearch(acts, actSize, actName);

    if (destIndex == -1)
        cout << "Destination not found" << endl;

    if (actIndex == -1)
        cout << "Activity not found" << endl;

    if (destIndex != -1 && actIndex != -1)
        cout << "Cost shown: PKR "
        << cost[destIndex][actIndex] << " per person" << endl;
}

