#ifndef CAFEMOI_MOVEMENT_SYSTEM_H
#define CAFEMOI_MOVEMENT_SYSTEM_H

#include <vector>
#include "entity_manager.h"
#include "components/position.h"

struct sprite;
struct tag;
struct speed;

class movement_system
{
public:

    movement_system();

    void process(
        const std::vector<entity>& entities,
        const std::vector<std::unique_ptr<speed>>& speeds,
        std::vector<std::unique_ptr<tag>>& tags,
        const std::vector<std::unique_ptr<sprite>>& sprites,
        const std::vector<std::unique_ptr<position>>& positions
    );

};

#endif
