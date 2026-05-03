#include <print>
#include <filesystem>
#include <complex>
#include <cmath>
#include <thread>
#include <vector>
#include "Image.h"

int getMandelbrotIteratoins(double cx, double cy, int max_iterations)
{
    std::complex<double> c(cx, cy);
    std::complex<double> z(0, 0);

    for (int i = 0; i < max_iterations; ++i)
    {
        if (std::abs(z) > 2.0) return i;
        z = z * z + c;
    }
    return max_iterations;
}

int main(int argc, char* argv[])
{
    // Дефолтные настройки
    int width = 1920;
    int height = 1080;
    int max_iterations = 250;
    std::string filename = "fractal.ppm";

    // Проверка количества потоков на устройстве
    unsigned int num_threads = std::thread::hardware_concurrency();
    if (num_threads == 0) num_threads = 4;

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];

        if (arg == "--width" && i + 1 < argc)
        {
            width = std::stoi(argv[++i]);
        }
        else if (arg == "--height" && i + 1 < argc)
        {
            height = std::stoi(argv[++i]);
        }
        else if (arg == "--threads" && i + 1 < argc)
        {
            num_threads = std::stoi(argv[++i]);
        }
        else if (arg == "--out" && i + 1 < argc)
        {
            filename = argv[++i];
        }
        else if (arg == "--help")
        {
            std::println("Использование: {} [--width W][--height H] [--threads T]  [--out FILE]", argv[0]);
            std::println("Пример: {} --width 3840 --height 2160 --out 4k.ppm", argv[0]);
            return 0;
        }
        else
        {
            std::println("Неизвестный аргумент или пропущенно значение: {}", arg);
            return 1;
        }
    }

    std::println("Настройки: {}x{} пикселей | Потоков: {} | Файл: {}", width, height, num_threads, filename);

    std::println("Запуск рендера в 4k фрактала на {} потоках...", num_threads);

    // Вектор в котором храняться задачи для ядер
    Image canvas(width, height);
    std::vector<std::thread> threads;
    int rows_per_thread = height / num_threads;

    // Описание работы ядра от start_y до end_y
    auto renderChunk = [&](int start_y, int end_y)
    {
        for (int y = start_y; y < end_y; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                double aspect_rario = static_cast<double>(width) / height;
                double cx = -2.5 + (4.0 * x) / width;
                double cy = -1.125 * (aspect_rario / 1.77) + (2.25 * y * (aspect_rario / 1.77)) / height;

                int iter = getMandelbrotIteratoins(cx, cy, max_iterations);

                if (iter == max_iterations)
                {
                    canvas.setPixel(x, y, {0, 0, 0});
                } else
                {
                    int r = static_cast<int>(std::sin(0.3 * iter + 0) * 127 + 128);
                    int g = static_cast<int>(std::sin(0.3 * iter + 2) * 127 + 128);
                    int b = static_cast<int>(std::sin(0.3 * iter + 4) * 127 + 128);
                    canvas.setPixel(x, y, {r, g, b});
                }
            }
        }
    };
    // Назначение задач (запуск потоков)
    for (unsigned int i = 0; i < num_threads; ++i)
    {
        int start_y = i * rows_per_thread;
        int end_y = (i == num_threads - 1) ? height : start_y + rows_per_thread;
        threads.emplace_back(renderChunk, start_y, end_y);
    }

    for (auto& t : threads)
    {
        t.join();
    }

    if (canvas.saveToPPM(filename))
    {
        std::println("Готово! Сохранено: {}/{}", std::filesystem::current_path().string(), filename);
    }

    return 0;
}