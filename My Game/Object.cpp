/// \file Object.cpp
/// \brief Code for the game object class CObject.

#include "Object.h"
#include "ComponentIncludes.h"

CObject::CObject(eSprite t, const Vector2& pos) :
    LBaseObject(t, pos) {
	CreateBoundingShapes();
} //constructor


void CObject::draw() {
    m_pRenderer->Draw(this);
    m_pRenderer->DrawBoundingBox(eSprite::GreenLine, m_Aabb);
}

void CObject::move() {
    //Don't preform any code if you're dead
    if (isDead()) {
        return;
    }
	CreateBoundingShapes();
} //move

void CObject::CreateBoundingShapes() {
    float w, h; //sprite width and height
    m_pRenderer->GetSize(m_nSpriteIndex, w, h);
    w *= m_fXScale;
	h *= m_fYScale;


    //create bounding box
    const Vector2 tl = m_vPos + 0.5f * Vector2(-w, h); //top left corner
    const Vector2 br = m_vPos + 0.5f * Vector2(w, -h); //bottom right corner
    BoundingBox::CreateFromPoints(m_Aabb, tl, br);

    //create bounding sphere
    m_Sphere.Radius = std::max(w, h) / 2;
    m_Sphere.Center = (Vector3)m_vPos;
} //CreateBoundingShapes


void CObject::CollisionResponse(const BoundingBox& aabb, const Vector2& norm, CObject* pObj) {
    if (m_bDead) return; // dead, bail out

    if (pObj->m_shouldPush) {
        // Calculate the min and max points of the bounding boxes
        Vector2 A_min = Vector2(m_Aabb.Center.x - m_Aabb.Extents.x, m_Aabb.Center.y - m_Aabb.Extents.y);
        Vector2 A_max = Vector2(m_Aabb.Center.x + m_Aabb.Extents.x, m_Aabb.Center.y + m_Aabb.Extents.y);
        Vector2 B_min = Vector2(aabb.Center.x - aabb.Extents.x, aabb.Center.y - aabb.Extents.y);
        Vector2 B_max = Vector2(aabb.Center.x + aabb.Extents.x, aabb.Center.y + aabb.Extents.y);

        // Calculate the overlap on each axis
        float overlapX = std::min(A_max.x, B_max.x) - std::max(A_min.x, B_min.x);
        float overlapY = std::min(A_max.y, B_max.y) - std::max(A_min.y, B_min.y);

        // Calculate the overlap distance (d) as the minimum overlap
        float d = std::min(overlapX, overlapY);

        const Vector2 vOverlap = d * norm; // overlap in direction of this
        const bool bStatic = !pObj || pObj->m_bStatic; // whether other object is static

        if (!m_bStatic && !bStatic) // both objects are dynamic
            m_vPos += vOverlap / 2; // back off this object by half
        else if (!m_bStatic && bStatic) // only this object is dynamic
            m_vPos += vOverlap; // back off this object

    }
}

//The collision response but with a wall (instead of another object)
void CObject::CollisionResponse(const Vector2& norm, float d) {
    //Make sure its not dead :) Should already be done but whatever
    if (m_bDead) {
        return;
    }

    //Get the overlap vector
    const Vector2 vOverlap = d * norm;

    //Just kind of push it out of the way
    m_vPos += vOverlap;
        
} //CollisionResponse

void CObject::kill() {
    m_bDead = true;
}


void CObject::onDeath() {
    //Should be overriden by children
    kill();
}


//void CObject::drawBoundingSphere() {
//    // Assuming m_pRenderer is a pointer to your renderer and it has a method to draw a sphere
//    m_pRenderer->DrawSphere(m_Sphere.center, m_Sphere.radius, Color::Blue); // Replace Color::Blue with your color class
//}
