/// \file Player.h
/// \brief Interface for the game object class CObject.

#pragma once

#include <list>

#include "Object.h"
#include "Segment.h"
#include "Rifle.h"

using namespace std;

/// \brief The game object. 
///
/// Player is the abstract representation of an object.

class Player :
    public Segment
{
    friend class CObjectManager;

private:
    float speed = 500.0;    // movement speed
    float rotationSpeed = 5.0;    // speed that the head rotates when aiming

    float maxHealth = 500.0;
    float currentHealth = 100.0;

    list<Segment*> segmentList; // list of all segments except the head

    Segment* tail; // the current last segment

    bool mouseMoving = true;   // true while moving using the mouse, false while moving using keyboard controls
    Vector2 lastMousePos;   // used for checking if the mouse moved recently

public:
    Player(const Vector2& pos); ///< Constructor.

    void draw();
    void move(); 
    void addSegment();
    void addSegment(Segment*);
    void CollisionResponse(const BoundingBox&, const Vector2&, CObject*);

    Rifle* rifle;

    void takeDamage(int);
    void death();

    bool replaceSegment(Segment*);  ///<Replaces first empty segment

    Segment* getNearestSegment(Vector2 pos); ///< Returns a pointer to the segment closest to the given position, useful for enemy targeting
}; //Player