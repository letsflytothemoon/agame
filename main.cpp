#include <iostream>
#include <cmath>
#include "sets.h"
#include "thread.h"
#include "geometry.h"
#include "model.h"
#include "drawbuffer.h"
#include "rendercalcs.h"

using namespace regions;
using namespace geometry;
using namespace sets;
using namespace render;


int main(int argc, char* argv[])
{
    const int pixelWidth = 1;
    const int pixelHeight = 2;

    const int screenWidth = 60;
    const int screenHeight = 20;

    DrawBuffer<236, 60, char, 1, 2> buffer;
    auto translate = [&buffer](const Point3& src) -> Point2 {
        return {
            (src.x / src.z + 1) * buffer.GetWidth() / 2 ,
            (src.y / src.z * buffer.GetPixelWidth() / buffer.GetPixelHeight() + 1) * buffer.GetHeight() / 2
        };
    };
    Cube cube;

    Position3 cameraPosition
    {
        { 0, 1, -6 },
        {
            {1, 0, 0},
            {0, 1, 0},
            {0, 0, 1}
        }
    };

    Position3 cubePosition
    {
        {0, 0, 0},
        {{5, 0, 0},
        {0, 5, 0},
        {0, 0, 5}}
    };

    cube.SetPosition(cameraPosition.Reverse().Put(cubePosition));

    std::vector<ExtendedFace> faces;
    faces.reserve(cube.Count());

    cube.ForEach(
        [&faces](const ModelFace& modelFace) {
            Position3 position
            {
                modelFace.a,
                {
                    modelFace.b - modelFace.a,
                    modelFace.c - modelFace.a,
                    (modelFace.b - modelFace.a).Mul(modelFace.c - modelFace.a)
                }
            };

            faces.push_back(
                ExtendedFace
                {
                    { modelFace.a, modelFace.b, modelFace.c },
                    position,
                    position.Reverse(),
                    modelFace.color,
                    { { {0, 0}, {1, 0}, {0, 1} } },
                    { }
                });
        });

    const int threadsCount = 3;

    std::vector<Thread> renderers(threadsCount);
    
    With(
        Range(0, threadsCount)
        .Select(
            [&faces, &renderers](int i)
            {
                return renderers[i].Run(
                    [
                        begin = faces.begin() + double(faces.size()) / threadsCount * i,
                        end = faces.begin() + double(faces.size()) / threadsCount * (i + 1)
                    ]() {
                    std::vector<std::vector<ExtendedFace>::iterator> visibledFaces;


                    return visibledFaces;
                });
            })
        .ToVector(),
        [&visibledFaces](const auto& clippingResults) {
            Linq(clippingResults)
                .Select([](const auto& r)->const std::vector<std::vector<ExtendedFace>::iterator>& { return *r; })
                .ForEach([&visibledFaces](const std::vector<std::vector<ExtendedFace>::iterator>& r) {
                    Linq(r).ForEach([&visibledFaces](std::vector<ExtendedFace>::iterator it) {
                        visibledFaces.push_back(it);
                    });
                }
            );
        }
    );

    std::vector<std::vector<ExtendedFace>::iterator> clippedFaces;
    int sz = 0;
    //Linq(clippingResults).ForEach([&sz](const Thread::Result<std::vector<std::vector<ExtendedFace>::iterator>>& clipResult) {sz += (*clipResult).size(); });
    clippedFaces.reserve(sz);
    
    Linq(renderers).ForEach([](Thread& thread) { thread.Wait(); });
    Linq(renderers).ForEach([](Thread& thread) { thread.Stop(); });
    Linq(renderers).ForEach([](Thread& thread) { thread.Join(); });

    return 0;
}