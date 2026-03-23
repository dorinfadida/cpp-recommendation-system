//
// Created by dorin on 18/01/2025.
//

#include "UsersLoader.h"
#include "RecommendationSystemLoader.h"
#include <iostream>
#include <fstream>
#include <sstream>
#define INITIAL 7
#define MAX_VALUE 10
#define MIN_VALUE 1

 std::vector<User> UsersLoader::create_users
        (const std::string& users_file_path, std::unique_ptr
                <RecommendationSystem> rs) {
    std::ifstream file(users_file_path);
    if (!file.is_open()) {
        throw std::invalid_argument("file not found");
    }
    std::vector<User> user_vec;
    std::vector<sp_movie> movies;
    std::shared_ptr<RecommendationSystem> sp_sys = std::move(rs);
    std::string line;
    std::string movie_str;
    std::getline(file, line);
    std::istringstream iss(line);
    while(iss >> movie_str) {
        unsigned long place_sep = movie_str.find('-');
        std::string name = movie_str.substr(0, place_sep);
        int year = std::stoi(movie_str.substr(place_sep + 1));
        sp_movie cur_movie = sp_sys->get_movie(name, year);
        movies.emplace_back(cur_movie);
    }

    while(std::getline(file, line)) {
        std::istringstream iss(line);
        std::string user_name;
        iss >> user_name;
        rank_map r_map(INITIAL, sp_movie_hash, sp_movie_equal);
        std::string rate_str;
        for(auto& movie : movies){
            iss >> rate_str;
            if(rate_str == "NA") {
                continue;
            }
            double rate = std::stoi(rate_str);
            if(rate > MAX_VALUE || rate < MIN_VALUE) {
                throw std::invalid_argument
                ("feature value is not in the range");
            }
            r_map[movie] = rate;
        }
        User user(user_name, r_map, sp_sys);
        user_vec.emplace_back(user);
    }
     return user_vec;
}