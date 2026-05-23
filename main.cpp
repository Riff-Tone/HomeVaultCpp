#include <iostream>
#include <pqxx/pqxx>
#include <format>
#include "Database.h"
#include "users_t.h"
#include "files_t.h"
#include "sha256.h"


/*
 *files
     *owner
     *filename
     *diskfilename
     * filepath
     * filesize
     * filetype
 *
 * user
     * id
     * username
     * password
 */
enum testNum {
    TestCreateUser,
    TestInsertUser,
    TestDeleteUser,
    TestUpdateUser,
    TestGetUser,
    TestValidateUser


};
users_t CreateUser(std::string username, std::string password);
users_t getUser(const std::string& username);


// goal is to break and catch exceptions
void Test(testNum Testcase) {

    switch (Testcase) {
        case TestCreateUser:
            CreateUser("", "");
            break;
        case TestInsertUser:
            // TODO should be the same as create User????
            break;
        case TestDeleteUser:
            // TODO yet to be implemented
            break;
        case TestUpdateUser:
            // TODO yet to be implemented
            break;
        case TestGetUser:

            break;
        case TestValidateUser:
            break;

    }

}

SHA256 sha256;


users_t CreateUser(std::string username, std::string password) {
    // connects and build a transaction bridge
    auto& conn = Database::getConnection();
    pqxx::work transaction(conn);

    //create the hash object and get the hashed password
    auto result = sha256(password);

    users_t user;
    // execute the query
    // TODO it catches duplicates and too long arguments we can probably return it as a json?
    try {
        // get the result from database, returning gives us the row we just created
        pqxx::result rs = transaction.exec("INSERT INTO users (username,password) VALUES ($1, $2) RETURNING id, username, password",pqxx::params{username, result});

        // set a new user object
        user.id = rs[0]["id"].as<int>();
        user.username = rs[0]["username"].as<std::string>();
        user.password = rs[0]["password"].as<std::string>();

    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    transaction.commit();
    return user;

}


users_t getUser(const std::string& username) {
    auto& conn = Database::getConnection();
    pqxx::work transaction(conn);

    users_t users;
    try {
        pqxx::result rs = transaction.exec("SELECT id, username,password FROM users WHERE username = $1", pqxx::params{username});
        transaction.commit();

        users.id       = rs[0]["id"].as<int>();
        users.username = rs[0]["username"].as<std::string>();
        users.password = rs[0]["password"].as<std::string>();

    }catch (const std::exception& e){
        // TODO gets the user not found what about if it fails in general?
        std::cout << "ERROR: " << e.what() << std::endl;
    }

    return users;
}

void insertFile(const files_t& files) {
    auto& conn = Database::getConnection();
    pqxx::work transaction(conn);

    transaction.exec("INSERT INTO files (owner,filename,diskfilename,filepath,filesize,filetype) "
                                    "VALUES ('{}', '{}','{}','{}','{}','{}')",
                    pqxx::params{files.Owner,files.FileName, files.DiskFileName, files.FilePath, files.FileSize, files.FileType});

    transaction.commit();
}

bool validateUser(const std::string username, const std::string password) {
    // connects and build a transaction bridge
    auto& conn = Database::getConnection();
    pqxx::work transaction(conn);

    users_t user = getUser(username);
    bool userExists = user.id == -1 ? false : true;
    //TODO create passwordMatch bool
    bool passwordMatch = (sha256(username) == user.password);

    if (userExists && passwordMatch) {
        return true;
    }


    return false;
}


int main() {
    auto lang = "C++";
    std::cout << "Hello and welcome to " << lang << "!\n";

    Database::initialize();

    std::string username = "yughj";

    //auto user = CreateUser(username, "123");
    auto user = getUser(username);

    std::string result = std::format("Id: {} \nUserName: {} \nPassword: {}", user.id, user.username, user.password);

    std::cout << result << std::endl;
    return 0;

}