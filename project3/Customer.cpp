#include "Customer.hpp"
#include <cstdlib>

Customer::Customer(const std::string& name) : name(name), serviceTime(0)
{
    setPriorityLevel();
}

void Customer::setPriorityLevel()
{
    priorityLevel = rand() % 101;
}

void Customer::setServiceTime()
{
    serviceTime = rand() % 61;
}

int Customer::getServiceTime() const
{
    return serviceTime;
}

int Customer::getPriorityLevel() const
{
    return priorityLevel;
}

std::string Customer::getName() const
{
    return name;
}

bool Customer::operator>(const Customer& other) const
{
    return priorityLevel > other.priorityLevel;
}
