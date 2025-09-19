#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>

// Struct to hold expense details
struct Expense
{
    std::string date;
    std::string category;
    std::string description;
    double amount;
};

// Function declarations
void menu();
void addExpense();
void viewExpenses();
void showSummary();

// Function definition
void menu()
{
    std::cout << "\n--- Expense Tracker ---\n";
    std::cout << "1. Add Expense\n";
    std::cout << "2. View All Expenses\n";
    std::cout << "3. Show Summary\n";
    std::cout << "4. Exit\n";
    std::cout << "Choose an option: ";
}

void addExpense()
{
    Expense e;
    std::cout << "Enter date (YYYY-MM-DD): ";
    std::cin >> e.date;
    std::cout << "Enter category: ";
    std::cin >> e.category;
    std::cin.ignore(); // clear newline from buffer
    std::cout << "Enter description: ";
    std::getline(std::cin, e.description);
    std::cout << "Enter amount: ";
    std::cin >> e.amount;

    std::ofstream file("expenses.txt", std::ios::app);
    if (file)
    {
        file << e.date << "," << e.category << ","
             << e.description << "," << e.amount << "\n";
        std::cout << "Expense added successfully!\n";
    }
    else
    {
        std::cout << "Error: Could not open file.\n";
    }
    file.close();
}

void viewExpenses()
{
    std::ifstream file("expenses.txt");
    if (!file)
    {
        std::cout << "No expenses recorded yet.\n";
        return;
    }

    std::string line;
    std::cout << "\nDate\t\tCategory\tAmount\tDescription\n";
    std::cout << "------------------------------------------------------\n";
    while (std::getline(file, line))
    {
        std::vector<std::string> fields;
        std::stringstream ss(line);
        std::string field;
        while (std::getline(ss, field, ','))
        {
            fields.push_back(field);
        }
        if (fields.size() < 4) continue; // skip malformed lines

        std::cout << fields[0] << "\t" << fields[1] << "\t"
                  << fields[3] << "\t" << fields[2] << "\n";
    }
    file.close();
}

void showSummary()
{
    std::ifstream file("expenses.txt");
    if (!file)
    {
        std::cout << "No expenses recorded yet.\n";
        return;
    }

    std::map<std::string, double> categoryTotals;
    std::string line;
    double grandTotal = 0;

    while (std::getline(file, line))
    {
        std::vector<std::string> fields;
        std::stringstream ss(line);
        std::string field;
        while (std::getline(ss, field, ','))
        {
            fields.push_back(field);
        }
        if (fields.size() < 4) continue; // skip malformed lines

        try
        {
            double amount = std::stod(fields[3]);
            categoryTotals[fields[1]] += amount;
            grandTotal += amount;
        }
        catch (...)
        {
            continue; // skip invalid amount
        }
    }

    std::cout << "\n--- Expense Summary ---\n";
    for (auto &entry : categoryTotals)
    {
        std::cout << entry.first << ": " << entry.second << "\n";
    }
    std::cout << "Total Spent: " << grandTotal << "\n";

    file.close();
}

// Main function
int main()
{
    int choice;
    do
    {
        menu();
        std::cin >> choice;
        switch (choice)
        {
        case 1:
            addExpense();
            break;
        case 2:
            viewExpenses();
            break;
        case 3:
            showSummary();
            break;
        case 4:
            std::cout << "Exiting...\n";
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
