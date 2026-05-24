//
// Created by Diego Gayosso Hernandez on 5/23/26.
//

#ifndef HOMEVAULTCPP_USERREPOSITORY_H
#define HOMEVAULTCPP_USERREPOSITORY_H
#include "Database.h"
#include "sha256.h"
#include "users_t.h"


class UserRepository {
    public:
        std::optional<users_t> InsertUserToDataBase(std::string username, std::string password);

        bool ValidateUser(std::string username, std::string password);

    private:
    Database database;
    SHA256 sha256;


};


#endif //HOMEVAULTCPP_USERREPOSITORY_H