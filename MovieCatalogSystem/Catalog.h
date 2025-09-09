/*
    Filename: Catalog.h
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
#ifndef CATALOG_H
#define CATALOG_H

#include "Movie.h"
#include <unordered_map>
#include <map>
#include <list>
#include <string>

void addMovie(const string& title, const string& genre, int year, float rating, bool verbose = true);
void displayAllMovies();
void searchMovie(const string& title);
void listByGenre(const string& genre);
void listAvailableGenres();
string promptGenreSelection();
void listRecentMovies();
void loadFromFile(const string& filename);
void saveToFile(const string& filename);
void removeMovie();


#endif
