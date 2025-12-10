#include "minirt/minirt.h"
#include <omp.h>
#include <cmath>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace minirt;
using namespace std;

void initScene(Scene &scene) {
    Color red {1, 0.2, 0.2};
    Color blue {0.2, 0.2, 1};
    Color green {0.2, 1, 0.2};
    Color white {0.8, 0.8, 0.8};
    Color yellow {1, 1, 0.2};

    Material metallicRed {red, white, 50};
    Material mirrorBlack {Color {0.0}, Color {0.9}, 1000};
    Material matteWhite {Color {0.7}, Color {0.3}, 1};
    Material greenishRed {red, 0.5, 0.5};

    Material transparentGreen {red, 0.8, 0.2};
    transparentGreen.makeTransparent(1.0, 1.03);
    Material transparentBlue {blue, 0.4, 0.6};
    transparentBlue.makeTransparent(0.9, 0.7);

    scene.addSphere(Sphere {{0, -2, 7}, 1, transparentBlue});
    scene.addSphere(Sphere {{-3, 2, 11}, 2, metallicRed});
    scene.addSphere(Sphere {{0, 2, 8}, 1, mirrorBlack});
    scene.addSphere(Sphere {{1.5, -0.5, 7}, 1, transparentGreen});
    scene.addSphere(Sphere {{-2, -1, 20}, 0.7, metallicRed});
    scene.addSphere(Sphere {{2.2, 0.5, 9}, 1.2, matteWhite});
    scene.addSphere(Sphere {{4, -1, 10}, 0.7, metallicRed});

    scene.addLight(PointLight {{-15, 0, -15}, white});
    scene.addLight(PointLight {{-20, 0, -20},});
   //scene.addLight(PointLight {{0, -10, 6}, green});

    scene.setBackground({0.05, 0.05, 0.08});
    scene.setAmbient({0.1, 0.1, 0.1});
    scene.setRecursionLimit(20);

    scene.setCamera(Camera {{0, 0, -30}, {0, 0, 0}});
}

int main(int argc, char **argv) {
    int viewPlaneResolutionX = (argc > 1 ? std::stoi(argv[1]) : 1000);
    int viewPlaneResolutionY = (argc > 2 ? std::stoi(argv[2]) : 1000);
    int numOfSamples = (argc > 3 ? std::stoi(argv[3]) : 3);    
    std::string sceneFile = (argc > 4 ? argv[4] : "");

    Scene scene;
    if (sceneFile.empty()) {
        initScene(scene);
    } else {
        scene.loadFromFile(sceneFile);
    }

    const double backgroundSizeX = 4;
    const double backgroundSizeY = 4;
    const double backgroundDistance = 15;

    const double viewPlaneDistance = 5;
    const double viewPlaneSizeX = backgroundSizeX * viewPlaneDistance / backgroundDistance;
    const double viewPlaneSizeY = backgroundSizeY * viewPlaneDistance / backgroundDistance;

    ViewPlane viewPlane {viewPlaneResolutionX, viewPlaneResolutionY,
                         viewPlaneSizeX, viewPlaneSizeY, viewPlaneDistance};

    
    Image image(viewPlaneResolutionX, viewPlaneResolutionY); // computed image
    omp_set_num_threads(12);
    vector<double> time(10);

    for (int i = 0; i < 10; i++)
    {
        double start_time = omp_get_wtime();
#pragma omp parallel for collapse(2) schedule(static)
        for (int x = 0; x < viewPlaneResolutionX; x++)
            for (int y = 0; y < viewPlaneResolutionY; y++) {
                const auto color = viewPlane.computePixel(scene, x, y, numOfSamples);
                image.set(x, y, color);
            }
        double end_time = omp_get_wtime();
        time[i] = end_time - start_time;
       
    }
    
    cout <<*min_element(time.begin(), time.end());
    image.saveJPEG("raytracing.jpg");

    return 0;
}
