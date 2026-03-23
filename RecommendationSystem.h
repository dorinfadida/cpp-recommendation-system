//
// Created on 2/20/2022.
//

#ifndef RECOMMENDATIONSYSTEM_H
#define RECOMMENDATIONSYSTEM_H
#include "User.h"
#include <map>

class User;

struct map_comparator
{
    bool operator()(const sp_movie& sp_movie1, const sp_movie& sp_movie2) const
    {
        return (*sp_movie1 < *sp_movie2);
    }
};
class RecommendationSystem
{
private:
    std::map<sp_movie,const std::vector<double>,map_comparator> system;
public:
    RecommendationSystem() = default;
sp_movie get_movie(const std::string &name, int year) const;
sp_movie add_movie_to_rs(const std::string &name, int year,
                         const std::vector<double> &features) ;
friend std::ostream &operator<<(std::ostream &os,
        const RecommendationSystem &rs);
sp_movie recommend_by_content(const User &user);
double predict_movie_score(const User &user, const sp_movie &movie, int k);
sp_movie recommend_by_cf(const User &user_ranking, int k);
};

#endif // RECOMMENDATIONSYSTEM_H
