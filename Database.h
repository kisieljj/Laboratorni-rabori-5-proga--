#pragma once

#include <vector>
#include <utility>
#include "Person.h"

// forward declaration
struct sqlite3;

class Database
{
public:
    Database(const char* dbPath);
    ~Database();

    void addPerson(const Person& person);
    void updatePerson(int id, const Person& person);
    void deletePerson(int id);
    std::vector<Person> getAllPersons();
    std::vector<std::pair<int, Person>> getAll();

private:
    sqlite3* db;
};
