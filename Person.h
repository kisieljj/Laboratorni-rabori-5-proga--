#pragma once
#include <string>

class Person
{
public:
    std::string firstName;
    std::string lastName;

    Person() = default;
    Person(const std::string& firstName, const std::string& lastName);
};
