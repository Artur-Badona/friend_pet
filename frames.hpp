#ifndef FRAMES_HPP
#define FRAMES_HPP

#include <vector>
#include <string>

struct Frames {
    std::vector<std::vector<std::vector<int>>> IDLE_STATE;
    std::vector<std::vector<std::vector<int>>> LAUGH_STATE;
};

Frames load_all_character_frames(std::string folder_path);

#endif