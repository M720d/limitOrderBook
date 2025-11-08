#pragma once

#include "LevelInfo.h"

class OrderbookLevelInfos
{
public:
    /*
    The constructor is invoked automatically when an object is created here - [:bids_{},asks_{}] are called member initializers
    The constructor takes two parameters here bids and asks provided by the object upon creation
    The constructor then takes the two given parameters and stores them inside the bids_ and asks_ which are private(hidden)
    */

    OrderbookLevelInfos(const LevelInfos &bids, const LevelInfos &asks) // constructor
        : bids_{bids}, asks_{asks}
    {
    }

    /*
        Getter functions provide read-only access to internal data
        by returning const references; outside code cannot modify bids_ or asks_ directly.
        The getter returns a reference (not a copy) to the internal data, so you read the real bids/asks currently stored inside your object—but you cannot change them.
        encapsulation at work

        If an object is declared const, it can only call member functions marked const.
        It cannot call non-const member functions.
    */

    // public api
    const LevelInfos &GetBids() const { return bids_; } // This means: "This method won't change anything." // see file codeSnippet->referenceAndConst.cpp for more informaiton
    const LevelInfos &GetAsks() const { return asks_; }

private:
    /*
    stores a copy of bids and asks passed by the constructor
    */
    LevelInfos bids_;
    LevelInfos asks_;
};
