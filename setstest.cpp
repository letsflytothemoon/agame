#include <iostream>
#include <vector>
#include <functional>
#include <mutex>
#include "testclasses.h"
#include "utilz.h"
#include "sets.h"
#include "thread.h"
using namespace sets;

std::mutex mutex;

int main(int argc, char* argv[])
{
    auto print = [](const auto& e) { std::cout << e << std::endl; };

    std::vector<Thread> threads(5);
    auto as = Range(1, 5).ToVector<int>();

    std::vector<A> resultsA;

    With(
        Set(as)
        .Slice(threads.size())
        .Select(
            [&threads](auto piece) {
                static int threadNum = 0;

                return threads[threadNum++].Run(
                    [piece, threadNum = threadNum]() {
                        std::lock_guard<std::mutex> lg{ mutex };
                        std::cout << "thread " << threadNum << " got " << piece.Count() << " nums: ";
                        piece.ForEach([](int i) { std::cout << i << " "; });
                        std::cout << std::endl;
                        return piece.Select([threadNum](int i) { return i + 100 * threadNum; }).template ToVector<A>();
                    }
                );
            }
        ).ToVector<Thread::Result<std::vector<A>>>(),
        [&resultsA](auto&& results) {
            Set(results).ForEach(
                [&resultsA](auto&& resultsPiece) {
                    Set(*resultsPiece).ForEach(
                        [&resultsA](auto&& a) {
                            resultsA.push_back(std::move(a));
                        }
                    );
                }
            );
        }
    );

    Set(threads).ForEach([](Thread& thread) { thread.Stop(); });
    Set(threads).ForEach([](Thread& thread) { thread.Join(); });

    std::cout << "//------------------------" << std::endl;
    Set(resultsA).ForEach(print);
    std::cout << "//------------------------" << std::endl;
    resultsA.clear();
    std::cout << "//------------------------" << std::endl;
    return 0;
} 
