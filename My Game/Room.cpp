#include "Room.h"
#include "Abort.h"
#include "RoomManager.h"
#include "WallShape.h"
#include "Renderer.h"
#include <map>
#include <fstream>
#include <Random.h>
#include "WaveController.h"
#include <queue>
#include <utility>

#define TAB_WIDTH 4

using namespace std;

Room::Room(char* mapFile) {
	fileName = mapFile;
    m_aAbb = BoundingBox();
	MakeRoom();
    roomChest = nullptr;
    roomShop = nullptr;
}

Room::~Room() {
    for (size_t i = 0; i < m_rHeight; i++)
        delete[] m_chMap[i];

    delete[] m_chMap;

    for (PathSensor* sensor : roomSensors) {
        b2DestroyBody(sensor->bodyId);
        delete sensor;
    }
    roomSensors.clear();
}

void Room::MakeRoom() {
    if (m_chMap != nullptr) { //unload any previous maps
        for (size_t i = 0; i < m_rHeight; i++)
            delete[] m_chMap[i];

        delete[] m_chMap;
    } //if

    FILE* input; //input file handle

    tileSize = m_pRoomManager->getTileSize();

    //Open a file stream
    fstream file;
    //Open the file in read mode
    file.open(fileName, ios::in);
    

    //Set some values to default values
    m_rHeight = 0;
    m_rWidth = 0;
    size_t w = 0; //width of current row
    size_t maxWidth = 0;
    bool bFirstLine = true;
    char c;

    //Loop through each character in the buffer
    while (!file.eof()) {
        //Get the next character
        file.get(c);
        //Check to see if its a new line
        if (c == '\n') {
            //Make sure things 
            if (w != 0) {
                maxWidth = std::max(maxWidth, w);
                m_rHeight++;
                w = 0;
            }
            
        }

        //Otherwise increment the value
        else {
            w++;
        }
    }

    m_rWidth = maxWidth;

    //If the final line doesn't have a new line (But it should)
    if (w > 0) {
        m_rHeight++;
    }


    //Open the map again to do populate the map file
    file.close();

    //Reopen the map file
    file.open(fileName, ios::in);

    //allocate space for the map 

    m_chMap = new char*[m_rHeight];

    for (size_t i = 0; i < m_rHeight; i++)
        m_chMap[i] = new char[m_rWidth];


    //load the map information from the buffer to the map
    //Loop while the file hasn't reached the end
    int i = 0; ///<The row
    int j = 0; ///<The column
    while (i < m_rHeight && !file.eof()) {
        //Get the first character
        file.get(c);
        //Loop through the columns
        
        while (j < m_rWidth) {
            //If the character is a new line (end of the line)
            if (c == '\n') {
                m_chMap[i][j] = 'E';
            }
            else {
                m_chMap[i][j] = c;
                file.get(c);
            }
            j++;
        }
        j = 0;
        i++;
    }

    //PrintMap();

    file.close();
}

//Update the rooms bounding box based off of a new position
void Room::UpdateBoundingBox() {
    //Make the bounding box for the whole room.
    float t = m_pRoomManager->getTileSize();
    centerPos = Vector2(topLeft.x + ((m_rWidth / 2) * t), topLeft.y - ((m_rHeight / 2) * t));
    //Also shift to the center of the tile
    centerPos.x += t / 2;
    centerPos.y -= t / 2;
    //Update the bounding box
    m_aAbb.Center = Vector3(centerPos);
    m_aAbb.Extents = Vector3(Vector2(((m_rWidth / 2) * t), ((m_rHeight / 2) * t)));

    //Make the placement bounding box (with a little extra space on all sides)
    place_maAbb.Center = Vector3(centerPos);
    place_maAbb.Extents = Vector3(Vector2(((m_rWidth / 2) * t) + (t * 2), ((m_rHeight / 2) * t) + (t * 2)));

    UpdateDoorPositions();  ///< Make all doors for the room
}

void Room::FinalizeRoom() {
    //Also close doors and make the doors :(
    MakeDoors();

    //Add extra walls and hazards
    DecorateRoom();

    //Make the wall bounding boxes
    MakeBoundingBoxes();

    //Make the walls for the room
    MakeWalls();

    //Add the teleporter if this is a boss room
    if (type == roomTypes::BOSS) {
        m_pObjectManager->create(eGameObjects::BossTeleporter, centerPos);
    }

    //Also update the bounding box (for player detection) to be two tiles smaller (so the doors don't close until after the player leaves
    m_aAbb.Extents.x -= 2 * m_pRoomManager->getTileSize();
    m_aAbb.Extents.y -= 2 * m_pRoomManager->getTileSize();
}

