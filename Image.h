#pragma once
#include <vector>
#include <string>

struct Color
{
    int r, g, b;
};

class Image
{
private:
    int width;
    int height;
    std::vector<Color> pixels;

public:
    Image(int w, int h);
    void setPixel(int x, int y, Color color);
    bool saveToPPM(const std::string& filename);
};