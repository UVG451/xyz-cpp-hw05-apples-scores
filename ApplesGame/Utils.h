#pragma once

#include <algorithm>
#include <vector>

namespace ApplesGame
{
    namespace Utils
    {
        template <typename T, typename Compare>
        void sort(std::vector<T>& values, Compare compare)
        {
            std::sort(values.begin(), values.end(), compare);
        }
    }
}
