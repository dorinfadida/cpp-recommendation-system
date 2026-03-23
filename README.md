# C++ Recommendation System

## Overview

This project implements a movie recommendation system in C++.

The system stores movies and their feature vectors, loads movie and user data from files, and provides recommendations using different recommendation methods.

## Features

* Store movies and their feature vectors
* Load movie data from input files
* Load users and their rankings
* Recommend movies based on user preferences
* Support content-based recommendation
* Support recommendation logic using existing user ratings

## Project Structure

* `Movie.*` – movie representation
* `RecommendationSystem.*` – core recommendation engine
* `RecommendationSystemLoader.*` – loads recommendation system data
* `User.*` – user representation and recommendation queries
* `UsersLoader.*` – loads users and their rankings
* `main.cpp` – example entry point for running the system

## Technologies

* C++
* STL
* Smart pointers
* Object-Oriented Programming

## Files Included

* `Movie.cpp`
* `Movie.h`
* `RecommendationSystem.cpp`
* `RecommendationSystem.h`
* `RecommendationSystemLoader.cpp`
* `RecommendationSystemLoader.h`
* `User.cpp`
* `User.h`
* `UsersLoader.cpp`
* `UsersLoader.h`
* `main.cpp`

## How to Build

Compile the project using:

```bash
g++ -std=c++11 *.cpp -o app
```

## How to Run

Example:

```bash
./app movies.txt users.txt
```

On Windows:

```bash
app.exe movies.txt users.txt
```

## Input

### movies.txt example

```
Matrix 1999 1 0 1
Titanic 1997 0 1 1
Inception 2010 1 1 0
```

### users.txt example

```
Alice Matrix 5 Titanic NA Inception 4
Bob Matrix NA Titanic 5 Inception 3
```

## Notes

This project was developed as part of a university programming assignment
and focuses on object-oriented design, data structures, and recommendation algorithms.
