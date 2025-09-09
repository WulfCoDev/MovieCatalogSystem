/*
    Filename: Movie.cpp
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
#include "Movie.h"
#include <iostream>

// Constructor and member function implementations
Movie::Movie() : title(""), genre(""), year(0), rating(0.0f) {}

Movie::Movie(string t, string g, int y, float r)
    : title(t), genre(g), year(y), rating(r) {}

// Function to print movie details
void Movie::print() const {
        std::cout << "Title: " << title << "\n"
                  << "Genre: " << genre << "\n"
                  << "Year: " << year << "\n"
                  << "Rating: " << rating << " stars\n";
    }