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
	Splat, Splat_fragment, Glass_fragment, Liquid_fragment, Frog, RadFrog, Mucus, TeleportTile, HealthPotion, Bird, Feather, Tube, Destroyed_tube, 
	Shop, Rocket, Cage, Dog, Playerbarsheet, Playerhealthbarsheet, Playerenergybarsheet, Batterybarsheet, Playerbatterybarsheet, Page1, Page2, Page3, Page4, Page5, Pausemenu, EnergyPotion,
	Size  //MUST BE LAST
}; //eSprite

enum class eSound {
	Shoot, Damage, Dash, 
	Clang, Grunt,
	Background_music, Redshift, Blueshift, Necromancer,
	Burst, Explosion,
	RoomClear, Block, Crash,
	DogBark0, DogBark1, DogBark2,
	DogGroan, DogGrowl, DogWhine,
	Door_close,
	Size //MUST BE LAST
}; //eSound

enum class eGameObjects : UINT {
	Player, Projectile, HeadComp, BasicTurret, CooldownComp, SnakeEnemy, SniperEnemy, MachineGunner, Rat_Boss, Scrap, Battery, Chest, Bigbattery,HealthUp,HealingPot, DamageUp, Goop, ExplosiveBarrel, RenewableBattery,SpeedUp,
	Roach, Rat, BossTeleporter, FloorTeleporter, Bird, RadFrog, TubeBoss, Shop, Dog, EnergyPotion, FireRateUp, Cage,
	Shotgun, Sniper, PelletGun, BurstRifle, BetterRifle, MachineGun, RocketLauncher, Rifle, FullHeal,
	Size
};	//pass into objectmanager create() to specify which object to make

enum class projectileTypes : UINT {	//Projectile types, can be used to match with constructor
	Basic, Piercing, BigPiercing, Small, Blue, KindaBig, Green, Feather, TubeRadial, Big, KindaBigNonPiercing, Rocket, Size
};

enum eNumTypes {
	SnakeEnemy, SniperEnemy, MachineGunner, Size
};

enum teams {
	SNAKE, PREY, NEUTRAL
};

enum collisionTypes {
	Environment =			0x0001,
	FriendlyProjectiles =	0x0002,
	EnemyProjectiles =		0x0004,
	PlayerLayer =			0x0008,
	Enemies =				0x0010,
	Immune =				0x0020,
	Sensor =				0x0040,
	ActivePath =			0x0080,
	InactivePath =			0x0100
};

enum class GameState {
	Menu,
	GameOver,
	Playing,
	Paused,
	Victory,
	Tutorial,
	Credits,
};

enum hallwayType {
	VERTICAL,
	HORIZONTAL
};

enum roomTypes {
	START, NORMAL, LARGE, BOSS, BOSS_ROOM
};

enum roomEdges {
	TOP, LEFT, RIGHT, BOTTOM
};

enum difficultyLevel {
	EASY, REGULAR, HARD, BOSSDIFFICULTY
};

#endif //__L4RC_GAME_GAMEDEFINES_H__
