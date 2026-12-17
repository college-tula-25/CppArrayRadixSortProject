#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <ranges>

void ArrayRadixSort(std::vector<int>& array);

int main()
{
    srand(time(nullptr));

    std::vector<int> array;
    for (int i{}; i < 10; i++)
        array.push_back(rand() % 10000);
    std::ranges::for_each(array, [](auto item) { std::cout << item << " "; });
    std::cout << "\n";

    ArrayRadixSort(array);

    std::ranges::for_each(array, [](auto item) { std::cout << item << " "; });
    std::cout << "\n";
}

void ArrayRadixSort(std::vector<int>& array)
{
    std::array<std::vector<int>, 10> buffers;

    int maxValue = *std::max_element(array.begin(), array.end());

    for (int radix{ 1 }; maxValue / radix; radix *= 10)
    {
        for (int i{}; i < buffers.size(); i++)
            buffers[i].clear();
        //for (auto v : buffers)
        //    v.clear();
        //std::for_each(buffers.begin(), buffers.end(), 
        //    [](auto v) { v.clear(); });
        //std::ranges::for_each(buffers, [](auto v) { v.clear(); });

        //for (auto item : array)
        //{
        //    int digit = item / radix % 10;
        //    buffers[digit].push_back(item);
        //}

        std::ranges::for_each(array, [radix, &buffers](auto item) {
            int digit = item / radix % 10;
            buffers[digit].push_back(item);
            });

        array.clear();

        //for (auto v : buffers)
        //    for (auto item : v)
        //        array.push_back(item);

        std::ranges::for_each(buffers, [&array](auto v)
            {
                std::ranges::for_each(v, [&array](auto item)
                    {
                        array.push_back(item);
                    });
            });
    }
}
