#include "HashTable.h"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

class LibrarySystem
{
private:
    HashTable* catalog;

public:
    LibrarySystem(size_t tableSize = 10)
    {
        catalog = new HashTable(tableSize);
    }

    ~LibrarySystem() {
        delete catalog;
    }

    void loadBooksFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
        {
            std::cout << "Error: Could not open file " << filename << std::endl;
            return;
        }

        std::string line;
        int count = 0;

        while (std::getline(file, line))
        {
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string title, author, genre;

            // Parse CSV format: Title, Author, Genre
            if (std::getline(ss, title, ',') &&
                std::getline(ss, author, ',') &&
                std::getline(ss, genre)) {

                // Trim whitespace
                title.erase(0, title.find_first_not_of(" \t"));
                title.erase(title.find_last_not_of(" \t") + 1);
                author.erase(0, author.find_first_not_of(" \t"));
                author.erase(author.find_last_not_of(" \t") + 1);
                genre.erase(0, genre.find_first_not_of(" \t"));
                genre.erase(genre.find_last_not_of(" \t") + 1);

                // Combine author and genre as value
                std::string value = author + " - " + genre;
                catalog->insert(title, value);
                count++;
            }
        }

        file.close();
        std::cout << "Successfully loaded " << count << " books from " << filename << std::endl;
    }

    void searchBook(const std::string& title)
    {
        std::string* result = catalog->search(title);
        if (result)
        {
            std::cout << "Found: " << title << " -> " << *result << std::endl;
        }
        else
        {
            std::cout << "Book not found: " << title << std::endl;
        }
    }

    void displayCatalog()
    {
        catalog->display();
    }

    void showMenu()
    {
        std::cout << "\n=== Library Book Catalog System ===" << std::endl;
        std::cout << "1. Load books from file" << std::endl;
        std::cout << "2. Search for a book by title" << std::endl;
        std::cout << "3. Display hash table" << std::endl;
        std::cout << "4. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cout << std::flush; // Force output
    }

    void run()
    {
        int choice;
        std::string input;

        while (true)
        {
            showMenu();

            if (!(std::cin >> choice))
            {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid input. Please enter a number." << std::endl;
                continue;
            }
            std::cin.ignore(); // Clear input buffer

            switch (choice)
                {
                case 1:
                {
                    std::cout << "Enter filename (aka enter: books.txt): ";
                    std::getline(std::cin, input);
                    if (input.empty()) {
                        input = "books.txt";
                    }

                    loadBooksFromFile(input);
                    break;
                }

                case 2:
                {
                    std::cout << "Enter book title to search: ";
                    std::getline(std::cin, input);
                    searchBook(input);
                    break;
                }

                case 3:
                {
                    displayCatalog();
                    break;
                }

                case 4:
                {
                    std::cout << "Bye!" << std::endl;
                    return;
                }

                default:
                {
                    std::cout << "Invalid choice. Please try again." << std::endl;
                    break;
                }
            }
        }
    }
};

int main()
{
    //std::cout << "Program starting" << std::endl;

    // Create library system with hash table size of 10

    LibrarySystem library(10);

    library.run();

    //std::cout << "Program has ended." << std::endl;
}