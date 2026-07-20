
#ifndef EDITOR_H
#define EDITOR_H
#include <string>
#include <vector>
#include <fstream>

class Editor {
private:
    std::vector<std::string> lines;
    int cursor_x, cursor_y;
    int screen_rows, screen_cols;
    std::string filename;
    bool modified;
    
public:
    Editor();
    void openFile(const std::string& path);
    void saveFile();
    void insertChar(char ch);
    void deleteChar();
    void moveCursor(int dx, int dy);
    void render();
    void run();
~Editor();
};

#endif