//
// Created by dorin on 17/01/2025.
//

#include "User.h"

User::User(const std::string &name, rank_map &user_rank,
           std::shared_ptr<RecommendationSystem> rec_sys)
           :name(name), user_rank(user_rank), rec_sys(rec_sys) {}

std::string User::get_name() const {
    return name;
}

rank_map User::get_ranks() const {
    return user_rank;
}

void User::add_movie_to_user(const std::string &name, int year,
                             const std::vector<double> &features,
                             double rate) {
    auto current_movie = rec_sys->add_movie_to_rs
            (name, year, features);
    user_rank[current_movie] = rate;
}

sp_movie User::get_rs_recommendation_by_content() {
    return rec_sys->recommend_by_content(*this);
}

double User::get_rs_prediction_score_for_movie
(const std::string &name, int year, int k) {
    sp_movie p_movie = rec_sys->get_movie(name, year);
    return rec_sys->predict_movie_score(*this, p_movie, k);
}

sp_movie User::get_rs_recommendation_by_cf(int k) {
    return rec_sys->recommend_by_cf(*this, k);
}

std::ostream &operator<<(std::ostream &os, const User &user) {
    os << "name: " << user.name << std::endl
    << *(user.rec_sys) << std::endl;
    return os;
}