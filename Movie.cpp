
#include "Movie.h"
#define HASH_START 17
#define RES_MULT 31
#include <iostream>


/**
 * constructor for movie
 * @param name
 * @param publish_year
 */
Movie::Movie(std::string const &name, int publish_year) :name(name),
publish_year(publish_year) {}

/**
 * print the movie
 * @param os
 * @param movie
 * @return
 */
std::ostream& operator<<(std::ostream& os, const Movie & movie) {
    os << movie.name << " (" << movie.publish_year << ")" << std::endl;
    return os;
}
/**
*operator < for movie
 * @param other
 * @return true if the year of this movie is smaller than the year
 * of the other movie
 * or if the years are equal and the name of this movie is smaller
 * than the name of the other movie
 */
bool Movie::operator<(const Movie &other) const {
    if(this->publish_year == other.publish_year) {
        return(this->name < other.name);
    }
    return(this->publish_year < other.publish_year);
}


std::string Movie::get_name() const {
    return name;
}

int Movie::get_year() const {
    return publish_year;
}


/**
 * hash function used for a unordered_map (implemented for you)
 * @param movie shared pointer to movie
 * @return an integer for the hash map
 */
std::size_t sp_movie_hash(const sp_movie& movie){
    std::size_t res = HASH_START;
    res = res * RES_MULT + std::hash<std::string>()(movie->get_name());
    res = res * RES_MULT + std::hash<int>()(movie->get_year());
    return res;
}

/**
 * equal function used for an unordered_map (implemented for you)
 * @param m1
 * @param m2
 * @return true if the year and name are equal else false
 */
bool sp_movie_equal(const sp_movie& m1,const sp_movie& m2){
    return !(*m1 < *m2) && !(*m2 < *m1);
}