//Creates the wall bounding boxes for the specific room
void Room::MakeBoundingBoxes() {
    m_vecWalls.clear(); //no walls yet

    BoundingBox aabb; //current bounding box
    const float t = m_pRoomManager->getTileSize(); //shorthand for tile width and height

    const Vector3 vTileExtents = 0.5f * t * Vector3::One; //tile extents extended to 3D
    BoundingBox b; //single-tile bounding box
    b.Extents = vTileExtents; //bounding box extents cover a single tile


    //TODO: Find some way to make VStart work with world space
    //horizontal walls with more than one tile
    const Vector2 vstart(topLeft.x + t / 2, topLeft.y - t / 2); //start position (based off of room center)
    Vector2 pos = vstart; //set current position to start position

    for (size_t i = 0; i < m_rHeight; i++) { //for each row
        size_t j = 0; //column index
        pos.x = vstart.x; //set start position x coordinate

        while (j < m_rWidth) { //for each column
            while (j < m_rWidth && m_chMap[i][j] != 'W') { //skip over non-wall entries
                j++; //next column
                pos.x += t; //move right by tile width
            } //while

            if (j < m_rWidth) { //found leftmost tile in a wall
                aabb.Center = Vector3(pos.x, pos.y, 0); //bounding box center
                aabb.Extents = vTileExtents; //bounding box extents
                j++; //next column
                pos.x += t; //move right by tile width
            } //if

            bool bSingleTile = true; //as far as we know, this is a single-tile wall

            while (j < m_rWidth && m_chMap[i][j] == 'W') { //for each adjacent wall tile
                b.Center = Vector3(pos.x, pos.y, 0); //bounding box center
                BoundingBox::CreateMerged(aabb, aabb, b); //merge b into aabb
                bSingleTile = false; //the wall now has at least 2 tiles in it
                j++; //next column
                pos.x += t; //move right by tile width
            } //while

            if (!bSingleTile) //skip this wall if it is a single tile
                m_vecWalls.push_back(aabb); //add horizontal wall to the list
        } //while

        pos.y -= t; //next row
    } //for

    //vertical walls, the single tiles get caught here

    pos = vstart; //reset current position to start position

    for (size_t j = 0; j < m_rWidth; j++) { //for each column
        size_t i = 0; //row index
        pos.y = vstart.y; //set start position y coordinate

        while (i < m_rHeight) { //for each row
            while (i < m_rHeight && m_chMap[i][j] != 'W') { //skip over non-wall entries
                i++; //next row
                pos.y -= t; //move down by tile height
            } //while

            if (i < m_rHeight) { //found topmost tile in a wall
                aabb.Center = Vector3(pos.x, pos.y, 0); //bounding box center
                aabb.Extents = vTileExtents; //bounding box extents
                i++; //next row
                pos.y -= t; //move down by tile height
            } //if

            bool bSingleTile = true; //as far as we know, this is a single-tile wall

            while (i < m_rHeight && m_chMap[i][j] == 'W') { //for each adjacent wall tile
                b.Center = Vector3(pos.x, pos.y, 0); //bounding box center
                BoundingBox::CreateMerged(aabb, aabb, b); //merge b into aabb
                bSingleTile = false; //the wall now has at least 2 tiles in it
                i++; //next row
                pos.y -= t; //move down by tile height
            } //while

            if (!bSingleTile) //skip this wall if it is a single tile
                m_vecWalls.push_back(aabb); //add horizontal wall to the list
        } //while

        pos.x += t; //next column
    } //for

    //orphaned single tiles

    pos = vstart; //reset current position to start position

    for (size_t i = 0; i < m_rHeight; i++) { //for each row
        for (size_t j = 0; j < m_rWidth; j++) { //for each column
            if (m_chMap[i][j] == 'W' && //is a wall tile and
                ((i == 0 || m_chMap[i - 1][j] != 'W') && //has non-wall tile below or is on edge
                    (i == m_rHeight - 1 || m_chMap[i + 1][j] != 'W') && //has non-wall tile above or is on edge
                    (j == 0 || m_chMap[i][j - 1] != 'W') && //has non-wall tile at left or is on edge
                    (j == m_rWidth - 1 || m_chMap[i][j + 1] != 'W') //has non-wall tile at right or is on edge
                    )
                ) {
                b.Center = Vector3(pos.x, pos.y, 0); //bounding box center
                m_vecWalls.push_back(aabb); //add single-tile wall to the list
            } //if

            pos.x += t; //next column
        } //for

        pos.x = vstart.x; //first column
        pos.y -= t; //next row
    } //for    
}

