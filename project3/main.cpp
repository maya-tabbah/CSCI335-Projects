#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include "MaxHeap.hpp"
#include "Customer.hpp"

int main()
{
    srand(static_cast<unsigned int>(time(nullptr))); //random

    //create MaxHeap for Customer objects
    MaxHeap<Customer> customerQueue;

    //Clerk's service history
    std::vector<Customer> history;

    //add 10 customers
    for (int i = 0; i < 10; i++)
    {
        std::string name = "Customer_" + std::to_string(i + 1);
        Customer c(name);
        std::cout << "Customer arrived: " << c.getName()
                  << " with priority " << c.getPriorityLevel() << "\n";
        customerQueue.insert(c);
    }

    std::cout << " " << std::endl;

    // Serve all customers
    while (!customerQueue.isEmpty())
    {
        Customer c = customerQueue.deleteMax();
        c.setServiceTime();
        std::cout << "Serving: " << c.getName()
                  << " --> Service time: " << c.getServiceTime() << "\n";
        history.push_back(c);
    }

    // Sort history by service time
    std::sort(history.begin(), history.end(),
        [](const Customer& a, const Customer& b) {
            return a.getServiceTime() < b.getServiceTime();
        });

    //print the sorted service records
    std::cout << "\nClerk's Service Record: \n";
    for (const auto& c : history)
        {
        std::cout << c.getName()
                  << " | Priority: " << c.getPriorityLevel()
                  << " | Service Time: " << c.getServiceTime() << " mins\n";
    }
}
