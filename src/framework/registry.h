#pragma once
#include "binders.h"
#include <string>
#include <unordered_map>

#include "../solution.h"

using Registry = std::unordered_map<std::string, Handler>;

inline void registerAll(Registry &R)
{

R["countConsistentStrings"] = make2(&Solution::countConsistentStrings);

}
