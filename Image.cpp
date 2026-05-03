#include "Image.h"
#include <fstream>
#include <print>

// Реализация конструктора
Image::Image(int w, int h)
{
    width = w;
    height = h;
    pixels.resize(width * height);
}

// Реализация метода закраски
void Image::setPixel(int x, int y, Color color)
{
    if (x >= 0 && x < width && y >= 0 && y < height)
    {
        int index = y * width + x;
        pixels[index] = color;
    }
}

// Реализация сохранения
bool Image::saveToPPM(const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::println("Ошибка: не удалось создать файл {}", filename);
        return false;
    }

    file << "P3\n" << width << " " << height << "\n255\n";

    for (const Color& pixel : pixels)
    {
        file << pixel.r << " " << pixel.g << " " << pixel.b << "\n";
    }

    file.close();
    return true;
}
