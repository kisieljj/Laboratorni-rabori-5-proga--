#include "Database.h"
extern "C" {
    #include "sqlite3.h"
}
#include <string>
#include <iostream>

Database::Database(const char* dbPath)
    : db(nullptr)
{
    if (sqlite3_open(dbPath, &db) != SQLITE_OK)
    {
        db = nullptr;
        return;
    }

    const char* sql =
        "CREATE TABLE IF NOT EXISTS people ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "first_name TEXT NOT NULL,"
        "last_name TEXT NOT NULL"
        ");";

    sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
}

Database::~Database()
{
    if (db)
        sqlite3_close(db);
}

void Database::addPerson(const Person& person)
{
    if (!db) return;

    std::string sql =
        "INSERT INTO people (first_name, last_name) VALUES ('" +
        person.firstName + "', '" + person.lastName + "');";

    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

void Database::updatePerson(int id, const Person& person)
{
    if (!db) return;

    std::string sql =
        "UPDATE people SET "
        "first_name = '" + person.firstName +
        "', last_name = '" + person.lastName +
        "' WHERE id = " + std::to_string(id) + ";";

    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

void Database::deletePerson(int id)
{
    if (!db) return;

    std::string sql =
        "DELETE FROM people WHERE id = " + std::to_string(id) + ";";

    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

static int callback(void* data, int argc, char** argv, char** colName)
{
    auto* vec =
        static_cast<std::vector<std::pair<int, Person>>*>(data);

    int id = std::stoi(argv[0]);
    std::string first = argv[1] ? argv[1] : "";
    std::string last = argv[2] ? argv[2] : "";

    vec->push_back({ id, Person(first, last) });
    return 0;
}

std::vector<std::pair<int, Person>> Database::getAll()
{
    std::vector<std::pair<int, Person>> result;

    if (!db) return result;

    const char* sql =
        "SELECT id, first_name, last_name FROM people;";

    sqlite3_exec(db, sql, callback, &result, nullptr);

    return result;
}

std::vector<Person> Database::getAllPersons()
{
    std::vector<Person> result;

    const char* sql = "SELECT first_name, last_name FROM people;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            std::string fn = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            std::string ln = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));

            result.emplace_back(fn, ln);
        }
    }

    sqlite3_finalize(stmt);
    return result;
}
