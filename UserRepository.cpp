//
// Created by Diego Gayosso Hernandez on 5/23/26.
//

#include "UserRepository.h"

#include <iostream>

#include "users_t.h"

#include <optional>

/* user
     * id
     * username
     * password
*/


// TODO maybe in the future turn it into json
std::optional<users_t> UserRepository::InsertUserToDataBase(std::string username, std::string password) {
    try {
        // connects and build a transaction bridge
        auto& conn = Database::getConnection();
        pqxx::work transaction(conn);

        //create the hash object and get the hashed password
        std::string HashedPassword = sha256(password);

        // get the result from database, returning gives us the row we just created
        pqxx::result rs = transaction.exec("INSERT INTO users (username,password) VALUES ($1, $2) RETURNING id, username, password;",pqxx::params{username, HashedPassword});

        // set a new user object
        users_t user;
        user.id       = rs[0]["id"].as<int>();
        user.username = rs[0]["username"].as<std::string>();
        user.password = rs[0]["password"].as<std::string>();

        transaction.commit();

        return user;
    }
    catch (const std::exception& e) {
        // TODO connection failed ot database failed to recieve?
        // TODO how to now display user already created
        return std::nullopt;
    }
}

//TODO
bool UserRepository::ValidateUser(std::string username, std::string password) {
    try {
        // connects and build a transaction bridge
        auto& conn = Database::getConnection();
        pqxx::work transaction(conn);

        //create the hash object and get the hashed password
        std::string HashedPassword = sha256(password);

        pqxx::result rs = transaction.exec("SELECT EXISTS(SELECT 1 FROM users WHERE username=$1 AND password=$2);", pqxx::params{username, HashedPassword});
        std::cout << rs[0][0].as<bool>() << std::endl;
        return rs[0][0].as<bool>();

    }catch (const std::exception& e) {
        //TODO i guess conenction failed
        std::cout << e.what() << std::endl;
    }



}