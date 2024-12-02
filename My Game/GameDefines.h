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
	NoSprite, Player, LogoSprite,Ball,Line,Rat,Snake_head,Snake_tail, Snake_body, Background_image, Main_menu_image, Victory_menu_image, GreenLine, BlueLine, RedLine, Tile, Smoke, Spark, Enemy_Roach, Enemy_Snake, Chest, Death_Image, Battery_Icon, Goop, HallwayTile, Fragment, ExplosiveBarrel, BlueShot,
  Size  //MUST BE LAST
}; //eSprite

enum class eSound {
	Shoot, Damage, Dash, 
	Clang, Grunt,
	Background_music,
	Size //MUST BE LAST
}; //eSound

enum class eGameObjects : UINT {
	Player, Projectile, HeadComp, BasicTurret, CooldownComp, Enemy1, Enemy2, MachineGunner, Rat_Boss, Scrap, Battery, Chest, Bigbattery,HealthUp,HealingPot, DamageUp, Goop, ExplosiveBarrel, RenewableBattery,  Size
};	//pass into objectmanager create() to specify which object to make

enum class projectileTypes : UINT {	//Projectile types, can be used to match with constructor
	Basic, Piercing, BigPiercing, Small, Blue, KindaBig, Size
};

enum eNumTypes {
	Enemy1, Enemy2, MachineGunner, Size
};

enum teams {
	SNAKE, PREY, NEUTRAL
};

enum collisionTypes {
	Enviornment =			0x00000002,
	FriendlyProjectiles =	0x00000004,
	EnemyProjectiles =		0x00000008,
	PlayerLayer =			0x00000016,
	Enemies =				0x00000032,
	Immune =				0x00000064,
	None =					0x00000128,
};

enum class GameState {
	Menu,
	GameOver,
	Playing,
	Paused,
	Victory,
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
