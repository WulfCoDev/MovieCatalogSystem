/*
    Filename: main.cpp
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


#include <iostream>
#include "Catalog.h"
#include <cstdlib>

using namespace std;


// Function to display the menu
void showMenu() {
    cout << "\n--- Movie Catalog Menu ---\n";
    cout << "1. Add Movie\n";
    cout << "2. Display All Movies\n";
    cout << "3. Search Movie by Title\n";
    cout << "4. List Movies by Genre\n";
    cout << "5. Show Recently Added Movies\n";
    cout << "6. Remove a Movie\n";
    cout << "7. Exit\n";
    cout << "Choose an option: ";
}

// Function to clear the screen
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    }

// Function to wait for user input before returning to the menu
void waitForKey() {
        cout << "\nPress Enter to return to the menu...";
        cin.ignore();
        cin.get();
    }

int main() {
    const string FILENAME = "data/movies.txt";

    // Load movies from file at the start
    loadFromFile(FILENAME);

    int choice;
    string title, genre;
    int year;
    float rating;

    do {
        clearScreen();
        showMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            
            case 1:
            // Add a new movie
                clearScreen();
                cout << "Enter title: ";
                getline(cin, title);
                cout << "Enter genre: ";
                getline(cin, genre);
                cout << "Enter year: ";
                cin >> year;
                cout << "Enter rating (0-10): ";
                cin >> rating;
                cin.ignore();
                addMovie(title, genre, year, rating);
                waitForKey();
                break;

            case 2:
            // Display all movies
                clearScreen();
                displayAllMovies();
                waitForKey();
                break;

            case 3:
            // Search for a movie by title
                clearScreen();
                cout << "Enter title to search: ";
                getline(cin, title);
                searchMovie(title);
                waitForKey();
                break;

            case 4:
            // List movies by genre
                clearScreen();
                genre = promptGenreSelection();
                if (!genre.empty()) {
                    listByGenre(genre);
                }
                waitForKey();
                break;
            
            case 5:
            // Show recently added movies
                clearScreen();
                listRecentMovies();
                waitForKey();
                break;

            case 6: {
                // Remove a movie
                clearScreen();
                removeMovie();
                waitForKey();
                break;
                }
                

            case 7:
            // Exit the program
                saveToFile(FILENAME);
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice.\n";
                waitForKey();
        }

    } while (choice != 7);

    return 0;
}
