#ifndef CAFEMOI_TAG_H
#define CAFEMOI_TAG_H

enum e_tag
{
    e_player,
    e_unknown,
};

struct tag
{

    e_tag e_value;

    tag();

    explicit tag(e_tag value);

};

#endif