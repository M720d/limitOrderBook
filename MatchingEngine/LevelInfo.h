#pragma once

#include "Usings.h"


struct LevelInfo
{
    Price price;
    Quantity quantity;
};

using LevelInfos = std::vector<LevelInfo>;
/*
LevelInfos stores struct LevelInfo at levelInfos[0]
LevelInfos becomes a new datatype as seen above
Encapsulate the LevelInfos to represent the two sides of orderbook
*/
