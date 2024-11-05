#include "Room.h"
#include "Abort.h"
#include "RoomManager.h"

#define TAB_WIDTH 4

Room::Room(char* mapFile) {
	fileName = mapFile;
	MakeRoom();
}

void Room::MakeRoom() {
    if (m_chMap != nullptr) { //unload any previous maps
        for (size_t i = 0; i < m_rHeight; i++)
            delete[] m_chMap[i];

        delete[] m_chMap;
    } //if

    FILE* input; //input file handle

    fopen_s(&input, fileName, "rb"); //open the map file
    if (input == nullptr) //abort if it's missing
        ABORT("Map &s not found.", fileName); //panic

    //read map file into a character buffer 
    fseek(input, 0, SEEK_END); //seek to end of map file
    const size_t n = ftell(input); //get file size in bytes
    rewind(input); //seek to start of file

    char* buffer = new char[n + 1]; //temporary character buffer
    fread(buffer, n, 1, input); //read the whole thing in a chunk
    fclose(input); //close the map file, we're done with it

    //get map width and height into m_nWidth and m_nHeight

    m_rHeight = 0;
    m_rWidth = 0;
    size_t w = 0; //width of current row
    size_t maxWidth = 0;
    bool bFirstLine = true;

    //Find the line of the longest length to set that to the width
    for (size_t i = 0; i < n; i++) {
        //Account for using tabs instead of spaces (messes everything up)
        if (buffer[i] == '\t') {
            w += TAB_WIDTH;
        }
        else if (buffer[i] == '\n') {
            maxWidth = std::max(maxWidth, w);
            m_rHeight++;
            w = 0;
        }
        else {
            w++;
        }
    }

    m_rWidth = maxWidth;

    //If the final line doesn't have a new line (But it should)
    if (w > 0) {
        m_rHeight++;
    }

    //allocate space for the map 

    m_chMap = new char* [m_rHeight];

    for (size_t i = 0; i < m_rHeight; i++)
        m_chMap[i] = new char[m_rWidth];

    //load the map information from the buffer to the map

    size_t index = 0; //index into character buffer

    for (size_t i = 0; i < m_rHeight; i++) {
        for (size_t j = 0; j < m_rWidth; j++) {
            const char c = buffer[index];

            //If we reach the new line character (and still have more room for the line)
            if (c == '\n') {
                //Finish the loop and set m_chMap to 'e' for empty
                while (j < m_rWidth) {
                    m_chMap[i][j] = 'E';
                    j++;
                }
                //Go to outer loop
                break;
            }

            if (c == '\t') {
                //Fill out the map for the tabs
                for (int t = 0; t < TAB_WIDTH && j < m_rWidth; t++) {
                    m_chMap[i][j] = 'E';
                    if (t + 1 != TAB_WIDTH) {
                        j++;
                    }
                }
            }
            else {
                //Where you would process other data.
                m_chMap[i][j] = c; //load character into map
            }
            index++; //next index
        } //for

        index += 1; //skip end of line character (assume single linefeed now)
    } //for

    delete[] buffer; //clean up
}

//Creates the wall bounding boxes for the specific room
void Room::MakeBoundingBoxes() {
    m_vecWalls.clear(); //no walls yet

    BoundingBox aabb; //current bounding box
    const float t = m_pRoomManager->getTileSize(); //shorthand for tile width and height

    //Get the offset to find the in space positions
    Vector2 roomOffset = centerPos - Vector2((m_rWidth * t) / 2, (m_rHeight * t) / 2);

    const Vector3 vTileExtents = 0.5f * t * Vector3::One; //tile extents extended to 3D
    BoundingBox b; //single-tile bounding box
    b.Extents = vTileExtents; //bounding box extents cover a single tile


    //TODO: Find some way to make VStart work with world space
    //horizontal walls with more than one tile
    const Vector2 vstart(roomOffset.x + t / 2, roomOffset.y + t * (m_rHeight - 0.5f)); //start position (based off of room center)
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
                m_vecWalls.push_back(b); //add single-tile wall to the list
            } //if

            pos.x += t; //next column
        } //for

        pos.x = vstart.x; //first column
        pos.y -= t; //next row
    } //for

    //Make the bounding box for the whole room.
    roomBounds = BoundingBox();
    roomBounds.Center = Vector3(centerPos);
    roomBounds.Extents = Vector3((m_rWidth * t) / 2, (m_rHeight * t) / 2, 0);
}