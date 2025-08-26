#include <iostream>
#include <vector>

int main(int argc, char* argv[])
{
    std::vector<int> ints;

    for (int i = 1; i < 36; ++i)
        ints.push_back(i);

    int threadCount = 15;

    double step = double(ints.size() + 1) / threadCount;

    for (int i = 0; i < threadCount; ++i)
    {
        int begin = int(step * i);
        int end = int(step * (i + 1));
        int count = end - begin;
        std::cout << "\t" << begin << "\t" << end << "\t" << count << std::endl;
    }

    return 0;
}