#include "../include/tile.h"

using std::make_shared;

/*void Tile::setNeighbor(Direction direction)
{
    pair<int,int> neighborLoc = getPos(coordinate,direction);
    //shared_ptr<Tile> neighbor = make_shared<Tile>(Tile(nextPos));
    neighbors[static_cast<int>(direction)] = neighborLoc;
}*/

pair<int,int> Tile::getPos(const pair<int,int>& loc, Direction d) const {
    int row = loc.first;
    int col = loc.second;
    switch (d) {
        case Direction::North:
            row--;
            break;
        case Direction::East:
            col++;
            break;
        case Direction::South:
            row++;
            break;
        case Direction::West:
            col--;
            break;
    }
    return {row, col};
}