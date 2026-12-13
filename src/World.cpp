#include "World.h"
#include "pugixml.hpp"

World::World()
{
}

World World::FromFile(const std::filesystem::path& file)
{
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(file.c_str());
    if (!result)
    {
        throw std::runtime_error("[ World::FromFile ]\nFile: \"" + file.string() + "\""
            + "\nReason: " + result.description()
            + "\n");
    }



    return World();
}
