// FinalProjectBudgetTracker2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <iomanip>
#include <string>


const double BUDGET = 2880.00; // Budget for the project
const double RENT = 1045.00;
const double INSURANCE = 180.00;
const double GROCERIES = 390.00;
const double CAR = 160.00;
const double UTILITIES = 285.00;
const double INVEST = 600.00;
const double WANTS = BUDGET - (RENT + INSURANCE + GROCERIES + CAR + UTILITIES + INVEST); // Remaining budget for wants

// Arrays used to store purchases 
const int MAX_PURCHASES = 1000;

int purchaseDays[MAX_PURCHASES];
int purchaseCategories[MAX_PURCHASES];
double purchaseAmounts[MAX_PURCHASES];
std::string purchaseDescriptions[MAX_PURCHASES];

int purchaseCount = 0; // Counter for the number of purchases made

// Making a category number into a title for display 
std::string categoryName(int category)
{
	if (category == 1)
		return "Rent";
	else if (category == 2)
		return "Car insurance";
	else if (category == 3)
		return "Groceries";
	else if (category == 4)
		return "Gasoline and car maintenance";
	else if (category == 5)
		return "Utilities";
	else if (category == 6)
		return "Investments";
	else if (category == 7)
		return "Wants";
	else
		return "Unknown";
}

// Finding the number of days in a month
int daysInMonth(int month, int year)
{ 
	if (month == 2) // February
	{
		if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
			return 29; // Leap year

		return 28; // Not a leap year
	}
	else if (month == 4 || month == 6 || month == 9 || month == 11) // April, June, September, November
		return 30;
	else
		return 31; // January, March, May, July, August, October, December
}

// Add a purchase to the arrays
void logPurchase(int month, int year)
{
	int day, category;
	double amount; 
	std::string description; 

	if (purchaseCount >= MAX_PURCHASES)
	{
		std::cout << "Maximum number of purchases reached\n";
		return;
	}

	std::cout << "\nLOG A PURCHASE\n";
	std::cout << "Enter day of purchase: ";
	std::cin >> day;

	if (!std::cin || day < 1 || day > daysInMonth(month, year))
	{
		std::cout << "invalid day\n";
		return;
	}

	std::cout << "1. Rent\n";
	std::cout << "2. Car insurance\n";
	std::cout << "3. Groceries\n";
	std::cout << "4. Gasoline and car maintenance\n";
	std::cout << "5. Utilities\n";
	std::cout << "6. Investments\n";
	std::cout << "7. Wants\n";
	std::cout << "Enter category of purchase: ";
	std::cin >> category;

	if (!std::cin || category < 1 || category > 7)
	{
		std::cout << "invalid category\n";
		return;
	}

	std::cout << "Enter amount of purchase: $ ";
	std::cin >> amount;

	if (!std::cin || amount < 0.01)
	{
		std::cout << "invalid amount\n";
		return;
	}

	std::cin.ignore(10000, '\n'); // Clear the input buffer

	std::cout << "Enter description of purchase: ";

	if (!std::getline(std::cin, description))
		return;

	// Store the purchase in the arrays
	purchaseDays[purchaseCount] = day;
	purchaseCategories[purchaseCount] = category;
	purchaseAmounts[purchaseCount] = amount;
	purchaseDescriptions[purchaseCount] = description;
	
	// Increment the purchase count
	purchaseCount++;

	std::cout << "Purchase logged\n";
}

// Calculated remainig budget 
double reserve(double budget, double spent)
{
	if (spent < budget)
		return budget - spent;
	else
		return 0;

}

