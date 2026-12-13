#ifndef CAFEMOI_WORLD_H
#define CAFEMOI_WORLD_H
#include <filesystem>

class World
{

public:

    World();

    static World FromFile(const std::filesystem::path& file);

};

#endif