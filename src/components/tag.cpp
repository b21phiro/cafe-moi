#include "components/tag.h"

tag::tag()
    : e_value(e_unknown)
{
    e_type = c_tag;
}

tag::tag(const e_tag value)
    : e_value(value)
{
    e_type = c_tag;
}