// Calculated and display of the monthly budget 
void showBudget()
{
	double rentSpent = 0;
	double insuranceSpent = 0;
	double grocerySpent = 0;
	double carSpent = 0;
	double utilitiesSpent = 0;
	double investSpent = 0;
	double wantsSpent = 0;

	int category;
	double amount;

	// purchase stored in arrays
	for (int i = 0; i < purchaseCount; i++)
	{
		category = purchaseCategories[i];
		amount = purchaseAmounts[i];

		if (category == 1)
			rentSpent += amount;
		else if (category == 2)
			insuranceSpent += amount;
		else if (category == 3)
			grocerySpent += amount;
		else if (category == 4)
			carSpent += amount;
		else if (category == 5)
			utilitiesSpent += amount;
		else if (category == 6)
			investSpent += amount;
		else if (category == 7)
			wantsSpent += amount;
	}

	double totalSpent = rentSpent + insuranceSpent + grocerySpent + carSpent + utilitiesSpent + investSpent + wantsSpent;

	double remaining = BUDGET - totalSpent;

	double reserved = reserve(RENT, rentSpent)
		+ reserve(INSURANCE, insuranceSpent)
		+ reserve(GROCERIES, grocerySpent)
		+ reserve(CAR, carSpent)
		+ reserve(UTILITIES, utilitiesSpent)
		+ reserve(INVEST, investSpent);

	double availableForWants = remaining - reserved;

	std::cout << "\nMONTHLY BUDGET\n";

	std::cout << "Rent (due 1st): $" << rentSpent << " / $" << RENT << std::endl;
	std::cout << "Insurance (due 27th): $" << insuranceSpent << " / $" << INSURANCE << std::endl;
	std::cout << "Groceries: $" << grocerySpent << " / $" << GROCERIES << std::endl;
	std::cout << "Gasoline and Car Maintenance: $" << carSpent << " / $" << CAR << std::endl;
	std::cout << "Utilities: $" << utilitiesSpent << " / $" << UTILITIES << std::endl;
	std::cout << "Investments: $" << investSpent << " / $" << INVEST << std::endl;
	std::cout << "Wants: $" << wantsSpent << " / $" << WANTS << std::endl;

	std::cout << "\nMonthly budget: $" << BUDGET << std::endl;
	std::cout << "Total spent: $" << totalSpent << std::endl;
	std::cout << "Remaining balance: $" << remaining << std::endl;
	std::cout << "Reserved for needs and investments: $" << reserved << std::endl;
	std::cout << "Available for wants: $" << availableForWants << std::endl;

	if (remaining < -0.005)
		std::cout << "Monthly budget exceeded\n";
	else if (availableForWants < -0.005)
		std::cout << "Not enough money for budgeted needs and investments\n";
}

// Display for all purchases made
void viewHistory(int month, int year)
{
	std::cout << "\nPURCHASE HISTORY\n";

	if (purchaseCount == 0)
	{
		std::cout << "No purchases recorded\n";
		return;
	}

	for (int i = 0; i < purchaseCount; i++)
	{
		std::cout << i + 1 << ". ";
		std::cout << month << "/" << purchaseDays[i] << "/" << year;
		std::cout << " | " << categoryName(purchaseCategories[i]);
		std::cout << " | $" << purchaseAmounts[i];
		std::cout << " | " << purchaseDescriptions[i] << std::endl;
	}

	std::cout << "Total purchases: " << purchaseCount << std::endl;

}

int main()
{
	int month, year, choice = 0;

	std::cout << std::fixed << std::setprecision(2); // Set output to 2 decimal places

	std::cout << "MONTHLY BUDGET PROGRAM\n";

	std::cout << "Enter month (1-12): ";
	std::cin >> month;

	std::cout << "Enter year: ";
	std::cin >> year;

	if (!std::cin || month < 1 || month > 12 || year < 1999 || year > 2100)
	{
		std::cout << "invalid month or year\n";
		return 0;
	}

	while (choice != 4)
	{
		std::cout << "\nMONTHLY BUDGET MENU (" << month << "/" << year << ")\n";

		std::cout << "1. Log a purchase\n";
		std::cout << "2. Show monthly budget\n";
		std::cout << "3. View purchase history\n";
		std::cout << "4. Exit\n";
		std::cout << "Enter choice: ";
		std::cin >> choice;

		if (std::cin && choice == 1)
		{
			logPurchase(month, year);
			showBudget();
		}
		else if (std::cin && choice == 2)
			showBudget();
		else if (std::cin && choice == 3)
			viewHistory(month, year);
		else if (std::cin && choice == 4)
		{
			std::cout << "End of Log\n";
		}
		else
		
			std::cout << "invalid choice\n";

		// reset the input stream in case of invalid input
		if (std::cin.eof())
			break;

		if (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			choice = 0;
		}
	}

		return 0;
}

//testing testing 