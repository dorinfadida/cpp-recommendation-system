//
// Created by dorin on 18/01/2025.
//

#include "RecommendationSystem.h"
#define MIN_VALUE 1
#define MAX_VALUE 10
#include <iostream>
#include <vector>
#include <cmath>
#include <numeric>
#include <limits>
#include <queue>

/**
 * Function to calculate the cosine of the angle between two vectors
 * @param vec1 first vector
 * @param vec2 second vector
 * @return cosine of the angle between the vectors
 */
double cosine_of_angle(const std::vector<double> &vec1,
                       const std::vector<double> &vec2) {
    if (vec1.size() != vec2.size()) {
        std::cerr << "Vectors must have the same size!" << std::endl;
        return -1.0;
    }
    double dotProd = 0;
    double mag1 = 0;
    double mag2 = 0;
    for (size_t i = 0; i < vec1.size(); i++) {
        dotProd += vec1[i] * vec2[i];
        mag1 += vec1[i] * vec1[i];
        mag2 += vec2[i] * vec2[i];
    }
    mag1 = std::sqrt(mag1);
    mag2 = std::sqrt(mag2);
    return dotProd / (mag1 * mag2);
}

sp_movie RecommendationSystem::get_movie(const std::string &name,
                                         int year) const {
    auto movie = std::make_shared<Movie>(name,
                                         year);
    auto it = system.find(movie);
    if (it == system.end()) {
        return nullptr;
    }
    return it->first;
}

sp_movie RecommendationSystem::add_movie_to_rs
(const std::string &name, int year,const std::vector<double> &features)
                                               {
    for (double val : features){
        if (val < MIN_VALUE || val > MAX_VALUE){
            throw std::invalid_argument("feature value is not in the range");
        }
    }
    auto movie = std::make_shared<Movie>
            (name, year);
    system.insert({movie, features});
    return movie;
}

std::ostream &operator<<(std::ostream &os, const RecommendationSystem &rs)
{
    for (auto movie : rs.system) {
        os << *(movie.first);
    }
    return os;
}

sp_movie RecommendationSystem::recommend_by_content(const User &user)
{
    double sum_ranks = std::accumulate(user.get_ranks().begin(),
                                      user.get_ranks().end(), 0.0,
                                      [](double sum, const std::\
                                      pair<sp_movie, double> &rank) {
                                           return sum + rank.second;
                                       });
    double avg_rank = sum_ranks / user.get_ranks().size();
    size_t pref_size = system.begin()->second.size();
    std::vector<double> user_pref(pref_size);
    for (auto movie : user.get_ranks()) {
        for (size_t i = 0; i < pref_size; i++) {
            user_pref[i] += system[movie.first][i] * (movie.second - avg_rank);
        }
    }
    double max_cos = std::numeric_limits<double>::lowest();
    sp_movie rec_mov = nullptr;
    for (auto movie : system) {
        if (user.get_ranks().count(movie.first) > 0) {
            continue;
        }
        double cos = cosine_of_angle(user_pref, movie.second);
        if (max_cos < cos) {
            max_cos = cos;
            rec_mov = movie.first;
        }
    }
    return rec_mov;
}

struct Compare { // compare function for the priority queue
    bool operator()(const std::pair<std::pair<sp_movie, double>, double> &a,
                    const std::pair<std::pair<sp_movie, double>, double> &b) {
        return a.second < b.second;
    }
};
double RecommendationSystem::predict_movie_score(const User &user,
                                                   const sp_movie &movie,
                                                   int k) {
    std::priority_queue <std::pair<std::pair<sp_movie,double>, double>,
            std::vector<std::pair<std::pair<sp_movie, double>, double>>,
            Compare> rate;
    for(const auto& cur_mov :
            user.get_ranks()){
        std::pair<std::pair<sp_movie,double>, double>
                obj(cur_mov,cosine_of_angle
                (system[cur_mov.first], system[movie]) );
        rate.push(obj);
    }
    double sum = 0;
    double sum_weights = 0;
    for (int i = 0; i < k; i++) {
        auto cur = rate.top();
        sum += cur.second * cur.first.second;
        sum_weights += cur.second;
        rate.pop();
    }
    return sum / sum_weights;
}

sp_movie RecommendationSystem::recommend_by_cf(const User &user, int k) {
    sp_movie best = nullptr;
    double best_dis = std::numeric_limits<double>::lowest();
    for (const auto &cur_mov : system) {
        if (user.get_ranks().count(cur_mov.first) > 0) {
            continue;
        }
        double cur_score = predict_movie_score(user, cur_mov.first, k);
        if (cur_score > best_dis) {
            best_dis = cur_score;
            best = cur_mov.first;
        }
    }
    return best;
}