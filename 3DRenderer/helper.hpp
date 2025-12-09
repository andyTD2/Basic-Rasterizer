#pragma once
#include <string>

struct ProgramOptions {
    bool enableRotation = true;
    float sceneRotation = 0.01f;
};

ProgramOptions parseArgs(int argc, char** argv);