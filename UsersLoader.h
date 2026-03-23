//
// Created on 2/21/2022.
//
#ifndef USERFACTORY_H
#define USERFACTORY_H
#include "User.h"
#include "RecommendationSystem.h"

class UsersLoader
{
public:
    UsersLoader() = delete;
    static std::vector<User> create_users
            (const std::string& users_file_path, std::unique_ptr
            <RecommendationSystem> rs) ;
};

#endif //USERFACTORY_H
