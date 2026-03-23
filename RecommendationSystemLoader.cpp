//
// Created by dorin on 18/01/2025.
//
#include "RecommendationSystemLoader.h"
#include <iostream>
#include <fstream>
#include <sstream>

sp_rec_sys RecommendationSystemLoader::create_rs_from_movies(
        const std::string &str) {
    std::ifstream file(str);
    if (!file.is_open()) {
        throw std::invalid_argument("file not found");
    }
    sp_rec_sys rs = std::make_unique<RecommendationSystem>();
    std::string line;
    while (std::getline(file, line)) {
        size_t sep_line = line.find('-');
        std::string name = line.substr(0, sep_line);
        int year = std::stoi(line.substr(sep_line+1,
                                         line.find(' ')-sep_line-1));
        std::vector<double> features;
        double num;
        std::istringstream iss(line.substr(line.find(' ') + 1));
        while(iss >> num) {
            features.push_back(num);
        }
        rs->add_movie_to_rs(name, year, features);
    }
    return rs;
}