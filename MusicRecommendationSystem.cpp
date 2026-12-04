#include "MusicRecommendationSystem.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

MusicRecommendationSystem::MusicRecommendationSystem() {
}

void MusicRecommendationSystem::addSong(const Song& song) {
    // Add the song to the library
    songLibrary.push_back(song);                                   

    // Update the existing rows (edges to the new song)
    for (auto& row : graph) {
        row.push_back(0);  // Add a new column (for the new song)
    }
            
    graph.push_back(vector<int>(songLibrary.size(), 0));                    
}

void MusicRecommendationSystem::addRecommendation(int fromSongIndex, int toSongIndex) {
    try {
        // Make sure indices are within bounds
        int librarySize = static_cast<int>(songLibrary.size());                    // <-- NEW
        if (fromSongIndex < 0 || fromSongIndex >= librarySize ||                   // <-- CHANGED
            toSongIndex < 0 || toSongIndex >= librarySize) {                       // <-- CHANGED
            throw out_of_range("Vertex index out of bounds.");
        }
        // Add the edge to the graph   
        graph[fromSongIndex][toSongIndex] = 1;                                     
    } catch (const out_of_range& e) {
        cout << "Error: " << e.what() << endl;
    }
}

void MusicRecommendationSystem::displaySongs() const {
    // Display details of all songs in song library
    for (size_t i = 0; i < songLibrary.size(); ++i) {       
        cout << "[" << i << "] ";    
        songLibrary[i].display();                           
        cout << endl;                                       
    }                                                       
}

void MusicRecommendationSystem::displayRecommendations() const {
    cout << "Recommendation Graph (Adjacency Matrix):\n";
    // Display all values of adjacency matrix
    
    cout << "     ";                                      
    for (size_t col = 0; col < graph.size(); ++col) {
        cout << setw(3) << col;
    }
    cout << "\n";

    for (size_t row = 0; row < graph.size(); ++row) {
        cout << setw(3) << row << " |";
        for (size_t col = 0; col < graph[row].size(); ++col) {
            cout << setw(3) << graph[row][col];
        }
        cout << "\n";
    }                                                     
}

void MusicRecommendationSystem::createPlaylist(const string& startSongName) const {
    int startSongIndex = -1;
    for (size_t i = 0; i < songLibrary.size(); ++i) {
        if (songLibrary[i].getTitle() == startSongName) {
            startSongIndex = i;
            break;
        }
    }

    if (startSongIndex == -1) {
        cout << "Error: Song not found in the library.\n";
        return;
    }

    vector<bool> visited(songLibrary.size(), false);
    queue<int> toExplore;
    vector<int> playlist;  // Playlist indices

    toExplore.push(startSongIndex);
    visited[startSongIndex] = true;

    while (!toExplore.empty()) {
        int current = toExplore.front();
        toExplore.pop();
        playlist.push_back(current);

        // Enqueue unvisited recommended songs.                                   
        for (size_t next = 0; next < graph[current].size(); ++next) {             
            if (graph[current][next] == 1 && !visited[next]) {                    
                visited[next] = true;  
                toExplore.push(next);                                             
            }                                                                     
        }                                                                         
        }

    // Display the playlist in the order the songs were reached  
    cout << "\nPlaylist starting from \"" << startSongName << "\":\n";         
    for (size_t i = 0; i < playlist.size(); ++i) {                            
        cout << i + 1 << ". ";                                                
        songLibrary[playlist[i]].displaySimple();                             
    }                                                                         
}