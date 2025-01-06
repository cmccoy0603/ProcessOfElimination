#include "Hallway.h"
#include "RoomManager.h"
#include "Renderer.h"
#include <queue>
#include <utility>
#include "box2d/box2d.h"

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
	hallwayStart = posOne;
	hallwayEnd = posTwo;

	float w, h;
	m_pRenderer->GetSize((UINT)eSprite::HallwayTile, w, h);

	m_fTileSize = std::fmax(w, h);

	midpoint = Vector2((posTwo.x + posOne.x) / 2, (posTwo.y + posOne.y) / 2);
	//Max distance from midpoint
	maxDistance = std::fmax(posOne.Distance(posOne, midpoint), posTwo.Distance(posTwo, midpoint));
	maxDistance += 5000;

	Vector2 startPos = SnapToGrid(GetCenter(posOne, roomOne->edgeMap[posOne]));
	Vector2 endPos = SnapToGrid(GetCenter(posTwo, roomTwo->edgeMap[posTwo]));

	std::vector<Vector2> shortestPath = getShortestPath(startPos, endPos);

	if (shortestPath.empty()) {
		return;
	}

	//Change its position based off of the edge
	//We know what edge based off the direction to the startPos
	Vector2 closestTile;

	//Also add one more to the beginning and end (it gets a little wonky)
	LSpriteDesc2D startDesc;
	startDesc.m_nSpriteIndex = (UINT)eSprite::HallwayTile; //sprite index for tile

	//Get the closest tile to the room start
	closestTile = shortestPath.at(0);

	float yOff = startPos.y - closestTile.y;
	float xOff = startPos.x - closestTile.x;
	float tileDistance = closestTile.Distance(closestTile, startPos);

	roomEdges doorEdge = roomOne->edgeMap[posOne];
	if (doorEdge == roomEdges::LEFT) {
		doorEdge = roomEdges::RIGHT;
	}
	else if (doorEdge == roomEdges::RIGHT) {
		doorEdge = roomEdges::LEFT;
	}

	if (doorEdge == roomEdges::TOP) {
		doorEdge = roomEdges::BOTTOM;
	}
	else if (doorEdge == roomEdges::BOTTOM) {
		doorEdge = roomEdges::TOP;
	}

	roomEdges extraEdge;
	bool shouldAdd = false;

	if (doorEdge == roomEdges::LEFT || doorEdge == roomEdges::RIGHT) {
		//Its above the startPos
		if (yOff < 0 && tileDistance > 32) {
			shouldAdd = true;
			extraEdge = roomEdges::BOTTOM;
		}
		//Its below the startPos
		else if (yOff > 0 && tileDistance > 32) {
			shouldAdd = true;
			extraEdge = roomEdges::TOP;
		}
	}

	if (doorEdge == roomEdges::TOP || doorEdge == roomEdges::BOTTOM) {
		//Its right the startPos
		if (xOff < 0 && tileDistance > 32) {
			shouldAdd = true;
			extraEdge = roomEdges::LEFT;
		}
		//Its left the startPos
		else if (xOff > 0 && tileDistance > 32) {
			shouldAdd = true;
			extraEdge = roomEdges::RIGHT;
		}
	}


	if (shouldAdd) {
		LSpriteDesc2D extra;
		extra.m_nSpriteIndex = (UINT)eSprite::HallwayTile; //sprite index for tile
		extra.m_vPos = GetCenter(closestTile, extraEdge, false);
		extra.m_f4Tint = XMFLOAT4(.5f, .5f, .5f, 1.0);

		hallwayTiles.push_back(extra);
		closestTile = extra.m_vPos;
	}

	startDesc.m_vPos = GetCenter(closestTile, doorEdge, false);
	startDesc.m_f4Tint = XMFLOAT4(.5f, .5f, .5f, 1.0);

	hallwayTiles.push_back(startDesc);

	for (Vector2 pos : shortestPath) {
		//Get the start tile
		LSpriteDesc2D desc; //sprite descriptor for tile
		desc.m_nSpriteIndex = (UINT)eSprite::HallwayTile; //sprite index for tile

		//Change its position based off of the edge
		desc.m_vPos = pos;
		desc.m_f4Tint = XMFLOAT4(.5f, .5f, .5f, 1.0);

		hallwayTiles.push_back(desc);
	}

	LSpriteDesc2D endDesc;
	endDesc.m_nSpriteIndex = (UINT)eSprite::HallwayTile; //sprite index for tile

	//Get the closest tile to the hallway end
	closestTile = shortestPath.at(shortestPath.size() - 1);

	yOff = endPos.y - closestTile.y;
	xOff = endPos.x - closestTile.x;
	tileDistance = closestTile.Distance(closestTile, endPos);

	doorEdge = roomTwo->edgeMap[posTwo];
	if (doorEdge == roomEdges::LEFT) {
		doorEdge = roomEdges::RIGHT;
	}
	else if (doorEdge == roomEdges::RIGHT) {
		doorEdge = roomEdges::LEFT;
	}

	if (doorEdge == roomEdges::TOP) {
		doorEdge = roomEdges::BOTTOM;
	}
	else if (doorEdge == roomEdges::BOTTOM) {
		doorEdge = roomEdges::TOP;
	}

	extraEdge;
	shouldAdd = false;

	if (doorEdge == roomEdges::LEFT || doorEdge == roomEdges::RIGHT) {
		//Its above the startPos
		if (yOff < 0 && tileDistance > 32) {
			shouldAdd = true;
			extraEdge = roomEdges::BOTTOM;
		}
		//Its below the startPos
		else if (yOff > 0 && tileDistance > 32) {
			shouldAdd = true;
			extraEdge = roomEdges::TOP;
		}
	}

	if (doorEdge == roomEdges::TOP || doorEdge == roomEdges::BOTTOM) {
		//Its right the startPos
		if (xOff < 0 && tileDistance > 32) {
			shouldAdd = true;
			extraEdge = roomEdges::LEFT;
		}
		//Its left the startPos
		else if (xOff > 0 && tileDistance > 32) {
			shouldAdd = true;
			extraEdge = roomEdges::RIGHT;
		}
	}


	if (shouldAdd) {
		LSpriteDesc2D extra;
		extra.m_nSpriteIndex = (UINT)eSprite::HallwayTile; //sprite index for tile
		extra.m_vPos = GetCenter(closestTile, extraEdge, false);
		extra.m_f4Tint = XMFLOAT4(.5f, .5f, .5f, 1.0);

		hallwayTiles.push_back(extra);
		closestTile = extra.m_vPos;
	}

	endDesc.m_vPos = GetCenter(closestTile, doorEdge, false);
	endDesc.m_f4Tint = XMFLOAT4(.5f, .5f, .5f, 1.0);

	hallwayTiles.push_back(endDesc);

	float halfWidth = m_fTileSize / 2;

	LSpriteDesc2D curr;
	LSpriteDesc2D next;
	LSpriteDesc2D prev;

	//Some variables to extend line segments
	b2Vec2 activeLineOneStart, activeLineOneEnd;
	b2Vec2 activeLineTwoStart, activeLineTwoEnd;
	bool hasActiveSegment = false;

	//Loop through all the hallway tiles placed
	for (int i = 1; i < hallwayTiles.size() - 1; i++) {
		prev = hallwayTiles.at(i - 1);
		curr = hallwayTiles.at(i);
		next = hallwayTiles.at(i + 1);

		//See what is going on
		bool isHorizontal = (prev.m_vPos.y == curr.m_vPos.y && curr.m_vPos.y == next.m_vPos.y);	//<All the same y's
		bool isVertical = (prev.m_vPos.x == curr.m_vPos.x && curr.m_vPos.x == next.m_vPos.x);	//<All the same x's

		//Create the line segment if the direction changes
		if ((!isHorizontal && !isVertical)) {
			//Finalize the active segment
			if (hasActiveSegment) {
				b2BodyDef segmentDef = b2DefaultBodyDef();
				b2BodyId segmentId = b2CreateBody(worldId, &segmentDef);

				b2ShapeDef segmentShape = b2DefaultShapeDef();
				segmentShape.filter.categoryBits = collisionTypes::InactivePath;

				//Create the first line segment
				b2Segment segmentLineOne = { activeLineOneStart, activeLineOneEnd };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineOne));

				//Create the second line segment
				b2Segment segmentLineTwo = { activeLineTwoStart, activeLineTwoEnd };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineTwo));

				//Reset
				hasActiveSegment = false;
			}
		}

		//Otherwise continue
		if (isHorizontal || isVertical) {
			//Which direction is the prev node and next node anyway
			int dx = curr.m_vPos.x - prev.m_vPos.x > 0 ? -1 : 1;
			int dy = curr.m_vPos.y - prev.m_vPos.y > 0 ? -1 : 1;

			if (!hasActiveSegment) {
				//Start new segments
				hasActiveSegment = true;

				//The start points depend on the direction and on what the prev node is
				if (isHorizontal) {
					//Set start points
					activeLineOneStart = { curr.m_vPos.x + (dx * halfWidth), curr.m_vPos.y + halfWidth };
					activeLineTwoStart = { curr.m_vPos.x + (dx * halfWidth), curr.m_vPos.y - halfWidth };
				}

				if (isVertical) {
					activeLineOneStart = { curr.m_vPos.x - halfWidth, curr.m_vPos.y + (dy * halfWidth) };
					activeLineTwoStart = { curr.m_vPos.x + halfWidth, curr.m_vPos.y + (dy * halfWidth) };
				}
			}

			//Update end points depending on if its vertical or horizontal (and depending on dx and dy
			if (isHorizontal) {
				activeLineOneEnd = { curr.m_vPos.x + (-dx * halfWidth), curr.m_vPos.y + halfWidth };
				activeLineTwoEnd = { curr.m_vPos.x + (-dx * halfWidth), curr.m_vPos.y - halfWidth };
			}
			else if (isVertical) {
				activeLineOneEnd = { curr.m_vPos.x - halfWidth, curr.m_vPos.y + (-dy * halfWidth) };
				activeLineTwoEnd = { curr.m_vPos.x + halfWidth, curr.m_vPos.y + (-dy * halfWidth) };
			}
		}
		else {
			//Handle corners
			//Top-left corner
			if (((curr.m_vPos.x < prev.m_vPos.x) && (curr.m_vPos.y > next.m_vPos.y)) || ((curr.m_vPos.x < next.m_vPos.x) && (curr.m_vPos.y > prev.m_vPos.y))) {
				//Make the segment along the top and the left side
				b2BodyDef segmentDef = b2DefaultBodyDef();
				b2BodyId segmentId = b2CreateBody(worldId, &segmentDef);

				b2ShapeDef segmentShape = b2DefaultShapeDef();
				segmentShape.filter.categoryBits = collisionTypes::InactivePath;

				//Create the top line segment
				b2Segment segmentLineOne = { {curr.m_vPos.x - halfWidth, curr.m_vPos.y + halfWidth}, {curr.m_vPos.x + halfWidth, curr.m_vPos.y + halfWidth} };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineOne));

				//Create the left line segment
				b2Segment segmentLineTwo = { {curr.m_vPos.x - halfWidth, curr.m_vPos.y - halfWidth}, {curr.m_vPos.x - halfWidth, curr.m_vPos.y + halfWidth} };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineTwo));
			}
			//Top-right corner
			if (((curr.m_vPos.x > prev.m_vPos.x) && (curr.m_vPos.y > next.m_vPos.y)) || ((curr.m_vPos.x > next.m_vPos.x) && (curr.m_vPos.y > prev.m_vPos.y))) {
				//Make the segment along the top and the right side
				b2BodyDef segmentDef = b2DefaultBodyDef();
				b2BodyId segmentId = b2CreateBody(worldId, &segmentDef);

				b2ShapeDef segmentShape = b2DefaultShapeDef();
				segmentShape.filter.categoryBits = collisionTypes::InactivePath;

				//Create the top line segment
				b2Segment segmentLineOne = { {curr.m_vPos.x - halfWidth, curr.m_vPos.y + halfWidth}, {curr.m_vPos.x + halfWidth, curr.m_vPos.y + halfWidth} };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineOne));

				//Create the right line segment
				b2Segment segmentLineTwo = { {curr.m_vPos.x + halfWidth, curr.m_vPos.y - halfWidth}, {curr.m_vPos.x + halfWidth, curr.m_vPos.y + halfWidth} };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineTwo));
			}

			//Bottom-left corner
			if (((curr.m_vPos.x < prev.m_vPos.x) && (curr.m_vPos.y < next.m_vPos.y)) || ((curr.m_vPos.x < next.m_vPos.x) && (curr.m_vPos.y < prev.m_vPos.y))) {
				//Make the segment along the bottom and the left side
				b2BodyDef segmentDef = b2DefaultBodyDef();
				b2BodyId segmentId = b2CreateBody(worldId, &segmentDef);

				b2ShapeDef segmentShape = b2DefaultShapeDef();
				segmentShape.filter.categoryBits = collisionTypes::InactivePath;

				//Create the bottom line segment
				b2Segment segmentLineOne = { {curr.m_vPos.x - halfWidth, curr.m_vPos.y - halfWidth}, {curr.m_vPos.x + halfWidth, curr.m_vPos.y - halfWidth} };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineOne));

				//Create the left line segment
				b2Segment segmentLineTwo = { {curr.m_vPos.x - halfWidth, curr.m_vPos.y - halfWidth}, {curr.m_vPos.x - halfWidth, curr.m_vPos.y + halfWidth} };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineTwo));
			}

			//Bottom-right corner
			if (((curr.m_vPos.x > prev.m_vPos.x) && (curr.m_vPos.y < next.m_vPos.y)) || ((curr.m_vPos.x > next.m_vPos.x) && (curr.m_vPos.y < prev.m_vPos.y))) {
				//Make the segment along the bottom and the right side
				b2BodyDef segmentDef = b2DefaultBodyDef();
				b2BodyId segmentId = b2CreateBody(worldId, &segmentDef);

				b2ShapeDef segmentShape = b2DefaultShapeDef();
				segmentShape.filter.categoryBits = collisionTypes::InactivePath;

				//Create the bottom line segment
				b2Segment segmentLineOne = { {curr.m_vPos.x - halfWidth, curr.m_vPos.y - halfWidth}, {curr.m_vPos.x + halfWidth, curr.m_vPos.y - halfWidth} };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineOne));

				//Create the right line segment
				b2Segment segmentLineTwo = { {curr.m_vPos.x + halfWidth, curr.m_vPos.y - halfWidth}, {curr.m_vPos.x + halfWidth, curr.m_vPos.y + halfWidth} };
				hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineTwo));
			}
		}
	}

	//Finalize the final segment if it wasn't
	if (hasActiveSegment) {
		b2BodyDef segmentDef = b2DefaultBodyDef();
		b2BodyId segmentId = b2CreateBody(worldId, &segmentDef);

		b2ShapeDef segmentShape = b2DefaultShapeDef();
		segmentShape.filter.categoryBits = collisionTypes::InactivePath;

		//Create the first line segment
		b2Segment segmentLineOne = { activeLineOneStart, activeLineOneEnd };
		hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineOne));

		//Create the second line segment
		b2Segment segmentLineTwo = { activeLineTwoStart, activeLineTwoEnd };
		hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineTwo));
	}

	//We also have to make more line segments to prevent the player from leaving the bounds. So... yeah...These need to be done oddly
	//Get the first and lest segment and get their edges (based off if the edge is left, right, top, or bottom
	LSpriteDesc2D firstSeg = getTileClosestTo(hallwayStart);
	LSpriteDesc2D lastSeg = getTileClosestTo(hallwayEnd);

	firstSeg.m_f4Tint = XMFLOAT4(5.0f, 5.0f, 5.0f, 1.0);;
	lastSeg.m_f4Tint = XMFLOAT4(5.0f, 5.0f, 5.0f, 1.0);;

	//Then get the edges of the doorway (based on the same)
	roomEdges startEdge = roomOne->edgeMap[hallwayStart];
	roomEdges endEdge = roomTwo->edgeMap[hallwayEnd];

	float adjustedHalfWidth = m_pRoomManager->getTileSize() / 2;

	//Get the positions that we can change
	Vector2 firstPosOne;
	Vector2 firstPosTwo;
	Vector2 lastPosOne;
	Vector2 lastPosTwo;

	//Also get the positions for the tiles
	Vector2 firstEdgeFirst;
	Vector2 secondEdgeFirst;
	Vector2 firstEdgeEnd;
	Vector2 secondEdgeEnd;

	float t = m_pRoomManager->getTileSize();

	//Handle the first segment
	if (startEdge == roomEdges::TOP || startEdge == roomEdges::BOTTOM) {
		float yDelta = startEdge == roomEdges::TOP ? adjustedHalfWidth : -adjustedHalfWidth;
		firstPosOne = Vector2(hallwayStart.x - (adjustedHalfWidth * 3), hallwayStart.y + yDelta);
		firstPosTwo = Vector2(hallwayStart.x + (adjustedHalfWidth * 3), hallwayStart.y + yDelta);

		//The left edge
		firstEdgeFirst = Vector2(firstSeg.m_vPos.x - halfWidth, firstPosOne.y);
		//The right edge
		secondEdgeFirst = Vector2(firstSeg.m_vPos.x + halfWidth, firstPosTwo.y);
	}
	else {
		float xDelta = startEdge == LEFT ? -adjustedHalfWidth : adjustedHalfWidth;
		//The edges of the door way (calculated properly)
		firstPosOne = Vector2(hallwayStart.x + xDelta, hallwayStart.y - (adjustedHalfWidth * 3));
		firstPosTwo = Vector2(hallwayStart.x + xDelta, hallwayStart.y + (adjustedHalfWidth * 3));

		//Something that isn't working for some reason
		//The bottom edge
		firstEdgeFirst = Vector2(firstPosOne.x, firstSeg.m_vPos.y - halfWidth);
		//The top edge
		secondEdgeFirst = Vector2(firstPosTwo.x, firstSeg.m_vPos.y + halfWidth);
	}

	//Handle the second segment
	if (endEdge == roomEdges::TOP || endEdge == roomEdges::BOTTOM) {
		float yDelta = endEdge == roomEdges::TOP ? adjustedHalfWidth : -adjustedHalfWidth;
		lastPosOne = Vector2(hallwayEnd.x - (adjustedHalfWidth * 3), hallwayEnd.y + yDelta);
		lastPosTwo = Vector2(hallwayEnd.x + (adjustedHalfWidth * 3), hallwayEnd.y + yDelta);

		//The left edge
		firstEdgeEnd = Vector2(lastSeg.m_vPos.x - halfWidth, lastPosOne.y);
		//The firght edge
		secondEdgeEnd = Vector2(lastSeg.m_vPos.x + halfWidth, lastPosTwo.y);
	}
	else {
		float xDelta = endEdge == LEFT ? -adjustedHalfWidth : adjustedHalfWidth;
		lastPosOne = Vector2(hallwayEnd.x + xDelta, hallwayEnd.y - (adjustedHalfWidth * 3));
		lastPosTwo = Vector2(hallwayEnd.x + xDelta, hallwayEnd.y + (adjustedHalfWidth * 3));

		//The bottom edge
		firstEdgeEnd = Vector2(lastPosOne.x, lastSeg.m_vPos.y - halfWidth);
		//The top edge
		secondEdgeEnd = Vector2(lastPosTwo.x, lastSeg.m_vPos.y + halfWidth);
	}
	
	//Then make a segment to fill that up
	b2BodyDef segmentDef = b2DefaultBodyDef();
	b2BodyId segmentId = b2CreateBody(worldId, &segmentDef);

	b2ShapeDef segmentShape = b2DefaultShapeDef();
	segmentShape.filter.categoryBits = collisionTypes::InactivePath;

	b2Segment segmentLineOne = { {firstPosOne.x, firstPosOne.y}, {firstEdgeFirst.x, firstEdgeFirst.y} };
	b2Segment segmentLineTwo = { {firstPosTwo.x, firstPosTwo.y}, {secondEdgeFirst.x, secondEdgeFirst.y} };
	b2Segment segmentLineThree = { {lastPosOne.x, lastPosOne.y}, {firstEdgeEnd.x, firstEdgeEnd.y} };
	b2Segment segmentLineFour = { {lastPosTwo.x, lastPosTwo.y}, {secondEdgeEnd.x, secondEdgeEnd.y} };

	if (isSegmentValid(firstPosOne, firstEdgeFirst)) {
		//Create the 1-1 first segment
		hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineOne));
	}

	if (isSegmentValid(firstPosTwo, secondEdgeFirst)) {
		//Create the 2-2 first segment
		hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineTwo));
	}
	

	if (isSegmentValid(lastPosOne, firstEdgeEnd)) {
		//Create the 1-1 end segment
		hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineThree));
	}

	if (isSegmentValid(lastPosTwo, secondEdgeEnd)) {
		//Create the 2-2 end segment
		hallwayShapes.push_back(b2CreateSegmentShape(segmentId, &segmentShape, &segmentLineFour));
	}
}

