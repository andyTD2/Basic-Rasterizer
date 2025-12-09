#include "helper.hpp"
#include <iostream>

ProgramOptions parseArgs(int argc, char** argv)
{
    ProgramOptions options;
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "-rotate" || arg == "--rotate")
            options.enableRotation = true;
        else if (arg.rfind("-rotate=", 0) == 0)
        {
            options.enableRotation = true;
            options.sceneRotation = std::stof(arg.substr(8));
        }
        else
            std::cout << "Unknown argument: " << arg << "\n";
    }
    return options;
}
