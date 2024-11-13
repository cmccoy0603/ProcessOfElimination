#include "Room.h"
#include "Abort.h"
#include "RoomManager.h"
#include "WallShape.h"
#include "Renderer.h"
#include <Shape.h>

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

    printf("Buffer contents:\n");
    for (size_t i = 0; i < n; i++) {
        // Check for newline and tab characters to print them explicitly
        if (buffer[i] == '\n') {
            printf("\\n\n");  // Print newline as "\n" for clarity
        }
        else if (buffer[i] == '\t') {
            printf("\\t");    // Print tab as "\t"
        }
        else {
            printf("%c", buffer[i]);  // Print regular characters as is
        }
    }
    printf("\nEnd of buffer\n");

    //Find the line of the longest length to set that to the width
    for (size_t i = 0; i < n; i++) {
        //Account for using tabs instead of spaces (messes everything up)
        if (buffer[i] == '\n') {
            maxWidth = std::max(maxWidth, w);
            m_rHeight++;
            w = 0;
        }
        else {
            w++;
            printf("W value %i Character value %c\n", w, buffer[i]);
        }
    }

    m_rWidth = maxWidth;

    //If the final line doesn't have a new line (But it should)
    if (w > 0) {
        m_rHeight++;
    }

    //allocate space for the map 

    m_chMap = new char*[m_rHeight];

    for (size_t i = 0; i < m_rHeight; i++)
        m_chMap[i] = new char[m_rWidth];

    printf("Room width: %i Room Height %i\n", m_rWidth, m_rHeight);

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
            /*
            if (c == '\t') {
                //Fill out the map for the tabs
                for (int t = 0; t < TAB_WIDTH && j < m_rWidth; t++) {
                    m_chMap[i][j] = 'E';
                    if (t + 1 != TAB_WIDTH) {
                        j++;
                    }
                }
            }
            */
            else {
                //Where you would process other data.
                m_chMap[i][j] = c; //load character into map
            }
            index++; //next index
        } //for
        index += 1; //skip end of line character (assume single linefeed now)
        
    } //for

    //Print whats in the 0th index
    printf("THE ZERO INDEX %c\n", m_chMap[0][0]);
    printf("THE ONE BELOW IT %c\n", m_chMap[1][0]);
    PrintLeftColumn();

    PrintMap();

    delete[] buffer; //clean up
}

//Creates the wall bounding boxes for the specific room
void Room::MakeBoundingBoxes() {
    m_vecWalls.clear(); //no walls yet

    CAabb2D cAabb;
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
                cAabb = CAabb2D(Vector2(aabb.Center.x - aabb.Extents.x, aabb.Center.y + aabb.Extents.y), Vector2(aabb.Center.x + aabb.Extents.x, aabb.Center.y - aabb.Extents.y));
                m_vecWalls.push_back(cAabb); //add horizontal wall to the list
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
                cAabb = CAabb2D(Vector2(aabb.Center.x - aabb.Extents.x, aabb.Center.y + aabb.Extents.y), Vector2(aabb.Center.x + aabb.Extents.x, aabb.Center.y - aabb.Extents.y));
                m_vecWalls.push_back(cAabb); //add horizontal wall to the list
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
                cAabb = CAabb2D(Vector2(b.Center.x - b.Extents.x, b.Center.y + b.Extents.y), Vector2(b.Center.x + b.Extents.x, b.Center.y - b.Extents.y));
                m_vecWalls.push_back(cAabb); //add single-tile wall to the list
            } //if

            pos.x += t; //next column
        } //for

        pos.x = vstart.x; //first column
        pos.y -= t; //next row
    } //for

    //Make the bounding box for the whole room.
    Vector2 topLeft = Vector2(centerPos.x - (m_rWidth * t) / 2, centerPos.y + (m_rHeight * t) / 2);
    Vector2 bottomRight = Vector2(centerPos.x + (m_rWidth * t) / 2, centerPos.y - (m_rHeight * t) / 2);
    roomBounds = CAabb2D(topLeft, bottomRight);

    //Make the walls for the room
    MakeWalls();  ///< Make wall compound shapes
}

//Draw bounding boxes for the walls
void Room::DrawBoundingBoxes() {
    for (auto& p : m_vecWalls)
        m_pRenderer->DrawCShapeBox(p);
} //DrawBoundingBoxes

//Make the wall compound shapes and add them to the static collision list (suffer)
void Room::MakeWalls() {
    //Make four line segments
    CLineSegDesc lsSeg0;
    lsSeg0.m_fElasticity = 0.1f;
    lsSeg0.m_eMotionType = STATIC;
    CLineSegDesc lsSeg1(lsSeg0);
    CLineSegDesc lsSeg2(lsSeg0);
    CLineSegDesc lsSeg3(lsSeg0);


    //Loop through the list of wall bounding boxes
    for (auto i = m_vecWalls.begin(); i != m_vecWalls.end(); i++) {
        //Get the end points
        Vector2 topLeft = (*i).GetTopLeft();
        Vector2 bottomRight = (*i).GetBottomRt();
        Vector2 topRight = Vector2(bottomRight.x, topLeft.y);
        Vector2 bottomLeft = Vector2(topLeft.x, bottomRight.y);
        Vector2 center = Vector2(topLeft.x - ((*i).GetWidth() / 2), topLeft.y - ((*i).GetHt() / 2));

        //Set their end points
        lsSeg0.SetEndPts(topLeft, topRight);
        lsSeg1.SetEndPts(topLeft, bottomLeft);
        lsSeg2.SetEndPts(bottomLeft, bottomRight);
        lsSeg3.SetEndPts(topRight, bottomRight);

        //Make the line shapes and add them to the list
        CLineSeg* top = new CLineSeg(lsSeg0);
        CLineSeg* left = new CLineSeg(lsSeg1);
        CLineSeg* bottom = new CLineSeg(lsSeg2);
        CLineSeg* right = new CLineSeg(lsSeg3);

        //Give all of the lines a parent
        WallShape* wall = new WallShape(center);

        top->SetUserPtr(wall);
        left->SetUserPtr(wall);
        bottom->SetUserPtr(wall);
        right->SetUserPtr(wall);

        wallShapes.push_back(top);
        wallShapes.push_back(left);
        wallShapes.push_back(bottom);
        wallShapes.push_back(right);
    }
}

void Room::EnterRoom() {
    printf("Entered the room\n");
    if (!visited) {
        visited = true;
        //Lock doors
        //Spawn enemies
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

void Room::PrintLeftColumn() {
    for (int i = 0; i < m_rHeight; i++) {
        printf("%c\n", m_chMap[i][0]);
    }
}