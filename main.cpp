#include <iostream>
#include <pqxx/pqxx>
#include <format>

#include "users_t.h"
#include "files_t.h"
#include "HomeVaultAPI.h"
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

HomeVaultAPI API;


// goal is to break and catch exceptions
void Test(testNum Testcase) {

    switch (Testcase) {
        case TestCreateUser:
            // empty username
            API.CreateUser("", "");
            // to long of a username
            API.CreateUser("diegodiegodiegodiegodiegodiegodiego", "123");
            // TODO password constraints? FMA
            API.CreateUser("diego4", "diegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiegodiego");
            // empty password
            API.CreateUser("angel", "");
            // already used username
            API.CreateUser("angel", "123");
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

            API.Login("diego", "123");
            API.Login("angel", "123");
            API.Login("angel", "124");
            break;

    }

}







// users_t getUser(const std::string& username) {
//     auto& conn = Database::getConnection();
//     pqxx::work transaction(conn);
//
//     users_t users;
//     try {
//         pqxx::result rs = transaction.exec("SELECT id, username,password FROM users WHERE username = $1", pqxx::params{username});
//         transaction.commit();
//
//         users.id       = rs[0]["id"].as<int>();
//         users.username = rs[0]["username"].as<std::string>();
//         users.password = rs[0]["password"].as<std::string>();
//
//     }catch (const std::exception& e){
//         // TODO gets the user not found what about if it fails in general?
//         std::cout << "ERROR: " << e.what() << std::endl;
//     }
//
//     return users;
// }

// void insertFile(const files_t& files) {
//     auto& conn = Database::getConnection();
//     pqxx::work transaction(conn);
//
//     transaction.exec("INSERT INTO files (owner,filename,diskfilename,filepath,filesize,filetype) "
//                                     "VALUES ('{}', '{}','{}','{}','{}','{}')",
//                     pqxx::params{files.Owner,files.FileName, files.DiskFileName, files.FilePath, files.FileSize, files.FileType});
//
//     transaction.commit();
// }

// TODO
// bool validateUser(const std::string username, const std::string password) {
//     // connects and build a transaction bridge
//     auto& conn = Database::getConnection();
//     pqxx::work transaction(conn);
//
//     users_t user = getUser(username);
//     bool userExists = user.id == -1 ? false : true;
//
//     //TODO create passwordMatch bool
//     bool passwordMatch = (sha256(username) == user.password);
//
//     if (userExists && passwordMatch) {
//         return true;
//     }
//
//
//     return false;
// }


int main() {
    auto lang = "C++";
    std::cout << "Hello and welcome to " << lang << "!\n";


    // std::string username = "yughj";
    //
    // //auto user = CreateUser(username, "123");
    // auto user = getUser(username);

    Test(testNum::TestValidateUser);

    //std::string result = std::format("Id: {} \nUserName: {} \nPassword: {}", user.id, user.username, user.password);

    //std::cout << result << std::endl;
    return 0;

}