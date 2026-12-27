#ifndef CAFEMOI_TAG_H
#define CAFEMOI_TAG_H

#include "component.h"

enum e_tag
{
    e_player,
    e_unknown,
};

struct tag : component
{

    e_tag e_value;

    tag();

    explicit tag(e_tag value);

};

#endif