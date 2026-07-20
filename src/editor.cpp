#include "../include/editor.h"
#include <ncurses.h>
#include <iostream>
#include <fstream>
#include <algorithm>

Editor::Editor() : cursor_x(0), cursor_y(0), modified(false) 
{
    initscr();
    raw();
    keypad(stdscr, TRUE);
    noecho();
    getmaxyx(stdscr, screen_rows, screen_cols);
    lines.push_back("");
}

Editor::~Editor() 
{
    endwin(); 
}

void Editor::openFile(const std::string& path) 
{
    filename = path;
    std::ifstream file(path);
    if (file.is_open()) 
    {
        lines.clear();  
        std::string line;
        while (std::getline(file, line)) 
        {
            lines.push_back(line);
        }
        file.close();
    }
    if (lines.empty()) lines.push_back("");
}

void Editor::saveFile() 
{
    if (filename.empty()) 
    {
        // Якщо немає імені файлу - просимо ввести
        mvprintw(screen_rows - 2, 0, "Save as: ");
        refresh();
        char buffer[256];
        echo();  // Тимчасово вмикаємо відображення
        getnstr(buffer, 255);
        noecho();
        filename = buffer;
    }
    
    std::ofstream file(filename);
    if (file.is_open()) 
    {
        for (const auto& line : lines) 
        {
            file << line << '\n';
        }
        file.close();
        modified = false;
    }
}

void Editor::insertChar(char ch) 
{
    if (ch == '\n') 
    {
        std::string new_line = lines[cursor_y].substr(cursor_x);
        lines[cursor_y] = lines[cursor_y].substr(0, cursor_x);
        lines.insert(lines.begin() + cursor_y + 1, new_line);
        cursor_y++;
        cursor_x = 0;
    } 
    else 
    {
        lines[cursor_y].insert(cursor_x, 1, ch);
        cursor_x++;
    }
    modified = true;
}

void Editor::deleteChar() 
{
    if (cursor_x > 0) 
    {
        lines[cursor_y].erase(cursor_x - 1, 1);
        cursor_x--;
        modified = true;
    } 
    else if (cursor_y > 0) 
    {
        std::string current = lines[cursor_y];
        lines.erase(lines.begin() + cursor_y);
        cursor_y--;
        cursor_x = lines[cursor_y].length();
        lines[cursor_y] += current;
        modified = true;
    }
}

void Editor::moveCursor(int dx, int dy) 
{
    int new_x = cursor_x + dx;
    int new_y = cursor_y + dy;
    
    if (new_y >= 0 && new_y < (int)lines.size()) 
    {
        cursor_y = new_y;
        cursor_x = std::min(new_x, (int)lines[cursor_y].length());
    }
}

void Editor::render() 
{
    clear();
    
    int row = 0;
    for (const auto& line : lines) 
    {
        if (row < screen_rows - 1) 
        {
            mvprintw(row, 0, "%s", line.c_str());
        }
        row++;
    }
    
    attron(A_REVERSE);
    std::string status = filename.empty() ? "[New File]" : filename;
    status += " " + std::to_string(lines.size()) + " lines ";
    status += modified ? "* " : " ";
    status += "[Ctrl+W:save] [Ctrl+X:exit]"; 
    mvprintw(screen_rows - 1, 0, "%-*s", screen_cols, status.c_str());
    attroff(A_REVERSE);
    
    move(cursor_y, cursor_x);
    refresh();
}

void Editor::run() 
{
    int ch;
    while ((ch = getch()) != 27) 
    { 
        switch (ch) {
        case KEY_UP:    
            moveCursor(0, -1);
            break;
        case KEY_DOWN:
            moveCursor(0, 1);
            break;
        case KEY_LEFT:  
            moveCursor(-1, 0); 
            break;
        case KEY_RIGHT: 
            moveCursor(1, 0); 
            break;
        case KEY_BACKSPACE:
            deleteChar();
            break;
        case 127:       
            deleteChar();
            break;      
        case KEY_DC:
            if (cursor_x < (int)lines[cursor_y].length()) 
            {
            lines[cursor_y].erase(cursor_x, 1);
            modified = true;
            }
            else if (cursor_y < (int)lines.size() - 1) 
            {
            lines[cursor_y] += lines[cursor_y + 1];
            lines.erase(lines.begin() + cursor_y + 1);
            modified = true;
            }
            break;     
        case '\n':      
            insertChar('\n'); 
            break;    
        case 23: 
            saveFile();
            break;     
        case 24: 
            if (modified) 
            {
                mvprintw(screen_rows - 2, 0, "Save changes? (y/n) ");
                refresh();
                int answer = getch();
                if (answer == 'y' || answer == 'Y') 
                {
                saveFile();
                }
            }
            return;
            break; 
        default:
            if (ch >= 32 && ch <= 126) 
            {
            insertChar((char)ch);
            }
            break;
        }
        render();  
    }
}