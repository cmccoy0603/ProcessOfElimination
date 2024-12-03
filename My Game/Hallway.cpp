#include "Hallway.h"
#include "RoomManager.h"
#include "Renderer.h"
#include <queue>
#include <utility>

// Hash function for Vector2 to use in unordered_set
struct Vector2Hash {
	size_t operator()(const Vector2& v) const {
		return std::hash<int>()(v.x) ^ std::hash<int>()(v.y);
	}
} typedef Vector2Hash;

struct Node {
	Vector2 position;
	float cost; // Total cost f = g + h
	std::vector<Vector2> path; // Path to this node

	// Compare for priority queue (min-heap)
	bool operator>(const Node& other) const {
		return cost > other.cost;
	}
} typedef Node;


Hallway::Hallway() {

}

//Creates a path between two rooms and populates the m_chmap and size based off of that.
void Hallway::CreatePath(Vector2 posOne, Room* roomOne, Vector2 posTwo, Room* roomTwo) {
	float w, h;
	m_pRenderer->GetSize((UINT)eSprite::HallwayTile, w, h);

	m_fTileSize = std::fmax(w, h);

	midpoint = Vector2((posTwo.x + posOne.x) / 2, (posTwo.y + posOne.y) / 2);
	//Max distance from midpoint
	maxDistance = std::fmax(posOne.Distance(posOne, midpoint), posTwo.Distance(posTwo, midpoint));
	maxDistance += 2500;

	Vector2 startPos = GetCenter(posOne, roomOne->edgeMap[posOne]);
	Vector2 endPos = GetCenter(posTwo, roomTwo->edgeMap[posTwo]);

	Vector2 snappedStart = SnapToGrid(startPos);
	Vector2 snappedEnd = SnapToGrid(endPos);

	std::vector<Vector2> shortestPath = getShortestPath(startPos, endPos);
	printf("Path size %i\n", shortestPath.size());

	if (shortestPath.empty()) {
		return;
	}


	//Also add one more to the beginning and end (it gets a little wonky)
	LSpriteDesc2D startDesc;
	startDesc.m_nSpriteIndex = (UINT)eSprite::HallwayTile; //sprite index for tile

	//Change its position based off of the edge
	//We know what edge based off the direction to the startPos
	roomEdges edge;
	Vector2 closestTile;
	float xDiff;
	float yDiff;

	//Get the closest tile to the room start
	closestTile = shortestPath.at(0);

	xDiff = startPos.x - closestTile.x;
	yDiff = startPos.y - closestTile.y;

	//Either left or right
	if (std::fabs(xDiff) > std::fabs(yDiff)) {
		edge = xDiff < 0 ? roomEdges::LEFT : roomEdges::RIGHT;
	}
	else {
		edge = yDiff < 0 ? roomEdges::BOTTOM : roomEdges::TOP;
	}
	

	startDesc.m_vPos = GetCenter(closestTile, edge, false);

	hallwayTiles.push_back(startDesc);

	LSpriteDesc2D endDesc;
	endDesc.m_nSpriteIndex = (UINT)eSprite::HallwayTile; //sprite index for tile

	//Get the closest tile to the hallway end
	closestTile = shortestPath.at(shortestPath.size() - 1);
	xDiff = endPos.x - closestTile.x;
	yDiff = endPos.y - closestTile.y;

	//Either left or right
	if (std::fabs(xDiff) > std::fabs(yDiff)) {
		edge = xDiff < 0 ? roomEdges::LEFT : roomEdges::RIGHT;
	}
	else {
		edge = yDiff < 0 ? roomEdges::BOTTOM : roomEdges::TOP;
	}


	startDesc.m_vPos = GetCenter(closestTile, edge, false);

	hallwayTiles.push_back(endDesc);

	for (Vector2 pos : shortestPath) {
		//Get the start tile
		LSpriteDesc2D desc; //sprite descriptor for tile
		desc.m_nSpriteIndex = (UINT)eSprite::HallwayTile; //sprite index for tile

		//Change its position based off of the edge
		desc.m_vPos = pos;

		hallwayTiles.push_back(desc);
	}
}