void Room::UpdateDoorPositions() {
    //So we want to know what doors are still available to us, and which ones have already been used. Which is kind of hard tbh
    //An important note is that the door positions are set when the room is "placed". So therefore hallway room connections might be
    //a little messed up. But... yeah
    vector<tuple<int, int>> availableCoords;
    for (const Vector2& door : possibleDoorPositions) {
        int i = std::get<0>(doorToCoord[door]);
        int j = std::get<1>(doorToCoord[door]);

        availableCoords.push_back(make_tuple(i, j));
    }


    edgeMap.clear();
    possibleDoorPositions.clear();
    doorPositions.clear();
    doorToCoord.clear();

    const float t = m_pRoomManager->getTileSize(); //shorthand for tile width and height
    //Get the offset to find the in space positions (we can convert tile position to world position for this)

    Vector2 center;
    roomEdges edge;
    //Go through the tile list
    for (size_t i = 0; i < m_rHeight; i++) { //for each row
        for (size_t j = 0; j < m_rWidth; j++) { //for each column
            if (m_chMap[i][j] == 'D') {
                //Check to make sure we don't go out of bounds
                bool first = i > 0;
                bool second = i + 1 < m_rHeight;
                bool third = j > 0;
                bool fourth = j + 1 < m_rWidth;

                int vert = static_cast<int>(i);
                int horz = static_cast<int>(j);
                //Check horizontal
                if (third && fourth) {
                    //Found valid horizontal
                    if ((m_chMap[i][j - 1] == 'D' && m_chMap[i][j + 1] == 'D')) {
                        //We found the door center
                        float m_vPosX = topLeft.x + ((horz + 0.5) * t);
                        float m_vPosY = topLeft.y - ((vert + 0.5) * t);
                        center = Vector2(m_vPosX, m_vPosY);
                        if (!firstPass) {
                            for (tuple<int, int> doorCoord : availableCoords) {
                                if (std::get<0>(doorCoord) == vert && std::get<1>(doorCoord) == horz) {
                                    possibleDoorPositions.push_back(center);
                                }
                            }
                        }
                        else {
                            possibleDoorPositions.push_back(center);
                        }
                        doorToCoord.emplace(center, std::make_tuple(vert, horz));
                        
                        doorPositions.push_back(center);

                        //Can only be either top or bottom edge (since its uh a horizontal door)
                        //Basically check to see if its at the bounds?
                        //Its a top wall if vert - 1 is less than zero, or if the index above it is empty...
                        if (vert - 1 < 0 || (i - 1 >= 0 && m_chMap[i - 1][j] == 'E')) {
                            edgeMap.emplace(center, roomEdges::TOP);
                        }

                        if (vert + 1 >= m_rHeight || (i + 1 < m_rHeight && m_chMap[i + 1][j] == 'E')) {
                            edgeMap.emplace(center, roomEdges::BOTTOM);
                        }
                        
                    }
                }
                else if (first && second) {
                    if (m_chMap[i - 1][j] == 'D' && m_chMap[i + 1][j] == 'D') {
                        //We found the door center
                        float m_vPosX = topLeft.x + ((horz + 0.5) * t);
                        float m_vPosY = topLeft.y - ((vert + 0.5) * t);
                        center = Vector2(m_vPosX, m_vPosY);
                        doorToCoord.emplace(center, std::make_tuple(vert, horz));
                        if (!firstPass) {
                            for (tuple<int, int> doorCoord : availableCoords) {
                                if (std::get<0>(doorCoord) == vert && std::get<1>(doorCoord) == horz) {
                                    possibleDoorPositions.push_back(center);
                                }
                            }
                        }
                        else {
                            possibleDoorPositions.push_back(center);
                        }
                        doorPositions.push_back(center);

                        if (horz - 1 < 0 || m_chMap[i][j - 1] == 'E') {
                            edgeMap.emplace(center, roomEdges::LEFT);
                        }
                        if (horz + 1 >= m_rWidth || m_chMap[i][j + 1] == 'E') {
                            edgeMap.emplace(center, roomEdges::RIGHT);
                        }
                    }
                }

            }
        } //for
    } //for
    firstPass = false;
}

void Room::MakeDoors() {
    //Make physics doors for the used doors and close the unused doors
    //First close the unused doors
    //Basically loop through the leftover door positions
    for (Vector2 doorLeft : possibleDoorPositions) {
        //And see if its a top or right door
        roomEdges edge = edgeMap[doorLeft];
        //Also get the map coord for the door
        tuple<int, int> mapCoords = doorToCoord[doorLeft];
        int i = std::get<0>(mapCoords);
        int j = std::get<1>(mapCoords);

        if (edge == roomEdges::TOP || edge == roomEdges::BOTTOM) {
            //Go to the left and right of the center tile and fill with wall
            m_chMap[i][j] = 'W';
            m_chMap[i][j - 1] = 'W';
            m_chMap[i][j + 1] = 'W';
        }
        else {
            //Go to the top and the bottom of the center tile
            m_chMap[i][j] = 'W';
            m_chMap[i + 1][j] = 'W';
            m_chMap[i - 1][j] = 'W';
        }
    }

    //Also make the sensors for the different paths
    for (auto it = usedDoors.begin(); it != usedDoors.end(); it++) {
        //Make the sensor for this one
        //Get the center position
        int i = std::get<0>(it->first);
        int j = std::get<1>(it->first);
        Vector2 tileCenter = *(getWorldCoord(i, j));

        //Find its edge
        roomEdges edge = it->second;
        bool isVert = (edge == roomEdges::LEFT || edge == roomEdges::RIGHT);

        //Make a new sensor
        PathSensor* pathSense = new PathSensor(tileCenter, isVert);
        pathSense->createShape();
        roomSensors.push_back(pathSense);
    }

}

