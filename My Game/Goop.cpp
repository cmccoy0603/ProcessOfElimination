#include "Goop.h"
#include "RoomManager.h"

Goop::Goop(const Vector2& position) : CObject(eSprite::Goop, position) {

}

void Goop::createShape() {
    bodyId = b2CreateBody(worldId, &bodyDef);

    bodyDef = b2DefaultBodyDef();
    bodyDef.position = { m_vPos.x, m_vPos.y };
    bodyId = b2CreateBody(worldId, &bodyDef);

    b2Polygon wallBox = b2MakeBox(m_pRoomManager->getTileSize() / 2, m_pRoomManager->getTileSize() / 2);
    b2ShapeDef shapeDef = b2DefaultShapeDef();

    shapeDef.filter.categoryBits = collisionTypes::Sensor;
    shapeDef.filter.maskBits = collisionTypes::PlayerLayer;
    
    shapeDef.isSensor = true;

    b2CreatePolygonShape(bodyId, &shapeDef, &wallBox);
    
    shapeCreated = true;
}

void Goop::CollisionResponse(CObject*) {
    printf("stepped in goop\n");
}