//Gets the shortest path by using a BFS. Yeah
std::vector<Vector2> Hallway::getShortestPath(Vector2& start, Vector2& end) {
	/*
	printf("Start: (%f, %f), End: (%f, %f)\n", start.x, start.y, end.x, end.y);

	std::queue<std::pair<Vector2, std::vector<Vector2>>> queue;
	std::unordered_set<Vector2, Vector2Hash> visited;

	queue.push({ start, {start} });
	visited.insert(start);

	while (!queue.empty()) {
		auto [current, path] = queue.front();
		queue.pop();

		float distanceToEnd = current.Distance(current, end);

		if (distanceToEnd < 32) {
			printf("End reached\n");
			return path; // Return the path once the end is reached
		}

		//Get all neighbors directions
		for (const auto& dir : directions) {
			//Get the updated center position
			Vector2 neighbor = GetCenter(current, dir, false);

			//Ensure the neighbor is valid and not visited
			if (isValid(neighbor) && visited.find(neighbor) == visited.end()) {
				visited.insert(neighbor);
				auto newPath = path;
				newPath.push_back(neighbor);
				queue.push({ neighbor, newPath });
			}
		}
	}

	return {}; // Return an empty path if no path is found
	*/




	//Trying out Heuristic
	// Priority queue for A* (min-heap based on cost)
	std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openSet;

	// Set to track visited positions
	std::unordered_set<Vector2, Vector2Hash> visited;

	// Push the starting node into the queue
	openSet.push({ start, 0.0f, {start} });

	while (!openSet.empty()) {
		// Get the node with the lowest cost
		Node current = openSet.top();
		openSet.pop();

		// If we reached the goal, return the path
		if (current.position.Distance(current.position, end) <= (m_fTileSize / 2)) {
			return current.path;
		}

		// Mark the current position as visited
		if (visited.find(current.position) != visited.end()) {
			continue;
		}
		visited.insert(current.position);

		// Explore all neighbors
		for (const auto& dir : directions) {
			Vector2 neighbor = GetCenter(current.position, dir, false);
			//neighbor = SnapToGrid(neighbor); // Snap to grid

			if (!isValid(neighbor) || visited.find(neighbor) != visited.end()) {
				continue;
			}

			// Calculate costs and push to the queue
			float g = current.path.size() * m_fTileSize; // Path cost so far
			float h = EuclideanDistance(neighbor, end); // Heuristic
			float f = g + h;

			auto newPath = current.path;
			newPath.push_back(neighbor);
			openSet.push({ neighbor, f, newPath });
		}
	}

	// Return an empty path if no path is found
	printf("No path found\n");
	return {};
}

Vector2 Hallway::GetCenter(Vector2 original, roomEdges edge, bool isFirst) {
	Vector2 newPos = original;
	float offsetAmt = isFirst ? (m_pRoomManager->getTileSize() / 2) + (m_fTileSize / 2) : m_fTileSize;
	switch (edge) {
		case roomEdges::TOP:
			newPos.y += offsetAmt;
			break;
		case roomEdges::BOTTOM:
			newPos.y -= offsetAmt;
			break;
		case roomEdges::LEFT:
			newPos.x -= offsetAmt;
			break;
		case roomEdges::RIGHT:
			newPos.x += offsetAmt;
			break;
	}
	return newPos;
}

bool Hallway::isValid(Vector2& pos) {
	if (std::fabs(pos.Distance(pos, midpoint)) > maxDistance) {
		//printf("Out of range\n");
		return false;
	}
	BoundingBox aabb;
	aabb.Center.x = pos.x;
	aabb.Center.y = pos.y;
	//Make the extents just a little smaller, so it can squeeze between rooms easier
	aabb.Extents = Vector3(((m_fTileSize / 2)) - 8, (m_fTileSize / 2) - 8, 0);

	for (Room* room : m_pRoomManager->GetAllRooms()) {
		//Make sure the tile doesn't intersect
		if (room->GetDirectXBounds().Intersects(aabb)) {
			//printf("Intersected Something\n");
			return false;
		}
	}

	return true;
}

//Helper function for Euclidean distance
float Hallway::EuclideanDistance(const Vector2& a, const Vector2& b) {
	return a.Distance(a,b);
}

Vector2 Hallway::SnapToGrid(const Vector2& pos) {
	return Vector2(
		std::round(pos.x / m_fTileSize) * m_fTileSize,
		std::round(pos.y / m_fTileSize) * m_fTileSize
	);
}

void Hallway::Draw() {
	for (const auto &sprite : hallwayTiles) {
		m_pRenderer->Draw(&sprite);
	}
}