//Add obstacles to the room such as walls or destructable barrels
void Room::DecorateRoom() {
    //Get how many walls to place in the room (and goop) based off of the room type
    int numberWalls;
    int numberGoop;
    int numberBarrels;

    //Get a random value for the number of walls and goop to be placed based off room size. Just some artifical values basically
    switch (type) {
        case roomTypes::NORMAL:
            numberWalls = m_pRandom->randn(8,15);
            numberGoop = m_pRandom->randn(0, 25);
            numberBarrels = m_pRandom->randn(0, 2);
            break;
        case roomTypes::LARGE:
            numberWalls = m_pRandom->randn(25, 50);
            numberGoop = m_pRandom->randn(40, 80);
            numberBarrels = m_pRandom->randn(0, 5);
            break;
        default:
            numberWalls = 0;
            numberGoop = 0;
            numberBarrels = 0;
            break;
    }

    //Make additional walls (for fun?)
    MakeObstacles(numberWalls);

    //Also make hazzards (like goop)
    Goop(numberGoop);

    BarrelTime(numberBarrels);
}

//Attempts to place walls in the room (based off of the number of walls in the parameter)
void Room::MakeObstacles(int numWalls) {
    int placedWalls = 0;
    int count = 0;
    //Placing walls randomly like goop doesn't have the desired effect (also the make walls code is bad). So instead we use presets (type of walls) and make some of those
    //Presets: long horizontal, long vertial, diamond, long x.
    //Just pick which one of these we want to do randomly I guess, and there's different code for each one
    while (placedWalls < numWalls && count < 50) {
        tuple<int, int> startIndex = getFloorIndex();
        int i = std::get<0>(startIndex);
        int j = std::get<1>(startIndex);

        if (closeToDoor(i, j)) {
            continue;
        }

        int posLength = 0;
        int negLength = 0;
        int posHeight = 0;
        int negHeight = 0;

        //pos height
        for (int x = i - 1; x >= 0; x--) {
            if (m_chMap[x][j] == 'W') {
                break;
            }
            posHeight++;
        }

        //neg height
        for (int x = i + 1; x < m_rHeight; x++) {
            if (m_chMap[x][j] == 'W') {
                break;
            }
            negHeight;
        }

        //neg length
        for (int y = j - 1; y >= 0; y--) {
            if (m_chMap[i][y] == 'W') {
                break;
            }
            negLength++;
        }

        //pos length
        for (int y = j + 1; y < m_rWidth; y++) {
            if (m_chMap[i][y] == 'W') {
                break;
            }
            posLength++;
        }

        //Now do something with this information
        //Do one of the four presets

        //Also need to make sure they don't block and doors. Yeah
        bool started = false;
        int count = 0;
        while (!started && count < 20) {
            count++;
            int iCop = i;
            int jCop = j;
            int x;
            int y;
            bool shouldGrow;
            int walkChance;
            int dx = 0;
            int dy = 0;
            int depth = 0;
            int rand = m_pRandom->randn(0, 3);
            switch (rand) {
                //Long horizontal
                case 0:
                    //Get the tile above (or below)
                    if (posHeight >= 1) {
                        started = true;
                        x = i - 1;
                        y = j;
                    }
                    else if (negHeight >= 1) {
                        started = true;
                        x = i + 1;
                        y = j;
                    }
                    else {
                        continue;
                    }
                    //Should you grow left or right?
                    dy = posLength > negLength ? 1 : -1;
                    //Grow ig
                    shouldGrow = true;
                    while (shouldGrow) {
                        m_chMap[iCop][jCop] = 'W';
                        m_chMap[x][y] = 'W';

                        placedWalls += 2;

                        //Walk
                        jCop += dy;
                        y += dy;

                        //should also be a random chance to build another
                        walkChance = 85 - (15 * depth);

                        depth++;

                        if (m_chMap[iCop][jCop] != 'F' || m_chMap[x][y] != 'F' || m_pRandom->randn(0,100) > walkChance || placedWalls > numWalls) {
                            shouldGrow = false;
                        }
                    }
                    break;
                //Long vertical
                case 1:
                    //Get the tile above (or below)
                    if (posLength >= 1) {
                        started = true;
                        x = i;
                        y = j - 1;
                    }
                    else if (negLength >= 1) {
                        started = true;
                        x = i;
                        y = j + 1;
                    }
                    else {
                        continue;
                    }
                    //Should you grow left or right?
                    dx = posHeight > negHeight ? 1 : -1;
                    //Grow ig
                    shouldGrow = true;
                    while (shouldGrow) {
                        m_chMap[iCop][jCop] = 'W';
                        m_chMap[x][y] = 'W';

                        placedWalls += 2;

                        //Walk
                        iCop += dx;
                        x += dx;

                        //should also be a random chance to build another
                        walkChance = 85 - (15 * depth);

                        depth++;

                        if (m_chMap[iCop][jCop] != 'F' || m_chMap[x][y] != 'F' || m_pRandom->randn(0, 100) > walkChance || placedWalls > numWalls) {
                            shouldGrow = false;
                        }
                    }
                    break;
                //Diamond
                case 2:
                    //Can make a 5x5 diamond
                    if (posLength >= 2 && negLength >= 2 && posHeight >= 2 && negHeight >= 2 && (numWalls - placedWalls >= 10)) {
                        started = true;
                        //Manually just plug in a diamond to the map
                        m_chMap[iCop][jCop] = 'W';
                        m_chMap[iCop - 2][jCop] = 'W';
                        m_chMap[iCop - 1][jCop] = 'W';
                        m_chMap[iCop + 1][jCop] = 'W';
                        m_chMap[iCop + 2][jCop] = 'W';
                        m_chMap[iCop][jCop - 2] = 'W';
                        m_chMap[iCop][jCop - 1] = 'W';
                        m_chMap[iCop][jCop + 1] = 'W';
                        m_chMap[iCop][jCop + 2] = 'W';
                        m_chMap[iCop - 1][jCop - 1] = 'W';
                        m_chMap[iCop - 1][jCop + 1] = 'W';
                        m_chMap[iCop + 1][jCop - 1] = 'W';
                        m_chMap[iCop + 1][jCop + 1] = 'W';

                        placedWalls += 13;
                    }
                    break;
                //Long X
                case 3:
                    if (posLength >= 1 && negLength >= 1 && posHeight >= 1 && negHeight >= 1) {
                        started = true;
                        //Grow out in all directions
                        //We need a lot of things to keep track of?


                        bool shouldGrow = true;
                        while (shouldGrow) {
                            m_chMap[iCop][jCop - (1 * depth)] = 'W';
                            m_chMap[iCop][jCop + (1 * depth)] = 'W';
                            m_chMap[iCop - (1 * depth)][jCop] = 'W';
                            m_chMap[iCop + (1 * depth)][jCop] = 'W';

                            placedWalls += 4;

                            //should also be a random chance to build another
                            walkChance = 100 - (15 * depth);

                            depth++;

                            if (m_chMap[iCop][jCop - (1 * depth)] != 'F' || m_chMap[iCop][jCop + (1 * depth)] != 'F' || m_chMap[iCop - (1 * depth)][jCop] != 'F' || m_chMap[iCop + (1 * depth)][jCop] != 'F' || m_pRandom->randn(0, 100) > walkChance || placedWalls > numWalls) {
                                shouldGrow = false;
                            }
                        }
                    }
                    break;
                default:
                    break;
            }
        }
        
    }
}

