/*
    Filename: Catalog.cpp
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
#include "Catalog.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
#include <fstream>
#include <sstream>
#include <cstdlib>

using namespace std;

unordered_map<string, Movie> movieCatalog;
map<string, list<Movie>> genreMap;
list<Movie> recentMovies;
// Function to add a movie to the catalog
void addMovie(const string& title, const string& genre, int year, float rating, bool verbose) {
    Movie newMovie(title, genre, year, rating);
    movieCatalog[title] = newMovie;
    genreMap[genre].push_back(newMovie);
    recentMovies.push_front(newMovie);

    if (recentMovies.size() > 10) {
        recentMovies.pop_back();
    }
    if (verbose) {
        cout << "Movie added: " << title << endl;
    }

}
// Function to clear the screen
extern void clearScreen();

//Function to wait for user input before returning to the menu
extern void waitForKey();

// Function to display all movies in the catalog with pagination
void displayAllMovies() {
    vector<Movie> allMovies;

    
    for (const auto& pair : movieCatalog) {
        allMovies.push_back(pair.second);
    }

    int totalMovies = allMovies.size();
    if (totalMovies == 0) {
        cout << "No movies in the catalog.\n";
        return;
    }

    
    int pageSize = 10;
    int totalPages = (totalMovies + pageSize - 1) / pageSize; 

    int pageNumber = 1;

    while (true) {
        clearScreen();
        
        int start = (pageNumber - 1) * pageSize;
        int end = min(start + pageSize, totalMovies);
        
        cout << "Displaying page " << pageNumber << " of " << totalPages << ":\n";
        cout << "-------------------------\n";
        for (int i = start; i < end; ++i) {
            const Movie& m = allMovies[i];
            cout << m.title << " (" << m.year << ") - " << m.rating << " stars\n";
        }

        
        cout << "\nPage " << pageNumber << " of " << totalPages << endl;
        cout << "-------------------------\n";
        if (pageNumber > 1) {
            cout << "Press 'p' for previous page.\n";
        }
        if (pageNumber < totalPages) {
            cout << "Press 'n' for next page.\n";
        }
        cout << "Press 'q' to quit viewing.\n";

        
        char choice;
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 'n' && pageNumber < totalPages) {
            pageNumber++;
        } else if (choice == 'p' && pageNumber > 1) {
            pageNumber--;
        } else if (choice == 'q') {
            break;
        } else {
            cout << "Invalid choice. Please enter 'n', 'p', or 'q'.\n";
            waitForKey();
        }
    }
}

// Function to search for a movie by title
void searchMovie(const string& query) {
    string lowerQuery = query;
    transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);

    bool found = false;
    for (const auto& pair : movieCatalog) {
        string title = pair.first;
        string lowerTitle = title;
        transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);

        if (lowerTitle.find(lowerQuery) != string::npos) {
            const Movie& m = pair.second;
            cout << "\nMatch found:\n";
            cout << "Title: " << m.title << "\nGenre: " << m.genre
                 << "\nYear: " << m.year << "\nRating: " << m.rating << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No movies found matching \"" << query << "\"\n";
    }
}

// Function to list movies by genre
void listByGenre(const string& genre) {
    if (genreMap.count(genre)) {
        cout << "Movies in genre: " << genre << endl;
        for (const Movie& m : genreMap[genre]) {
            cout << m.title << " (" << m.year << ") - " << m.rating << " stars" << endl;
        }
    } else {
        cout << "No movies found in this genre.\n";
    }
}

// Function to list all available genres
void listAvailableGenres() {
    set<string> genres;
    for (const auto& pair : movieCatalog) {
        genres.insert(pair.second.genre);
    }

    if (genres.empty()) {
        cout << "No genres available.\n";
        return;
    }

    cout << "Available genres:\n";
    int index = 1;
    for (const auto& genre : genres) {
        cout << "  " << index++ << ". " << genre << endl;
    }
}

// Function to prompt the user to select a genre
string promptGenreSelection() {
    set<string> genreSet;
    for (const auto& pair : movieCatalog) {
        genreSet.insert(pair.second.genre);
    }

    if (genreSet.empty()) {
        cout << "No genres available.\n";
        return "";
    }

    
    vector<string> genres(genreSet.begin(), genreSet.end());

    cout << "Available genres:\n";
    for (size_t i = 0; i < genres.size(); ++i) {
        cout << "  " << i + 1 << ". " << genres[i] << endl;
    }

    int choice = 0;
    while (true) {
        cout << "Select a genre by number: ";
        cin >> choice;
        cin.ignore();

        if (choice >= 1 && static_cast<size_t>(choice) <= genres.size()) {
            return genres[choice - 1];
        } else {
            cout << "Invalid selection. Try again.\n";
        }
    }
}

// Function to list recently added movies
void listRecentMovies() {
    cout << "Recently Added Movies:\n";
    for (const Movie& m : recentMovies) {
        cout << m.title << " (" << m.year << ") - " << m.genre << " - " << m.rating << " stars" << endl;
    }
}

// Function to load movies from a file
void loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file) {
        cout << "No saved data found.\n";
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string title, genre, yearStr, ratingStr;

        getline(ss, title, ',');
        getline(ss, genre, ',');
        getline(ss, yearStr, ',');
        getline(ss, ratingStr);

        int year = stoi(yearStr);
        float rating = stof(ratingStr);

        addMovie(title, genre, year, rating, false);
    }

    file.close();
    cout << "Loaded movies from " << filename << endl;
}

// Function to save movies to a file
void saveToFile(const string& filename) {
    ofstream file(filename);
    for (const auto& pair : movieCatalog) {
        const Movie& m = pair.second;
        file << m.title << "," << m.genre << "," << m.year << "," << m.rating << "\n";
    }
    file.close();
    cout << "Saved movies to " << filename << endl;
}

// Function to remove a movie from the catalog
void removeMovie() {
    cout << "Enter part of the movie title to search: ";
    string query;
    getline(cin, query);

    string lowerQuery = query;
    transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);

    vector<const Movie*> matches;
    for (const auto& pair : movieCatalog) {
        string title = pair.first;
        string lowerTitle = title;
        transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);

        if (lowerTitle.find(lowerQuery) != string::npos) {
            matches.push_back(&pair.second);
        }
    }

    if (matches.empty()) {
        cout << "No matching movies found.\n";
        return;
    }

    cout << "\nMatching movies:\n";
    for (size_t i = 0; i < matches.size(); ++i) {
        cout << "  " << i + 1 << ". " << matches[i]->title << " (" << matches[i]->year << ") - " << matches[i]->genre << " - " << matches[i]->rating << " stars\n";
    }

    int selection = 0;
    while (true) {
        cout << "Select a movie to remove (0 to cancel): ";
        cin >> selection;
        cin.ignore();

        if (selection == 0) {
            cout << "Cancelled.\n";
            return;
        }

        if (selection >= 1 && static_cast<size_t>(selection) <= matches.size()) {
            const Movie* toRemove = matches[selection - 1];

            cout << "Are you sure you want to delete \"" << toRemove->title << "\"? (y/n): ";
            char confirm;
            cin >> confirm;
            cin.ignore();

            if (tolower(confirm) == 'y') {
                string title = toRemove->title;
                string genre = toRemove->genre;

                movieCatalog.erase(title);
                genreMap[genre].remove_if([&title](const Movie& m) { return m.title == title; });
                if (genreMap[genre].empty()) {
                    genreMap.erase(genre);
                }
                recentMovies.remove_if([&title](const Movie& m) { return m.title == title; });

                cout << "Movie removed: " << title << endl;
            } else {
                cout << "Deletion cancelled.\n";
            }
            return;
        }

        cout << "Invalid selection. Try again.\n";
    }
}