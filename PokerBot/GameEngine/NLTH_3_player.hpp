//
//  NLTH_3_player.hpp
//  PokerBot
//
//  Created by Avraam Chatzimichailidis on 25.09.20.
//

#ifndef NLTH_3_player_hpp
#define NLTH_3_player_hpp

#include <stdio.h>

class Game
{
public:
    
    //@brief: Check whether the current acting player is the chance node
    //@return: if the acting player is the chance player, "true" is returned
    bool isChanceNode() const;
private:
    int mCurrentPlayer;
};


#endif /* NLTH_3_player_hpp */
