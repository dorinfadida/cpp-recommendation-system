
#ifndef RECOMMENDATIONSYSTEMLOADER_H
#define RECOMMENDATIONSYSTEMLOADER_H
#include "RecommendationSystem.h"

typedef std::unique_ptr<RecommendationSystem> sp_rec_sys;
class RecommendationSystemLoader
{
public:
    RecommendationSystemLoader() = delete;
    static sp_rec_sys create_rs_from_movies(const std::string& str);
};



#endif // RECOMMENDATIONSYSTEMLOADER_H
