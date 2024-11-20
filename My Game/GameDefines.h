/// \file GameDefines.h
/// \brief Game specific defines.

#ifndef __L4RC_GAME_GAMEDEFINES_H__
#define __L4RC_GAME_GAMEDEFINES_H__

#include "Defines.h"

/// \brief Sprite enumerated type.
///
/// An enumerated type for the sprites, which will be cast to an unsigned
/// integer and used for the index of the corresponding texture in graphics
/// memory. `Size` must be last.

enum class eSprite: UINT{
  NoSprite,LogoSprite,Ball,Line,Rat,Snake_head,Snake_tail, Snake_body, Background_image, Main_menu_image, GreenLine, Tile, Smoke, Spark,
  Size  //MUST BE LAST
}; //eSprite



enum class eGameObjects : UINT {	//possibly not a good implementation, look into other ways of doing this
	Player, Projectile, HeadComp, BasicTurret, CooldownComp, Enemy1, Enemy2, MachineGunner, Scrap, Battery,  Size
};	//pass into objectmanager create() to specify which object to make

enum class projectileTypes : UINT {	//Projectile types, can be used to match with constructor
	Basic, Size
};

enum eNumTypes {
	Enemy1, Enemy2, MachineGunner, Size
};

enum teams {
	SNAKE, PREY, NEUTRAL
};

enum class GameState {
	Menu,
	Playing
};

enum hallwayType {
	VERTICAL,
	HORIZONTAL
};

enum roomTypes {
	START, NORMAL, LARGE, BOSS
};

enum roomEdges {
	TOP, LEFT, RIGHT, BOTTOM
};

#endif //__L4RC_GAME_GAMEDEFINES_H__
