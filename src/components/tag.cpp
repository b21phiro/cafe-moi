#include "components/tag.h"

tag::tag()
    : e_value(e_unknown)
{
}

tag::tag(const e_tag value)
    : e_value(value)
{
}
