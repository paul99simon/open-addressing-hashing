#pragma once

#include <cstddef>
#include <cmath>
#include <iostream>
#include <iomanip>

namespace oah_test
{
    struct Progress
    {
        private:
            std::size_t total;
            std::size_t width;
            std::size_t step;
            std::size_t last = 0;

        public:

            explicit Progress(std::size_t total, std::size_t width = 50) : total(total), width(width)
            {
                step = std::max<std::size_t>(1, total / 100);
            }
            
            void update(std::size_t current)
            {
                if (current == last || current % step != 0) return;
                last = current;

                double ratio = static_cast<double>(current) / static_cast<double>(total);
                std::size_t filled = static_cast<std::size_t>(ratio * width);

                std::cout << "\r[";
                for (std::size_t i = 0; i < width; ++i)
                    std::cout << (i < filled ? '=' : ' ');
                std::cout << "] "
                            << std::setw(3) << current << "/" << total << " " << static_cast<int>(ratio * 100) << "%";
                std::cout.flush();
            }

            void finish()
            {
                std::cout << "\r[";
                for (std::size_t i = 0; i < width; ++i)
                    std::cout << "=";
                std::cout << "] " << total << "/" << total << " 100%\n";
            }
    };
}