#include "frames.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <curses.h>
using namespace std;

enum CharacterState { IDLE_STATE, LAUGH_STATE };

void setup_colors() {
    start_color();
    
    init_pair(0, COLOR_BLACK, COLOR_BLACK);
    init_pair(1, COLOR_WHITE, COLOR_WHITE);
    init_pair(2, COLOR_RED, 228);
    init_pair(3, COLOR_GREEN, 218);
}

int get_color_pair_for_number(int matrix_number) {
    switch(matrix_number) {
        case 0: return COLOR_PAIR(0);
        case 1: return COLOR_PAIR(1);
        case 2: return COLOR_PAIR(2);
        case 3: return COLOR_PAIR(3);
        default: return COLOR_PAIR(0);
    }
}

void draw_frames(CharacterState state, const Frames& frames, int current_frame) {
    const vector<vector<vector<int>>>* active_animation;
    
    switch (state) {
        case LAUGH_STATE:
            active_animation = &frames.LAUGH_STATE;
            break;
        case IDLE_STATE:
        default:
            active_animation = &frames.IDLE_STATE;
            break;
    }
    
    if (current_frame >= active_animation->size()) {
        current_frame = 0;
    }
    
    const auto& active_matrix = (*active_animation)[current_frame];

    for (size_t y = 0; y < active_matrix.size(); ++y) {
        for (size_t x = 0; x < active_matrix[y].size(); ++x) {
            int pixel_value = active_matrix[y][x];
            attron(get_color_pair_for_number(pixel_value));
            mvprintw(y, x * 2, "  "); 
            attroff(get_color_pair_for_number(pixel_value));
        }
    }
}

int handle_menu_input(int character, int selected_index, vector<string> options) {
    switch (character) {
        case KEY_LEFT:
            selected_index = (selected_index > 0) ? selected_index - 1 : options.size() - 1;
            return selected_index;
        case KEY_RIGHT:
            selected_index = (selected_index < options.size() - 1) ? selected_index + 1 : 0;
            return selected_index;
        default:
            return selected_index;
    }
}

void draw_menu(vector<string>& options, int selected_index) {
    for (int i = 0; i < options.size(); i++) {
        if (i == selected_index) attron(A_REVERSE);
        mvprintw(40, i*10, " %s ", options[i].c_str());
        if (i == selected_index) attroff(A_REVERSE);
    }
}

void eat_event() {
    for (int i = 0; i <= 6) {
        mvprintw(20, )
    }
}

int main() {
    Frames my_character = load_all_character_frames("./frames_text");
    CharacterState current_state = IDLE_STATE;
    
    initscr();
    keypad(stdscr, TRUE);
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    
    if (!has_colors()) {
        endwin();
        cout << "Error: Your terminal does not support color." << endl;
        return 1;
    }
    setup_colors();
    
    bool is_running = true;
    int current_frame = 0;
    int state_timer = 0;
    int total_idle_frames = my_character.IDLE_STATE.size();
    int total_laugh_frames = my_character.LAUGH_STATE.size();
    vector<string> options = {"Feed", "Play", "Quit"};
    int selected_index = 0;
    bool redraw_menu = true;
    
    // main game loop
    while (is_running) {
        int ch = getch();
        
        if (ch != ERR) { 
            int previous_index = selected_index;
            
            selected_index = handle_menu_input(ch, selected_index, options);
            if (selected_index != previous_index) {
                redraw_menu = true; 
            }
            
            if (ch == '\n' || ch == '\r' || ch == KEY_ENTER) {
                if (selected_index == 0) {
                } 
                else if (selected_index == 1) {
                    current_state = LAUGH_STATE;
                    current_frame = 0;
                    state_timer = 12; 
                } 
                else if (selected_index == 2) {
                    is_running = false;
                }
            }
        }
        
        if (ch == '\n' || ch == '\r' || ch == KEY_ENTER) {
            if (selected_index == 0) {
                eat_event();
            } 
            else if (selected_index == 1) {
                current_state = LAUGH_STATE;
                current_frame = 0;
                state_timer = 10;
            } 
            else if (selected_index == 2) {
                is_running = false;
            }
        }
        
        // render fase
        draw_frames(current_state, my_character, current_frame);
        if (redraw_menu) {
            draw_menu(options, selected_index);
            redraw_menu = false;
        }
        
        refresh();
    
        int current_max_frames = (current_state == LAUGH_STATE) ? total_laugh_frames : total_idle_frames;
        current_frame = (current_frame + 1) % current_max_frames;
        
        if (current_state == LAUGH_STATE) {
            state_timer--;
            
            if (state_timer <= 0) {
                current_state = IDLE_STATE;
                current_frame = 0;
            }
        }
        
        napms(200);
    }
    endwin();
    return 0;
}