//Gets the shortest path by using a BFS. Yeah
std::vector<Vector2> Hallway::getShortestPath(Vector2& start, Vector2& end) {
	
	//printf("Start: (%f, %f), End: (%f, %f)\n", start.x, start.y, end.x, end.y);

	/*
	std::queue<std::pair<Vector2, std::vector<Vector2>>> queue;
	std::unordered_set<Vector2, Vector2Hash> visited;

	queue.push({ start, {start} });
	visited.insert(start);

	while (!queue.empty()) {
		auto [current, path] = queue.front();
		queue.pop();

		float distanceToEnd = current.Distance(current, end);

		if (distanceToEnd < 32) {
			//printf("End reached\n");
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
	//Priority queue for A* (min-heap based on cost)
	std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openSet;

	//Set to track visited positions
	std::unordered_set<Vector2, Vector2Hash> visited;

	// Push the starting node into the queue
	openSet.push({ start, 0.0f, {start} });

	while (!openSet.empty()) {
		//Get the node with the lowest cost
		Node current = openSet.top();
		openSet.pop();

		//If we reached the goal, return the path
		if (current.position.Distance(current.position, end) <= (m_fTileSize)) {
			return current.path;
		}

		//Mark the current position as visited
		if (visited.find(current.position) != visited.end()) {
			continue;
		}
		visited.insert(current.position);

		// Explore all neighbors
		for (const auto& dir : directions) {
			Vector2 neighbor = GetCenter(current.position, dir, false);
			neighbor = SnapToGrid(neighbor); // Snap to grid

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

void Hallway::ActivatePath() {
	//Set the hallway segments to the category active and brighten them
	for (const b2ShapeId &id : hallwayShapes) {
		b2Filter newFilter = b2Shape_GetFilter(id);
		newFilter.categoryBits = collisionTypes::ActivePath;
		b2Shape_SetFilter(id, newFilter);
	}
	//Now brighten the path
	for (LSpriteDesc2D& shape : hallwayTiles) {
		shape.m_f4Tint = XMFLOAT4(5.0f, 5.0f, 5.0f, 1.0);
	}
}

void Hallway::DeActivatePath() {
	//Set the hallway segments to the category deactive and darken them
	for (const b2ShapeId& id : hallwayShapes) {
		b2Filter newFilter = b2Shape_GetFilter(id);
		newFilter.categoryBits = collisionTypes::InactivePath;
		b2Shape_SetFilter(id, newFilter);
	}
	//Now brighten the path
	for (LSpriteDesc2D& shape : hallwayTiles) {
		shape.m_f4Tint = exploredTint;
	}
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

roomEdges Hallway::getEdge(const Vector2 & tile, const Vector2 & center) {
	float xDiff = center.x - tile.x;
	float yDiff = center.y - tile.y;
	roomEdges edge;

	//Either left or right
	if (std::fabs(xDiff) > std::fabs(yDiff)) {
		edge = xDiff < 0 ? roomEdges::LEFT : roomEdges::RIGHT;
	}
	else {
		edge = yDiff < 0 ? roomEdges::BOTTOM : roomEdges::TOP;
	}

	return edge;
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
	/*
	for (const b2ShapeId& id : hallwayShapes) {
		b2Segment segment = b2Shape_GetSegment(id);
		m_pRenderer->DrawLine(eSprite::GreenLine, Vector2(segment.point1.x, segment.point2.y), Vector2(segment.point2.x, segment.point2.y));
	}
	*/
}

string Hallway::roomEdgeToString(roomEdges edge) {
	switch (edge) {
	case roomEdges::TOP:
		return "Top";
	case roomEdges::BOTTOM:
		return "Bottom";
	case roomEdges::LEFT:
		return "Left";
	case roomEdges::RIGHT:
		return "Right";
	default:
		return "";

	}
	
}

LSpriteDesc2D Hallway::getTileClosestTo(Vector2 pos) {
	LSpriteDesc2D closestTile;
	float currDistance = numeric_limits<float>::max();
	for (LSpriteDesc2D& curr : hallwayTiles) {
		float distance = curr.m_vPos.Distance(curr.m_vPos, pos);
		if (distance < currDistance) {
			currDistance = distance;
			closestTile = curr;
		}
	}

	return closestTile;
}

bool Hallway::isSegmentValid(Vector2 pt1, Vector2 pt2) {
	float length = pt1.DistanceSquared(pt1, pt2);
	return length > (.005f * .005f);
}