//Attempts to place goop based off of the number in the parameter
void Room::Goop(int numGoop) {
    int placedGoop = 0;
    int count = 0;
    int goopCycle;
    Vector2 goopCenter;
    const Vector2 vstart(topLeft.x + tileSize / 2, topLeft.y - tileSize / 2);
    while (placedGoop != numGoop && count < 50) {
        goopCycle = 0;
        //Get a start position
        tuple<int, int> startIndex = getFloorIndex();
        int i = std::get<0>(startIndex);
        int j = std::get<1>(startIndex);

        //Do a bfs and place goop
        //The different additions for adjacent cells
        int dx[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
        int dy[] = { -1, 0, 1, -1, 1, -1, 0, 1 };

        //Keep track of visited cells
        vector<vector<bool>> visited(m_rHeight, vector<bool>(m_rWidth, false));

        //The explore queue. Keeps track of index and depth
        queue<pair<pair<int, int>, int>> q;

        //Push the start index
        q.push({ {i,j},0 });
        visited[i][j] = true;

        //Loop through the queue
        while (!q.empty()) {
            //Get the first element
            pair<pair<int, int>, int> current = q.front();
            q.pop();

            //Get the info from the pair
            int x = current.first.first;
            int y = current.first.second;
            int depth = current.second;

            //Do something (add goop)
            //Get the chance if a goop should be placed (more likely the higher the depth, and then decreasing chances again)
            int placeGoop = 75 + ((2.5 * -(std::pow(depth - 3, 2))));
            if (m_pRandom->randn(0, 100) <= placeGoop && placedGoop != numGoop && goopCycle < 15) {
                //Place the goop
                //Spawn it in using the object manager
                goopCenter.x = vstart.x + (x * tileSize);
                goopCenter.y = vstart.y - (y * tileSize);
                m_pObjectManager->create(eGameObjects::Goop, goopCenter);
                placedGoop++;
                goopCycle++;
                //Add adjacent tiles
                //Add the adjacent tiles for the queue
                for (int i = 0; i < 8; i++) {
                    int newX = x + dx[i];
                    int newY = y + dy[i];

                    //Only add to queue if the tile is a floor and not already visited
                    if (m_chMap[newX][newY] == 'F' && !visited[newX][newY]) {
                        //Updated the visited map and add to queue
                        visited[newX][newY] = true;
                        q.push({ {newX, newY}, depth + 1 });
                    }
                }
            }
        }
    }
}

void Room::MakeGoop() {

}

void Room::BarrelTime(int numBarrels) {
    int barrelsPlaced = 0;
    Vector2 barrelCenter;
    const Vector2 vstart(topLeft.x + tileSize / 2, topLeft.y - tileSize / 2);
    while (barrelsPlaced != numBarrels) {
        tuple<int, int> startIndex = getFloorIndex();
        int i = std::get<0>(startIndex);
        int j = std::get<1>(startIndex);

        barrelCenter.x = vstart.x + (i * tileSize);
        barrelCenter.y = vstart.y - (j * tileSize);
        m_pObjectManager->create(eGameObjects::ExplosiveBarrel, barrelCenter);
        barrelsPlaced++;
    }
}

//Draw bounding boxes for the walls
void Room::DrawBoundingBoxes() {
    for (BoundingBox aabb : m_vecWalls) {
        m_pRenderer->DrawBoundingBox(eSprite::GreenLine,aabb);
    }
} //DrawBoundingBoxes

//Make the wall compound shapes and add them to the static collision list (suffer)
void Room::MakeWalls() {
    //Make four line segments
    //Make the wall compound shapes and add them to the static collision list (suffer)
    //Loop through the list of wall bounding boxes
    for (auto i = m_vecWalls.begin(); i != m_vecWalls.end(); i++) {
        b2BodyDef wallDef = b2DefaultBodyDef();
        wallDef.position = { (*i).Center.x, (*i).Center.y };
        b2BodyId wallId = b2CreateBody(worldId, &wallDef);
        b2Polygon wallBox = b2MakeBox((*i).Extents.x, (*i).Extents.y);
        b2ShapeDef wallShape = b2DefaultShapeDef();
        wallShape.filter.categoryBits = collisionTypes::Environment;
        b2CreatePolygonShape(wallId, &wallShape, &wallBox);
        wallIds.push_back(wallId);
    }
}

void Room::EnterRoom() {
    if (!visited) {
        visited = true;
        //Lock doors
        //Spawn enemies
        if (type == roomTypes::NORMAL || type == roomTypes::LARGE) {
            //Actually sometimes we want to spawn a dog?
            if (type == roomTypes::NORMAL && m_pDog == nullptr && m_pRoomManager->dogSpawnedOnFloor == false) {
                if (m_pRandom->randn(0, 50) <= 2) {
                    //This is a dog crate room (so spawn a dog crate
                    m_pObjectManager->create(eGameObjects::Cage, *getFloorPos());
                    m_pRoomManager->dogSpawnedOnFloor = true;
                    return;
                }
            }

            //Spawn the enemies
            m_pWaveController->startWave(this);

            Lockdown();

            if (m_pRandom->randn(0, 100) <= 45) {
                roomChest = (Chest*)m_pObjectManager->createPickup(eGameObjects::Chest, *getFloorPos());
            }

            if (m_pRandom->randn(0, 100) <= 30) {
                roomShop = (Shop*)m_pObjectManager->createPickup(eGameObjects::Shop, *getFloorPos());
            }
        }

        //Oh boy the boss has started
        if (type == roomTypes::BOSS_ROOM) {
            Lockdown();
        }

        /*
        //If its a boss room spawn the boss in the center and yeah
        if (type == roomTypes::BOSS) {
            m_pWaveController->startBoss(eGameObjects::Rat_Boss, centerPos);
            Lockdown();
        }
        */
    }
}

void Room::ExitRoom() {
    //Kill the chest if the player exits the room?
    if (roomChest != nullptr) {
        roomChest->kill();
    }
}

void Room::PrintMap() {
    //print out the map
    for (int i = 0; i < m_rHeight; i++) {
        for (int j = 0; j < m_rWidth; j++) {
            printf("%c ", m_chMap[i][j]);
        }
        printf("\n");
    }
}

//Gets a random position in the tile map that is a floor position
tuple<int,int> Room::getFloorIndex() {
    bool isValid = false;
    int randomRow = m_pRandom->randn(0, m_rHeight - 1);
    int randomCol = m_pRandom->randn(0, m_rWidth - 1);
    //Try to get a valid location
    while (!isValid) {
        if (m_chMap[randomRow][randomCol] == 'F') {
            isValid = true;
        }
        else
        {
            //Get a new coord
            randomRow = m_pRandom->randn(0, m_rHeight - 1);
            randomCol = m_pRandom->randn(0, m_rWidth - 1);
        }
        //Decrement count
    }

    tuple<int, int> index = std::make_tuple(randomRow, randomCol);
    return index;
}

//Gets a random position in the tile map that is a floor position
Vector2* Room::getFloorPos() {
    bool isValid = false;
    int count = 100;
    int randomRow = m_pRandom->randn(0, m_rHeight - 1);
    int randomCol = m_pRandom->randn(0, m_rWidth - 1);
    //Try to get a valid location for count number of times
    while (!isValid && count > 0) {
        if (m_chMap[randomRow][randomCol] == 'F') {
            isValid = true;
        }
        else
        {
            //Get a new coord
            randomRow = m_pRandom->randn(0, m_rHeight - 1);
            randomCol = m_pRandom->randn(0, m_rWidth - 1);
        }
        //Decrement count
        count--;
    }

    Vector2* pos = isValid ? getWorldCoord(randomRow, randomCol) : nullptr;

    return pos;
}

//Gets a random position in the tile map that is a floor position far enough away from the player (so enemies don't spawn ontop of them)
Vector2* Room::getFloorPosEnemy() {
    bool isValid = false;
    int count = 100;
    int randomRow;
    int randomCol;
    Vector2* pos = nullptr;
    float distance = 0;
    do {
        do {
            randomRow = m_pRandom->randn(0, m_rHeight - 1);
            randomCol = m_pRandom->randn(0, m_rWidth - 1);
            if (m_chMap[randomRow][randomCol] == 'F') {
                isValid = true;
            }
            count--;

        } while (!isValid && count > 0);

        pos = isValid ? getWorldCoord(randomRow, randomCol) : nullptr;
        if (pos == nullptr) {
            return nullptr;
        }
        distance = pos->Distance(*pos, m_pPlayer->m_vPos);
        isValid = false;
        count = 100;
    } while (distance < 64);
    //Try to get a valid location for count number of times

    return pos;
}

//Converts m_cMap coordinate to a world cordinate
Vector2* Room::getWorldCoord(int row, int column) {
    if (row < 0 || row >= m_rHeight || column < 0 || column >= m_rWidth) {
        return nullptr;
    }
    float t = m_pRoomManager->getTileSize();

    float x = topLeft.x + (t * column);
    float y = topLeft.y - (t * row);

    //Also push them to the center of the tile
    x += (t) / 2;
    y -= (t) / 2;

    return new Vector2(x, y);
}

void Room::Draw(eSprite t) {
    LSpriteDesc2D desc; //sprite descriptor for tile
    desc.m_nSpriteIndex = (UINT)t; //sprite index for tile

    const int w = (int)ceil(m_nWinWidth / tileSize) + 4; //width of window in tiles, with 4 extra
    const int h = (int)ceil(m_nWinHeight / tileSize) + 4; //height of window in tiles, with 4 extra

    //printf("Window width %i Window Height %i\n", w, h);

    const Vector2 campos = m_pRenderer->GetCameraPos(); //camera position

    Vector2 origin = campos + 0.5f * m_nWinWidth * Vector2(-1.0f, 1.0f);

    //make sure our topLeft isn't at 0,0 and messes everything up
    //int topTemp = (int)floor((origin.y + topLeft.y) / tileSize);
    //int leftTemp = (int)floor((origin.x - topLeft.x) / tileSize) ;

    int topTemp = (m_rHeight / 2) - (int)(round((origin.y - centerPos.y) / tileSize)) + 1;
    int leftTemp = (m_rWidth / 2) + (int)(round((origin.x - centerPos.x) / tileSize)) - 1;

    //Get the bounds for the camera (the indices)
    const int top = std::max(0, topTemp); //index of top tile
    const int bottom = std::min(top + h, (int)m_rHeight - 1); //index of bottom tile

    const int left = std::max(0, leftTemp); //index of left tile
    const int right = std::min(left + w, (int)m_rWidth - 1); //index of right tile
    
    for(int i=top; i<=bottom; i++) //for each column
      for(int j=left; j<=right; j++){ //for each row
          desc.m_vPos.x = topLeft.x + ((j + 0.5) * tileSize);
          desc.m_vPos.y = topLeft.y - ((i + 0.5) * tileSize);

        switch(m_chMap[i][j]){ //select which frame of the tile sprite is to be drawn
          case 'F': desc.m_nCurrentFrame = 0; break; //floor
          case 'W': desc.m_nCurrentFrame = 1; break; //wall
          case 'D': desc.m_nCurrentFrame = 0; break;
          default:  desc.m_nCurrentFrame = 2; break; //empty tile
        } //switch

        m_pRenderer->Draw(&desc); //finally we can draw a tile
      } //for
      
}

void Room::RemoveDoorPosition(Vector2 pos) {
    for (auto i = possibleDoorPositions.begin(); i != possibleDoorPositions.end(); i++) {
        if ((*i) == pos) {
            possibleDoorPositions.erase(i);
            //And now add it to the used door list
            usedDoors.emplace(doorToCoord[pos], edgeMap[pos]);
            return;
        }
    }
}

void Room::Lockdown() {
    //Lock all the doors in the room
    //Cover up all of the doors
    for (auto it = usedDoors.begin(); it != usedDoors.end(); it++) {
        //Make the bounding box for the door
        //Also update the map
        int i = std::get<0>(it->first);
        int j = std::get<1>(it->first);

        //How big a single tile is
        const Vector3 vTileExtents = 0.5f * m_pRoomManager->getTileSize() * Vector3::One;
        BoundingBox b; //single-tile bounding box
        b.Extents = vTileExtents; //bounding box extents cover a single tile
        Vector2 tileCenter = *(getWorldCoord(i, j));
        b.Center.x = tileCenter.x;
        b.Center.y = tileCenter.y;

        roomEdges edge = it->second;

        if (edge == roomEdges::TOP || edge == roomEdges::BOTTOM) {
            //Go to the left and right of the center tile and fill with wall
            m_chMap[i][j] = 'W';
            m_chMap[i][j - 1] = 'W';
            m_chMap[i][j + 1] = 'W';

            //Update the extents
            b.Extents.x *= 3;
        }
        else {
            //Go to the top and the bottom of the center tile
            m_chMap[i][j] = 'W';
            m_chMap[i + 1][j] = 'W';
            m_chMap[i - 1][j] = 'W';

            //update the extents
            b.Extents.y *=3;
        }


        //Make the door bounding box (and store the references)
        b2BodyDef wallDef = b2DefaultBodyDef();
        wallDef.position = { b.Center.x, b.Center.y };
        b2BodyId wallId = b2CreateBody(worldId, &wallDef);
        b2Polygon wallBox = b2MakeBox(b.Extents.x, b.Extents.y);
        b2ShapeDef wallShape = b2DefaultShapeDef();
        wallShape.filter.categoryBits = collisionTypes::Environment;
        b2CreatePolygonShape(wallId, &wallShape, &wallBox);
        placedDoors.push_back(wallId);
    }
}

void Room::OpenUpFBI() {
    //Open up the doors
    //Delete the wallIds I guess
    for (b2BodyId wallId : placedDoors) {
        if (b2Body_IsValid(wallId)) {
            b2DestroyBody(wallId);
        }
        else {
            printf("Why isn't the ID valid, who knows\n");
        }
        
    }
    //And open up the walls
    for (auto it = usedDoors.begin(); it != usedDoors.end(); it++) {
        //Make the bounding box for the door
        //Also update the map
        int i = std::get<0>(it->first);
        int j = std::get<1>(it->first);

        roomEdges edge = it->second;

        if (edge == roomEdges::TOP || edge == roomEdges::BOTTOM) {
            //Go to the left and right of the center tile and fill with wall
            m_chMap[i][j] = 'F';
            m_chMap[i][j - 1] = 'F';
            m_chMap[i][j + 1] = 'F';
        }
        else {
            //Go to the top and the bottom of the center tile
            m_chMap[i][j] = 'F';
            m_chMap[i + 1][j] = 'F';
            m_chMap[i - 1][j] = 'F';

        }
    }
}

unique_ptr<Vector2> Room::getClosestDoor(Vector2 pos) {
    //Use smart pointers?
    bool updated = false;
    unique_ptr<Vector2> closestDoor = make_unique<Vector2>();
    Vector2 tempdoor;
    float distance = numeric_limits<float>::max();

    for (const Vector2& temp : possibleDoorPositions) {
        float tempDistance = std::fabs(temp.Distance(pos, temp));
        if (tempDistance < distance) {
            distance = tempDistance;
            tempdoor = temp;
            updated = true;
        }
    }

    //Make sure it was actually updated
    if (!updated) {
        return nullptr;
    }

    closestDoor->x = tempdoor.x;
    closestDoor->y = tempdoor.y;
    return closestDoor;

}

bool Room::closeToDoor(int i, int j) {
    Vector2 currPos = *getWorldCoord(i, j);

    for (const auto& door : usedDoors) {
        tuple<int, int> doorCoord = door.first;
        Vector2 doorPos = *getWorldCoord(std::get<0>(doorCoord), std::get<1>(doorCoord));

        if (doorPos.Distance(doorPos, currPos) < 96) {
            return true;
        }
    }

    return false;
}