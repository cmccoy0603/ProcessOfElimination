#include "PathSensor.h"
#include "RoomManager.h"

PathSensor::PathSensor(const Vector2& position, bool isVert) : CObject(eSprite::NoSprite, position) {
    this->isVert = isVert;
}

void PathSensor::createShape() {
    printf("Sensor created at %f %f\n", m_vPos.x, m_vPos.y);
    b2BodyDef sensorDef = b2DefaultBodyDef();
    sensorDef.position = { m_vPos.x, m_vPos.y };
    sensorDef.userData = this;
    sensorDef.type = b2_staticBody;

    bodyId = b2CreateBody(worldId, &sensorDef);

    float halfTile = m_pRoomManager->getTileSize() / 2;

    float dx = isVert ? halfTile : halfTile * 3;
    float dy = isVert ? halfTile * 3 : halfTile;

    b2Polygon wallBox = b2MakeBox(dx, dy);
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.isSensor = true;

    shapeDef.filter.categoryBits = collisionTypes::None;
    shapeDef.filter.maskBits = collisionTypes::PlayerLayer | collisionTypes::Immune;

    b2CreatePolygonShape(bodyId, &shapeDef, &wallBox);

    shapeCreated = true;
}

void PathSensor::CollisionResponse(CObject*) {
    printf("Path stepped on\n");
    Hallway* steppedHall = m_pRoomManager->getPath(m_vPos);
    //If its just the same hall don't do anything
    if (steppedHall == m_pRoomManager->activePath) {
        return;
    }
    //A player entered the box, so hurray
    if (m_pRoomManager->activePath != nullptr) {
        m_pRoomManager->activePath->DeActivatePath();
    }
    //Activate the new path
    steppedHall->ActivatePath();
    m_pRoomManager->activePath = steppedHall;
}