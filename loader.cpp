#include "frames.hpp"
#include <vector>
#include <fstream>
#include <string>
#include <filesystem>
#include <iostream>
using namespace std;
namespace fs = filesystem;

vector<vector<int>> load_single_file(string file_name) {
    ifstream file(file_name);
    
    vector<vector<int>> frame;
    vector<int> row;
    string line;
    
    if (!file.is_open()) {
        cerr << "Error opening file: " << file_name << endl;
        return frame;
    }
    
    while (getline(file, line)) {
        for (char c: line) {
            if (isdigit(c)) {
                row.push_back(c - '0');
            }
        }
        if (!row.empty()) {
            frame.push_back(row);
            row.clear();
        }
    }
    return frame;
}

Frames load_all_character_frames(string folder_path) {
    Frames frames;
    
    if (!fs::exists(folder_path)) {
        cerr << "Warning: Directory not found." << endl;
        return frames;
    }
    
    for (const auto& entry : fs::directory_iterator(folder_path)) {
        string filename = entry.path().filename().string();
        string full_path = entry.path().string();
        
        if (filename.find("idle") != string::npos) {
            frames.IDLE_STATE.push_back(load_single_file(full_path));
        } else if (filename.find("laugh") != string::npos) {
            frames.LAUGH_STATE.push_back(load_single_file(full_path));
        }
    }
    
    return frames;
}