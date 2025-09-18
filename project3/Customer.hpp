#ifndef CUSTOMER_HPP
#define CUSTOMER_HPP

#include <string>

class Customer
{
private:
    std::string name;
    int priorityLevel;
    int serviceTime;

public:
    Customer(const std::string& name);

    void setPriorityLevel();
    void setServiceTime();

    int getServiceTime() const;
    int getPriorityLevel() const;
    std::string getName() const;

    bool operator>(const Customer& other) const;
};

#endif
