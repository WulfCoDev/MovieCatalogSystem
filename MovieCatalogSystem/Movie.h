/*
    Filename: Movie.h
    Text files used by program: movies.txt
    Description: Movie Catalog Management System
    This program allows users to manage a movie catalog, including adding, searching,
    displaying, and removing movies. It also allows users to filter movies by genre and
    view recently added movies. The data is saved to and loaded from a text file.
    The program uses a simple text-based menu for user interaction.
    Authors: Christian Alexander, Samuel De Leon, Pedro Ruiz
    Class: CSCI-120-71
    Date: 05-07-2025
 */
#ifndef MOVIE_H
#define MOVIE_H

#include <string>
using namespace std;

// Movie class definition
class Movie {
public:
    string title;
    string genre;
    int year;
    float rating;

    Movie();
    Movie(string t, string g, int y, float r);
    void print() const;
};

#endif