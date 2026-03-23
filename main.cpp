#include "RecommendationSystemLoader.h"
#include "UsersLoader.h"
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        std::cout << "Usage: <movies_file> <users_file>" << std::endl;
        return 1;
    }

    // load recommendation system (movies + features)
    auto rs = RecommendationSystemLoader::create_rs_from_movies_file(argv[1]);

    // load users
    auto users = UsersLoader::create_users_from_file(argv[2], rs);

    // print recommendation for each user
    for (const auto& user : users)
    {
        auto rec_movie = user->get_recommendation_by_content();
        if (rec_movie != nullptr)
        {
            std::cout << "User recommendation: "
                      << rec_movie->get_name()
                      << " (" << rec_movie->get_year() << ")"
                      << std::endl;
        }
    }

    return 0;
}